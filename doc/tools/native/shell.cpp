// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "shell.h"
#include "markdown.h"
#include "progress.h"

#include <unordered_map>
#include <algorithm>
#include <ranges>

namespace docs { namespace
{

using pages_t = std::vector<const json*>;

[[nodiscard]] const std::string &field(const json &record, const std::string &key) {
	return record.at(key).string();
}

[[nodiscard]] const json &translation(const json &page, const std::string &lang) {
	return page.at("localizations").at(lang);
}

[[nodiscard]] std::string page_route(const json &page, const std::string &lang) {
	return lang + "/" + field(page, "slug") + ".html";
}

struct navigation
{
	std::string name {};
	std::string key {};

	std::vector<navigation> children {};
	pages_t pages {};

	void insert(const json &page)
	{
		auto *branch = this;
		for(auto &item : page.at("navigation").array())
		{
			auto &label = item.string();
			auto match = std::ranges::find_if(branch->children, [&](const navigation &node) {
				return node.name == label;
			});
			if( match == branch->children.end() )
			{
				match = branch->children.insert(match, navigation {
					.name = label,
					.key = branch->key + item.dump() + "/",
					.children = {},
					.pages = {}
				});
			}
			branch = &*match;
		}
		branch->pages.push_back(&page);
	}
};

struct locale_site
{
	const documentation_contract &contract;
	const json &locale;
	const json &labels;

	const pages_t &locales;
	pages_t pages {};
	std::map<std::string, pages_t> references {};

	navigation tree {};
	bool published_only = false;

	std::string lang {};
	std::string home {};
	std::string version {};

	using sidebar_links_t = std::unordered_map<const json*, std::string>;
	std::map<std::string, sidebar_links_t> sidebar_links {};

	[[nodiscard]] std::string label(const std::string &key) const {
		return labels.contains(key) ? field(labels, key) : key;
	}
	[[nodiscard]] std::string text(const std::string &key) const {
		return html_escape(label(key));
	}

	[[nodiscard]] std::string page_link(const json &page, const std::string &route, bool selected = false) const
	{
		auto &local = translation(page, lang);
		auto &status = field(local, "status");

		std::string link = "<a href=\"" + html_escape(relative_url(route, page_route(page, lang))) + "\"";
		if( selected )
			link += " aria-current=\"page\"";

		link.append(">").append(html_escape(field(local, "nav_label")));
		if( status != "published" )
			link.append(" <span class=\"status\">").append(text(status)).append("</span>");
		return link + "</a>";
	}

	[[nodiscard]] std::string branch_route(const std::string &parent, const std::string &name) const
	{
		if( name == "Modules" )
			return home + "#topics";

		// Resolve against visible pages so unpublished translations never become link targets.
		auto found = std::ranges::find_if(pages, [&](const json *page)
		{
			auto &id = field(*page, "id");
			if( name == "Getting Started" )
				return id == "getting-started.introduction";

			if( name == "Examples" )
				return id == "examples.catalog";

			if( name == "API Index" or (name == "API Reference" and parent.empty()) )
				return id == "api.index";

			if( not page->contains("topic") )
				return false;

			auto &topic = field(*page, "topic");
			if( name == "API Reference" )
				return topic == "api-index" and field(*page, "module") == parent;

			return topic == "module-overview" and field(*page, "module") == name;
		});
		return found == pages.end() ? "" : page_route(**found, lang);
	}

	[[nodiscard]] std::string breadcrumbs(const json &current, const std::string &route) const
	{
		std::string html {}, previous {};
		auto append = [&](const std::string &target, const std::string &caption)
		{
			if( target.empty() or target == route or target == previous )
				return ;

			if( not html.empty() )
				html += R"(<span aria-hidden="true">/</span>)";

			html.append(R"(<a href=")").append(html_escape(relative_url(route, target)))
				.append("\">").append(html_escape(caption)).append("</a>");

			previous = target;
		};
		append(home, label("docs"));
		std::string parent {};

		for(auto &item : current.at("navigation").array())
		{
			append(branch_route(parent, item.string()), label(item.string()));
			parent = item.string();
		}
		if( current.contains("origin") )
		{
			auto origin = std::ranges::find_if(pages, [&](const json *page) {
				return field(*page, "id") == field(current, "origin");
			});
			if( origin != pages.end() )
				append(page_route(**origin, lang), field(translation(**origin, lang), "nav_label"));
		}
		return html;
	}

	// Share the other topics' links across articles instead of copying the full
	// API catalog into every HTML file. URLs are relative to their topic links.
	[[nodiscard]] std::string reference_index() const
	{
		json::object_t index {};
		for(auto *topic : pages)
		{
			auto &id = field(*topic, "id");
			auto found = references.find(id);

			if( found == references.end() )
				continue;

			auto route = page_route(*topic, lang);
			json::array_t links {};

			for(auto *symbol : found->second)
			{
				links.emplace_back(json::array_t {
					relative_url(route, page_route(*symbol, lang)),
					field(translation(*symbol, lang), "nav_label")
				});
			}
			index.emplace("topic:" + id, std::move(links));
		}
		return "window.riwoReferenceIndex = " + json(std::move(index)).dump() + ";\n";
	}

	[[nodiscard]] std::string branches(const navigation &branch, const std::string &route,
		const json &current, const std::string &current_key, sidebar_links_t &links) const
	{
		// A relative URL is shared by all pages in the same directory. Only
		// the current link carries aria-current and must be rendered separately.
		auto link_to = [&](const json &page)
		{
			if( &page == &current )
				return page_link(page, route, true);

			auto [it, inserted] = links.try_emplace(&page);
			if( inserted )
				it->second = page_link(page, route);
			return it->second;
		};
		auto item = [&](const json &page)
		{
			auto &id = field(page, "id");
			auto link = link_to(page);

			auto found = references.find(id);
			if( found == references.end() )
				return "<li>" + link + "</li>";

			// Keep all children of the active topic available without scripts.
			bool on_path = current.contains("origin") and field(current, "origin") == id;
			if( &page != &current and not on_path )
				return "<li data-branch=\"topic:" + html_escape(id) + "\">" + link + "</li>";

			std::string row = R"(<li><details data-branch="topic:)";
			row.append(html_escape(id)).append(on_path ? "\" open>" : "\">")
				.append("<summary>").append(link).append("</summary><ul>");

			for(auto *symbol : found->second)
			{
				row.append("<li>")
				   .append(link_to(*symbol))
				   .append("</li>");
			}
			return row + "</ul></details></li>";
		};
		std::string html = "<ul>";
		for(auto *page : branch.pages)
			html += item(*page);

		for(auto &child : branch.children)
		{
			auto *node = &child;
			std::string caption = text(node->name);

			while( node->pages.empty() and node->children.size() == 1 )
			{
				node = &node->children.front();
				caption.append(" / ").append(text(node->name));
			}
			if( node->pages.size() == 1 and node->children.empty() )
				html += item(*node->pages.front());
			else
			{
				bool on_path = current_key.starts_with(node->key);
				html.append("<li><details data-branch=\"").append(html_escape(node->key))
					.append("\"").append(on_path ? " open>" : ">");

				html.append("<summary>").append(caption).append("</summary>")
					.append(branches(*node, route, current, current_key, links))
					.append("</details></li>");
			}
		}
		return html + "</ul>";
	}

	[[nodiscard]] std::string language_menu(const std::string &route, const json *current) const
	{
		std::string html = R"(<details class="language"><summary aria-label=")" +
			text("language") + " · " + html_escape(field(locale, "label")) + "\">" +
			html_escape(field(locale, "label")) + "</summary><ul>";

		for(auto *destination : locales)
		{
			auto &id = field(*destination, "id");

			bool missing = current and published_only and
				field(translation(*current, id), "status") != "published";

			std::string target = current and not missing ? page_route(*current, id) : id + "/index.html";
			auto language = html_escape(field(*destination, "html_lang"));

			html.append("<li><a href=\"").append(html_escape(relative_url(route, target)))
				.append("\" hreflang=\"").append(language).append("\"");

			if( id == lang )
				html += " aria-current=\"true\"";

			html.append("><span lang=\"").append(language).append("\">")
				.append(html_escape(field(*destination, "label"))).append("</span>");

			if( missing )
				html.append(" <small>").append(text("unavailable")).append("</small>");

			html += "</a></li>";
		}
		return html + "</ul></details>";
	}

	[[nodiscard]] std::string document(const std::string &route, const std::string &title,
		const std::string &body, const json *current = nullptr, const std::string &error_base = {}) const
	{
		std::string css = html_escape(relative_url(route, "assets/docs.css"));
		std::string theme_script = html_escape(relative_url(route, "assets/theme.js"));

		std::string script = html_escape(relative_url(route, "assets/docs.js"));
		std::string syntax = html_escape(relative_url(route, "assets/syntax.js"));

		std::string index = html_escape(relative_url(route, "assets/search/" + lang + ".json"));
		std::string home_url = html_escape(relative_url(route, home));

		std::string html = "<!doctype html>\n<html lang=\"" + html_escape(field(locale, "html_lang")) +
			R"(" data-theme="dark"><head><meta charset="utf-8">)"
			R"(<meta name="viewport" content="width=device-width, initial-scale=1">)";

		if( not error_base.empty() )
			html.append("<base href=\"").append(html_escape(error_base)).append("\">");
		html.append("<title>").append(html_escape(title)).append(" | Riwo</title>");

		if( route == "index.html" )
		{
			for(auto *destination : locales)
			{
				auto &id = field(*destination, "id");

				html.append(R"(<link rel="alternate" hreflang=")")
					.append(html_escape(field(*destination, "html_lang"))).append("\" href=\"")
					.append(html_escape(relative_url(route, id + "/index.html"))).append("\">");
			}
		}
		html.append("<script src=\"")
			.append(theme_script)
			.append(R"("></script><link rel="stylesheet" href=")")
			.append(css).append("\">");
		if( current and not references.empty() )
		{
			html.append("<script defer src=\"")
				.append(html_escape(relative_url(route, "assets/navigation/" + lang + ".js")))
				.append("\"></script>");
		}
		// Restore the sidebar before the first paint, including on a cold cache.
		html.append(current ? R"(<script defer blocking="render" src=")" : "<script defer src=\"")
			.append(script)
			.append("\"></script><script defer src=\"")
			.append(syntax)
			.append("\"></script></head>\n<body data-copy=\"")
			.append(text("copy"))
			.append("\" data-copied=\"")
			.append(text("copied"))
			.append("\" data-copy-failed=\"")
			.append(text("copyFailed"))
			.append(R"("><a class="skip-link" href="#main-content">)")
			.append(text("skip"))
			.append(R"(</a><header class="topbar"><a class="brand" href=")")
			.append(home_url)
			.append("\">Riwo <span>")
			.append(text("docs"))
			.append(R"(</span></a><a class="version" href=")")
			.append(home_url)
			.append("#versions\" aria-label=\"")
			.append(text("versions"))
			.append("\">")
			.append(html_escape(version))
			.append(R"(</a><form class="search" role="search"><label class="visually-hidden" for="doc-search">)")
			.append(text("search"))
			.append(R"(</label><input id="doc-search" type="search" autocomplete="off" placeholder=")")
			.append(text("search"))
			.append("\" data-search-index=\"")
			.append(index)
			.append("\" data-empty=\"")
			.append(text("emptySearch"))
			.append("\" data-failed=\"")
			.append(text("failedSearch"))
			.append("\" aria-controls=\"search-results\">"
				"<ul id=\"search-results\" class=\"search-results\" hidden></ul>"
				"<p id=\"search-feedback\" role=\"status\"></p></form>"
				"<label class=\"theme-control\" hidden><span class=\"visually-hidden\">")
			.append(text("theme"))
			.append("</span><select><option value=\"dark\">")
			.append(text("dark"))
			.append("</option><option value=\"light\">")
			.append(text("light"))
			.append("</option></select></label>")
			.append(language_menu(route, current))
			.append("</header>\n");

		html.append(body).append("\n</body></html>\n");
		return html;
	}

	[[nodiscard]] std::string landing_navigation(const std::string &route) const
	{
		struct landing_entry
		{
			const char *id = nullptr;
			const char *title = nullptr;
			const char *description = nullptr;
		};
		constexpr landing_entry entries[] = {
			{
				.id = "getting-started.introduction",
				.title = "getStarted",
				.description = "startDescription"
			},
			{
				.id = "examples.catalog",
				.title = "Examples",
				.description = "examplesDescription"
			},
			{
				.id = "api.index",
				.title = "API Reference",
				.description = "apiDescription"
			}
		};
		std::string cards {};
		std::set<const json*> featured {};

		for(auto &entry : entries)
		{
			auto found = std::ranges::find_if(pages, [&](const json *page) {
				return field(*page, "id") == entry.id;
			});
			if( found == pages.end() )
				continue;

			featured.insert(*found);
			cards.append(R"(<a class="entry-card" href=")")
				.append(html_escape(relative_url(route, page_route(**found, lang)))).append("\"><strong>")
				.append(text(entry.title)).append("</strong><span>").append(text(entry.description))
				.append("</span></a>");
		}
		std::string html {};
		if( not cards.empty() )
		{
			html.append(R"(<nav class="landing-entries" aria-label=")")
				.append(text("docEntries")).append("\">")
				.append(cards).append("</nav>");
		}
		// Show every other visible topic once, ordered as in the page map.
		// Each module's overview and its workflows belong in the same disclosure.
		struct topic_group
		{
			std::string name {};
			pages_t pages {};
		};
		std::vector<topic_group> groups {};

		for(auto *page : pages)
		{
			if( featured.contains(page) )
				continue;

			auto &name = field(*page, "module");
			auto group = std::ranges::find_if(groups, [&](const topic_group &topic) {
				return topic.name == name;
			});
			if( group == groups.end() )
				group = groups.insert(group, topic_group{.name = name, .pages = {}});

			if( page->contains("topic") and field(*page, "topic") == "module-overview" )
				group->pages.insert(group->pages.begin(), page);
			else
				group->pages.push_back(page);
		}
		if( groups.empty() )
			return html;

		html.append(R"(<section class="landing-catalog" id="topics"><h2>)").append(text("browseTopics"))
			.append("</h2><div class=\"topic-grid\">");

		for(auto &group : groups)
		{
			html.append("<details class=\"topic-group\"><summary>").append(text(group.name))
				.append("</summary><ul>");

			for(auto *page : group.pages)
			{
				auto &local = translation(*page, lang);

				html.append("<li><a href=\"")
					.append(html_escape(relative_url(route, page_route(*page, lang))))
					.append("\">").append(html_escape(field(local, "title")))
					.append("</a></li>");
			}
			html += "</ul></details>";
		}
		return html + "</div></section>";
	}

	[[nodiscard]] std::string landing(const std::string &route) const
	{
		std::string html = R"(<main class="landing docs-home" id="main-content"><header class="landing-intro"><h1>Riwo )" +
			text("docs") + "</h1><p>" + text("landingIntro") + "</p></header>";

		if( pages.empty() )
			html.append("<p>").append(text("empty")).append("</p>");
		else
			html += landing_navigation(route);

		// These named sections keep older links in the examples guide useful.
		auto help = [&](const char *key) {
			return render_markdown(label(key), contract, lang, route, published_only, {}, labels).html;
		};
		html.append(R"(<div class="landing-resources"><section id="build"><h2>)").append(text("build"))
			.append("</h2>")
			.append(help("buildHelp"))
			.append("<pre><code class=\"language-sh\">cmake -S . -B build -DRIWO_BUILD_EXAMPLES=ON\n"
				"cmake --build build --config Release --target riwo.example.core.execution</code></pre></section>"
				"<section id=\"websocket\"><h2>")
			.append(text("websocket"))
			.append("</h2>")
			.append(help("socketHelp"))
			.append("<pre><code class=\"language-sh\">cmake -S . -B build -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_HTTP=ON -DRIWO_BUILD_WEBSOCKET=ON\n"
				"cmake --build build --config Release --target riwo.example.websocket.server riwo.example.websocket.client</code></pre></section></div>"
				"<section id=\"versions\"><h2>")
			.append(text("versions"))
			.append("</h2><a href=\"")
			.append(html_escape(relative_url(route, home)))
			.append("\">Riwo ")
			.append(html_escape(version))
			.append("</a></section></main>");

		return document(route, "Riwo " + label("docs"), html);
	}

	[[nodiscard]] std::string article(const std::string &route, const pages_t &sequence,
		size_t position, const rendered_markdown &rendered)
	{
		auto &page = *sequence[position];
		auto &local = translation(page, lang);

		std::string current_key {};
		for(auto &item : page.at("navigation").array())
			current_key.append(item.dump()).append("/");

		auto &links = sidebar_links[route.substr(0, route.rfind('/'))];
		std::string html = R"(<div class="page-layout"><nav class="sidebar" data-version=")" +
			html_escape(version) + "\" aria-label=\"" + text("navigation") +
			R"("><details open data-collapse-at="52rem"><summary>)" + text("navigation") +
			"</summary>" + branches(tree, route, page, current_key, links) + "</details></nav>";

		if( not rendered.headings.empty() )
		{
			html.append(R"(<aside class="contents" aria-label=")")
				.append(text("toc"))
				.append(R"("><details open data-collapse-at="68rem"><summary>)")
				.append(text("toc"))
				.append("</summary><ul>");

			for(auto &h : rendered.headings)
			{
				std::string title = html_escape(h.title);
				for(size_t split = 0; (split = title.find("::", split)) != std::string::npos;)
				{
					split += 2;
					title.insert(split, "<wbr>");
				}
				html.append("<li class=\"toc-level-").append(std::to_string(h.level)).append("\"><a href=\"#")
					.append(html_escape(h.anchor)).append("\">").append(title).append("</a></li>");
			}
			html += "</ul></details></aside>";
		}
		html.append(R"(<main class="article" id="main-content"><nav class="breadcrumbs" aria-label=")")
			.append(text("breadcrumbs")).append("\">").append(breadcrumbs(page, route));

		html.append("</nav><h1>").append(html_escape(field(local, "title")))
			.append(R"(</h1><p class="page-meta" data-status=")").append(html_escape(field(local, "status")))
			.append("\">").append(text(field(page, "type"))).append(" · Riwo ")
			.append(html_escape(field(page, "version"))).append(" · ").append(text(field(local, "status")))
			.append("</p>").append(rendered.html);

		html.append(R"(<nav class="adjacent" aria-label=")")
			.append(text("navigation")).append("\">");

		if( position > 0 )
		{
			html.append("<div><small>").append(text("previous")).append("</small>")
				.append(page_link(*sequence[position-1], route)).append("</div>");
		}
		if( position+1 < sequence.size() )
		{
			html.append("<div><small>").append(text("next")).append("</small>")
				.append(page_link(*sequence[position+1], route)).append("</div>");
		}
		return document(route, field(local, "title"), html + "</nav></main></div>", &page);
	}

	[[nodiscard]] std::string not_found(const std::string &route, const std::string &base_url) const
	{
		std::string base = base_url;
		if( not base.empty() and base.back() != '/' )
			base += '/';

		return document(route, label("notFound"),
			R"(<main id="main-content" class="landing"><h1>)" + text("notFound") +
			"</h1><a href=\"" + html_escape(relative_url(route, home)) + "\">" + text("home") +
			"</a></main>", nullptr, base.empty() ? std::string{} : base + route);
	}
};

void write_repository_documents(const documentation_contract &contract, const fs::path &output, bool published_only)
{
	for(auto &[path, entries] : repository_documents(contract, published_only))
	{
		auto route = repository_route(path);
		auto title = html_escape(path);

		std::string html = "<!doctype html>\n<html lang=\"en\" data-theme=\"dark\"><head><meta charset=\"utf-8\">"
			"<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\"><title>";

		html.append(title).append("</title><script src=\"").append(relative_url(route, "assets/theme.js"))
			.append(R"("></script><link rel="stylesheet" href=")").append(relative_url(route, "assets/docs.css"))
			.append("\"><script defer src=\"").append(relative_url(route, "assets/syntax.js"))
			.append(R"("></script></head><body><main class="article source-view"><h1>)")
			.append(title).append("</h1>\n");

		if( path.ends_with('/') )
		{
			html += "<ul>\n";
			for(auto &entry : entries)
			{
				html.append("<li><a href=\"")
					.append(html_escape(relative_url(route, repository_route(entry))))
					.append("\">").append(html_escape(entry.substr(path.size())))
					.append("</a></li>\n");
			}
			html += "</ul>\n";
		}
		else
		{
			auto source = read_file (
				contract.repository_root / fs::path(std::u8string(path.begin(), path.end()))
			);
			bool cpp = path.ends_with(".cpp") or path.ends_with(".h") or path.ends_with(".hpp");

			html.append("<pre><code class=\"language-").append(cpp ? "cpp" : "text").append("\">")
				.append(html_escape(source)).append("</code></pre>\n");
		}
		write_file(output / route, html + "</main></body></html>\n");
	}
}

} // namespace

repository_documents_t repository_documents(const documentation_contract &contract, bool published_only)
{
	repository_documents_t documents {};
	std::set<std::string> directories {};

	for(auto &page : contract.pages.at("pages").array())
	{
		for(auto &item : page.at("localizations").object() | std::views::values)
		{
			if( published_only and field(item, "status") != "published" )
				continue;

			if( page.contains("example_id") )
			{
				auto &example = contract.example(field(page, "example_id"));
				documents.try_emplace(field(example, "source"));
			}
			auto links = contract.repository_links.find(field(item, "source"));
			if( links == contract.repository_links.end() )
				continue;

			for(auto &path : links->second)
			{
				documents.try_emplace(path);
				if( path.ends_with('/') )
					directories.insert(path);
			}
		}
	}
	// A directory link exposes runnable examples even when their walkthrough
	// is still in draft. The manifest limits the files included from a checkout.
	for(auto &directory : directories)
	{
		for(auto &example : contract.examples.at("examples").array())
		{
			auto &path = field(example, "source");
			if( path.starts_with(directory) )
				documents.try_emplace(path);
		}
		auto &entries = documents.at(directory);
		for(auto &path : documents | std::views::keys)
		{
			if( path != directory and path.starts_with(directory) and not path.ends_with('/') )
				entries.insert(path);
		}
	}
	return documents;
}

void build_site(const documentation_contract &contract, const fs::path &source,
	const fs::path &output, const std::string &base_url, bool published_only)
{
	json messages = read_json(source / "assets/ui.json");
	auto &default_locale = field(contract.locales, "default_locale");

	pages_t locales {};
	for(auto &locale : contract.locales.at("locales").array())
	{
		if( locale.at("enabled").boolean() )
			locales.push_back(&locale);
	}
	pages_t ordered {};

	for(auto &page : contract.pages.at("pages").array())
		ordered.emplace_back(&page);

	std::ranges::sort(ordered, [](const json *a, const json *b)
	{
		auto x = a->at("order").integer(), y = b->at("order").integer();
		return x == y ? field(*a, "id") < field(*b, "id") : x < y;
	});
	auto &version = field(contract.pages, "version");

	for(auto *locale : locales)
	{
		auto &lang = field(*locale, "id");
		auto &labels = messages.at(messages.contains(lang) ? lang : "en");

		locale_site site {
			.contract = contract,
			.locale = *locale,
			.labels = labels,
			.locales = locales,
			.pages = {},
			.references = {},
			.tree = {},
			.published_only = published_only,
			.lang = lang,
			.home = lang + "/index.html",
			.version = version
		};
		std::set<std::string> primary {};
		size_t article_count = 0;

		for(auto *page : ordered)
		{
			if( published_only and field(translation(*page, lang), "status") != "published" )
				continue;

			++article_count;
			if( page->contains("primary") )
				primary.insert(field(*page, "primary"));

			if( page->contains("origin") )
			{
				site.references[field(*page, "origin")].push_back(page);
				continue;
			}
			site.pages.push_back(page);
			site.tree.insert(*page);
		}
		// Page and entity translation statuses are paired by the content contract.
		// Store symbols on their owning page so their labels and URLs share its locale.
		std::map<std::string, json::array_t> symbols {};
		std::set<std::string> visible_api {};

		for(auto &entity : contract.api.at("entities").array())
		{
			if( published_only and field(translation(entity, lang), "status") != "published" )
				continue;

			visible_api.insert(field(entity, "entity_id"));

			symbols[field(entity, "page_id")].emplace_back(json::object_t {
				{"id", field(entity, "entity_id")},
				{"name", field(entity, "qualified_name")},
				{"primary", primary.contains(field(entity, "entity_id"))},
				{"anchor", field(entity, "anchor")},
				{"signature", contract.declarations.at(field(entity, "entity_id")).spelling}
			});
		}
		std::map<std::string, std::string> example_links {};
		for(auto &example : contract.examples.at("examples").array())
		{
			std::string links {};
			for(auto &id : example.at("related_api").array())
			{
				if( visible_api.contains(id.string()) )
					links.append("- {{api:").append(id.string()).append("}}\n");
			}
			if( not links.empty() )
			{
				example_links.emplace(field(example, "page_id"),
					"\n\n## " + site.label("API Reference") + " {#related-api}\n\n" + links
				);
			}
		}
		json::array_t entries {};
		std::string search_path = "assets/search/" + lang + ".json";
		progress_counter articles("Rendering " + lang + " articles", article_count);

		auto write_article = [&](const pages_t &sequence, size_t i)
		{
			auto &page = *sequence[i];
			auto &local = translation(page, lang);

			auto route = page_route(page, lang);
			auto body = contract.article_body(page, lang);

			if( page.contains("example_id") )
			{
				auto &example = contract.example(field(page, "example_id"));
				auto &path = field(example, "source");
				auto target = "]({{repo:" + path + "}})";

				if( body.find(target) == std::string::npos )
					body.insert(0, std::string("[").append(path).append(target).append("\n\n"));
			}
			auto related = example_links.find(field(page, "id"));

			auto rendered = render_markdown (
				related == example_links.end() ? body : body + related->second,
				contract, lang, route, published_only, page, labels
			);
			write_file(output / route, site.article(route, sequence, i, rendered));
			auto &status = field(local, "status");

			entries.emplace_back(json::object_t {
				{"id", field(page, "id")},
				{"title", field(local, "title")},
				{"module", field(page, "module")},
				{"url", relative_url(search_path, route)},
				{"text", body},
				{"status", status},
				{"symbols", std::move(symbols[field(page, "id")])},
				{"statusLabel", status == "published" ? "" : site.label(status)}
			});
			articles.advance(route);
		};
		// The sidebar and previous/next links use the same order within each topic.
		for(auto &sequence : site.references | std::views::values)
		{
			std::ranges::sort(sequence, [&](const json *a, const json *b) {
				return field(translation(*a, lang), "title") < field(translation(*b, lang), "title");
			});
		}
		if( not site.references.empty() )
			write_file(output / ("assets/navigation/" + lang + ".js"), site.reference_index());

		for(size_t i=0; i<site.pages.size(); ++i)
			write_article(site.pages, i);

		for(auto &sequence : site.references | std::views::values)
		{
			for(size_t i=0; i<sequence.size(); ++i)
				write_article(sequence, i);
		}
		report_progress("Writing ", lang, " search index and landing pages");
		auto index = json(std::move(entries)).dump();
		write_file(output / search_path, index + "\n");

		// External script data permits offline search when file URLs cannot use fetch().
		write_file(output / ("assets/search/" + lang + ".js"), "window.riwoLocalSearch = " + index + ";\n");
		write_file(output / site.home, site.landing(site.home));

		auto error_route = lang + "/404.html";
		write_file(output / error_route, site.not_found(error_route, base_url));

		if( lang == default_locale )
		{
			write_file(output / "index.html", site.landing("index.html"));
			write_file(output / "404.html", site.not_found("404.html", base_url));
		}
		if( lang == "zh-CN" )
			write_file(output / "zh-CN.html", site.landing("zh-CN.html"));
	}
	report_progress("Copying site assets and rendering repository files");
	for(auto asset : {"docs.css", "docs.js", "theme.js", "syntax.js"})
		write_file(output / "assets" / asset, read_file(source / "assets" / asset));

	write_repository_documents(contract, output, published_only);
}

} // namespace docs
