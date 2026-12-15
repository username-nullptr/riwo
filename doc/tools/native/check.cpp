// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "check.h"
#include "markdown.h"
#include "progress.h"
#include "shell.h"

#include <riwo/core/percent_encoding.h>
#include <riwo/core/jthread.h>

#include <unordered_set>
#include <regex>

namespace docs { namespace
{

void verify
(bool condition, const std::string &message, const std::source_location &loc = std::source_location::current())
{
	if( not condition )
		riwo::runtime_error::loc_throw(message, loc);
}

// Handle the entities produced by the site's UTF-8 HTML renderer.
[[nodiscard]] std::string unescape(std::string_view value)
{
	constexpr std::pair<std::string_view, char> entities[] = {
		{"&amp;", '&'}, {"&lt;", '<'}, {"&gt;", '>'}, {"&quot;", '"'},
		{"&#39;", '\''}, {"&#x27;", '\''}, {"&apos;", '\''}
	};
	std::string result {};
	for(std::size_t i=0; i<value.size(); ++i)
	{
		if( value[i] == '&' )
		{
			bool replaced = false;
			for(auto &[entity, c] : entities)
			{
				if( not value.substr(i).starts_with(entity) )
					continue;

				result += c;
				i += entity.size() - 1;

				replaced = true;
				break;
			}
			if( replaced )
				continue;
		}
		result += value[i];
	}
	return result;
}

[[nodiscard]] std::string percent_decode(std::string_view url)
{
	// Validate escapes and reject encoded NULs before handing the URL to core.
	for(auto i=url.find('%'); i!=std::string_view::npos; i=url.find('%', i + 3))
	{
		auto escape = url.substr(i + 1, 2);
		if( escape.size() != 2 )
			riwo::runtime_error::loc_throw("incomplete percent escape in " + std::string(url));

		if( escape == "00" or escape.find_first_not_of("0123456789ABCDEFabcdef") != std::string_view::npos )
			riwo::runtime_error::loc_throw("invalid percent escape in " + std::string(url));
	}
	return riwo::from_percent_encoding(url);
}

struct html_tag
{
	std::string name {};
	std::map<std::string, std::string> attributes {};
};

[[nodiscard]] bool space(char c) {
	return std::isspace(static_cast<std::uint8_t>(c)) != 0;
}

// Generated tags use quoted values and may have boolean attributes such as "open".
[[nodiscard]] html_tag read_tag(std::string_view tag)
{
	html_tag result {};
	std::size_t i = 0;

	auto name = [&]
	{
		auto begin = i;
		while( i < tag.size() and not space(tag[i]) and tag[i] != '=' and tag[i] != '/' )
			++i;

		verify(i != begin, "expected a tag or attribute name");
		return std::string(tag.substr(begin, i - begin));
	};
	auto skip_space = [&] { while( i < tag.size() and space(tag[i]) ) ++i; };
	result.name = name();
	skip_space();

	while( i < tag.size() and tag[i] != '/' )
	{
		auto key = name();
		std::string value {};
		skip_space();

		if( i < tag.size() and tag[i] == '=' )
		{
			++i;
			skip_space();
			verify(i < tag.size() and (tag[i] == '"' or tag[i] == '\''), "unquoted attribute " + key);

			auto end = tag.find(tag[i], i + 1);
			verify(end != std::string_view::npos, "unterminated attribute " + key);

			value = unescape(tag.substr(i + 1, end - i - 1));
			i = end + 1;
			skip_space();
		}
		verify(result.attributes.emplace(key, std::move(value)).second,
			"duplicate attribute " + key
		);
	}
	return result;
}

struct html_document
{
	std::string lang {}, title {}, heading {}, base {}, search {}, status {};
	std::set<std::string> ids {};
	std::vector<std::string> links, catalog_links {};
	std::map<std::string, std::string> translations {};
};

[[nodiscard]] html_document parse_html(const std::string &html)
{
	html_document doc {};
	std::size_t h1 = 0;

	std::string *capture = nullptr;
	std::vector<std::string> open_tags;
	std::size_t catalog_depth = 0;

	static const std::set<std::string> void_tags {
		"area", "base", "br", "col", "embed", "hr", "img", "input",
		"link", "meta", "param", "source", "track", "wbr"
	};
	for(std::size_t i=0; i<html.size(); )
	{
		auto start = html.find('<', i);
		if( start == std::string::npos )
			start = html.size();

		if( capture )
			*capture += unescape(std::string_view(html).substr(i, start - i));

		if( start == html.size() )
			break;

		auto end = html.find('>', start + 1);
		verify(end != std::string::npos, "unterminated HTML tag");

		auto tag = std::string_view(html).substr(start + 1, end - start - 1);
		i = end + 1;

		if( tag == "/h1" or tag == "/title" )
			capture = nullptr;

		if( tag.starts_with('!') )
			continue;

		if( tag.starts_with('/') )
		{
			auto closing = tag.substr(1);
			verify(not open_tags.empty() and open_tags.back() == closing,
				"unexpected HTML closing tag " + std::string(closing)
			);
			if( open_tags.size() == catalog_depth )
				catalog_depth = 0;

			open_tags.pop_back();
			continue;
		}
		auto [name, attrs] = read_tag(tag);
		if( not void_tags.contains(name) )
			open_tags.push_back(name);

		if( name == "ul" and attrs.contains("class") and attrs.at("class") == "api-index" )
			catalog_depth = open_tags.size();

		if( name == "html" )
			doc.lang = attrs["lang"];

		if( name == "title" )
			capture = &doc.title;

		if( name == "h1" )
		{
			++h1;
			capture = &doc.heading;
		}
		if( name == "base" )
			doc.base = attrs["href"];

		if( attrs.contains("data-status") )
			doc.status = attrs["data-status"];

		if( attrs.contains("id") )
			verify(doc.ids.insert(attrs["id"]).second, "duplicate HTML ID " + attrs["id"]);

		if( (name == "a" or name == "link") and attrs.contains("href") )
			doc.links.push_back(attrs["href"]);

		if( catalog_depth and name == "a" and attrs.contains("href") )
			doc.catalog_links.push_back(attrs["href"]);

		if( name == "a" and attrs.contains("hreflang") and attrs.contains("href") )
			doc.translations.emplace(attrs["hreflang"], attrs["href"]);

		if( attrs.contains("src") )
			doc.links.push_back(attrs["src"]);

		if( attrs.contains("data-search-index") )
		{
			doc.search = attrs["data-search-index"];
			doc.links.push_back(doc.search);
		}
	}
	if( not open_tags.empty() )
		riwo::runtime_error::loc_throw("unclosed HTML tag " + open_tags.back());

	verify(h1 == 1 and not doc.heading.empty(), "expected one nonempty h1");
	verify(not doc.title.empty(), "missing title");
	return doc;
}

struct site_route
{
	std::string locale {}, html_lang {};
	const json *page = nullptr;
};
using routes_t = std::map<std::string, site_route>;
using documents_t = std::map<std::string, html_document>;

[[nodiscard]] fs::path utf8_path(std::string_view path) {
	return { std::u8string(path.begin(), path.end()) };
}

// Populate a fixed set of routes. Only the task cursor, progress and errors
// are shared between workers. All cross-page checks run after they join.
void read_documents(const fs::path &output, documents_t &docs)
{
	progress_counter pages("Checking HTML pages", docs.size());
	auto next = docs.begin();

	std::mutex mutex;
	std::map<std::string, std::exception_ptr> errors {};

	auto read = [&]
	{
		for(;;)
		{
			std::unique_lock lock(mutex);
			if( next == docs.end() or not errors.empty() )
				return ;

			auto &[route, doc] = *next++;
			lock.unlock();
			try {
				doc = parse_html(read_file(output / utf8_path(route)));
			}
			catch(...)
			{
				lock.lock();
				errors.emplace(route, std::current_exception());
				return ;
			}
			lock.lock();
			pages.advance(route);
		}
	};
	{
		auto limit = std::min<std::size_t>(8, std::thread::hardware_concurrency());
		std::vector<riwo::jthread> workers {};

		for(std::size_t i=1; i<std::min(limit, docs.size()); ++i)
			workers.emplace_back(read);
		read();
	}
	if( not errors.empty() )
	{
		auto &[route, error] = *errors.begin();
		try {
			std::rethrow_exception(error);
		}
		catch(const std::exception &ex) {
			riwo::runtime_error::loc_throw(route + ": " + ex.what());
		}
	}
}

[[nodiscard]] std::string resolve_path(const std::string &route, const std::string &url_path,
	const std::string &base, const std::string &directory_index = "index.html")
{
	if( url_path.empty() )
		return route;

	auto path = percent_decode(url_path);
	verify(path.find('\\') == std::string::npos and path.find(':') == std::string::npos,
		std::string(route).append(" has an invalid site URL ").append(path)
	);
	fs::path target {};
	if( path.starts_with('/') )
	{
		verify(not base.empty() and path.starts_with(base),
			std::string(route).append(" links outside deployment base: ").append(path)
		);
		target = utf8_path(path.substr(base.size()));
	}
	else
		target = utf8_path(route).parent_path() / utf8_path(path);

	target = target.lexically_normal();

	verify(not target.has_root_path() and (target.empty() or *target.begin() != ".."),
		std::string(route).append(" links outside site: ").append(path)
	);
	if( path.ends_with('/') and not directory_index.empty() )
		target /= directory_index;

	auto utf8 = target.generic_u8string();
	return std::string(utf8.begin(), utf8.end());
}

[[nodiscard]] bool external_url(std::string_view url)
{
	if( url.starts_with("//") )
		return true;

	auto colon = url.find(':');
	if( colon == std::string_view::npos or colon == 0 or
		not std::isalpha(static_cast<std::uint8_t>(url[0])) )
		return false;

	return url.substr(1, colon - 1).find_first_not_of (
		"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789+-."
	) == std::string_view::npos;
}

void check_link(const fs::path &output, const documents_t &docs,
	std::unordered_set<std::string> &files, const std::string &base,
	const std::string &route, const std::string &href)
{
	if( external_url(href) )
		return ;

	auto hash = href.find('#');
	auto raw_path = href.substr(0, hash);
	auto target = resolve_path(route, raw_path.substr(0, raw_path.find('?')), base);

	// Repeated sidebar links share a file check, but each fragment must resolve.
	if( files.insert(target).second )
	{
		verify(fs::is_regular_file(output / utf8_path(target)),
			std::string(route).append(" links to missing ").append(href)
		);
	}
	if( hash != std::string::npos and hash + 1 < href.size() )
	{
		auto anchor = percent_decode(std::string_view(href).substr(hash + 1));

		verify(docs.contains(target) and docs.at(target).ids.contains(anchor),
			std::string(route).append(" links to missing anchor ").append(href)
		);
	}
}

void check_module_indexes(const routes_t &routes, const documents_t &docs,
	const documentation_contract &contract, const std::string &locale, bool published_only)
{
	std::set<std::string> modules {};
	for(auto &[route, info] : routes)
	{
		if( info.locale != locale or not info.page )
			continue;

		auto &id = info.page->at("id").string();
		auto &links = docs.at(route).catalog_links;

		if( id == "api.index" )
			verify(links.empty(), route + " should list modules only");

		if( not id.starts_with("api.index.") )
			continue;

		auto &module = info.page->at("module").string();
		verify(modules.insert(module).second, "duplicate API index for " + module);

		std::set actual(links.begin(), links.end());
		verify(actual.size() == links.size(), route + " has a duplicate API catalog link");

		for(auto &url : actual)
		{
			verify(url.find('#') == std::string::npos,
				std::string(route).append(" must link to the top of the symbol page: ").append(url)
			);
		}
		for(auto *entity : module_index_entries(contract, module, locale, published_only))
		{
			auto &symbol = entity->at("entity_id").string();

			auto target = resolve_article_link(contract, locale, route,
				article_format::html, published_only, "{{api:" + symbol + "}}"
			);
			verify(actual.erase(target.url) == 1,
				std::string(route).append(" is missing the API catalog link for ").append(symbol)
			);
		}
		verify(actual.empty(), route + " contains an unexpected API catalog link");
	}
	if( not published_only )
	{
		for(auto &entity : contract.api.at("entities").array())
		{
			auto &module = entity.at("module").string();
			verify(modules.contains(module), "missing API index for " + module);
		}
	}
}

void check_search(const fs::path &output, const routes_t &routes, const documents_t &docs,
	const documentation_contract &contract, const std::string &locale, bool published_only)
{
	std::string filename = "assets/search/" + locale + ".json";
	auto search = read_json(output / filename);

	std::set<std::string> indexed {};
	std::map<std::string, const json*> symbols {};

	for(auto &entity : contract.api.at("entities").array())
		symbols.emplace(entity.at("entity_id").string(), &entity);

	for(auto &entry : search.array())
	{
		auto target = resolve_path(filename, entry.at("url").string(), {});

		verify(routes.contains(target) and routes.at(target).page and routes.at(target).locale == locale,
			std::string(filename).append(" indexes an unexpected route ").append(target)
		);
		auto &page = *routes.at(target).page;
		auto &local = page.at("localizations").at(locale);

		verify (
			entry.at("id").string() == page.at("id").string() and
			entry.at("status").string() == local.at("status").string() and
			entry.at("title").string() == local.at("title").string() and
			entry.at("module").string() == page.at("module").string(),
			std::string(filename).append(" has stale metadata for ").append(target)
		);
		verify(indexed.insert(target).second,
			std::string(filename).append(" has a duplicate entry: ").append(target)
		);
		std::set<std::string> indexed_symbols {};

		for(auto &symbol : entry.at("symbols").array())
		{
			auto &id = symbol.at("id").string();

			verify(symbols.contains(id) and indexed_symbols.insert(id).second,
				std::string(filename).append(" has unexpected symbol ").append(id)
			);
			auto &entity = *symbols.at(id);
			auto &anchor = symbol.at("anchor").string();

			verify (
				entity.at("page_id").string() == page.at("id").string() and
				symbol.at("primary").boolean() == (page.contains("primary") and page.at("primary").string() == id) and
				symbol.at("name").string() == entity.at("qualified_name").string() and
				symbol.at("signature").string() == contract.declarations.at(id).spelling and
				anchor == entity.at("anchor").string() and docs.at(target).ids.contains(anchor),
				std::string(filename).append(" has stale symbol ").append(id)
			);
		}
		if( page.contains("entities") )
		{
			for(auto &id : page.at("entities").array())
			{
				if( published_only and
					symbols.at(id.string())->at("localizations").at(locale).at("status").string() !=
						"published" )
					continue;

				verify(indexed_symbols.contains(id.string()),
					filename + " is missing symbol " + id.string()
				);
			}
		}
	}
	for(auto &[route, info] : routes)
	{
		if( info.page and info.locale == locale )
			verify(indexed.contains(route), std::string(filename).append(" is missing ").append(route));
	}
	auto script = read_file(output / ("assets/search/" + locale + ".js"));

	verify(script == "window.riwoLocalSearch = " + search.dump() + ";\n",
		"stale offline search for " + locale
	);
}

struct markdown_page
{
	std::set<std::string> anchors {};
	std::vector<std::string> links {};
};

// A fenced C++ example can contain Markdown, including shorter fences and links.
[[nodiscard]] markdown_page inspect_markdown(const std::string &body, const std::string &route)
{
	static const std::regex anchor (
		R"md(^(?:#{2,4} .+ )?<a name="([A-Za-z0-9_.-]+)"></a>\s*$)md"
	);
	static const std::regex token (
		R"md(\\.|(`+).*?\1(?!`)|\[(?:\\.|[^\]\\])*\]\(([^)\s]+)\))md"
	);
	markdown_page page {};
	std::istringstream lines(body);
	std::string fence {};

	for(std::string line; std::getline(lines, line); )
	{
		auto first = line.find_first_not_of(' ');

		auto content = first <= 3 ?
			std::string_view(line).substr(first) : std::string_view(line);

		if( content.starts_with("```") or content.starts_with("~~~") )
		{
			auto end = content.find_first_not_of(content.front());
			auto marker = content.substr(0, end);

			if( fence.empty() )
				fence = marker;

			else if( marker.starts_with(fence) and
				content.find_first_not_of(" \t", marker.size()) == std::string::npos )
				fence.clear();
			continue;
		}
		if( not fence.empty() )
			continue;

		std::smatch match {};
		if( std::regex_match(line, match, anchor) )
		{
			verify(page.anchors.insert(match[1]).second,
				route + " has duplicate Markdown anchor " + match[1].str()
			);
		}
		for(std::sregex_iterator it(line.begin(), line.end(), token), end; it != end; ++it)
		{
			if( (*it)[2].matched )
				page.links.push_back((*it)[2]);
		}
	}
	return page;
}

} // namespace

void check_markdown_links
(const std::map<std::string, std::string> &files, const fs::path &repository, const fs::path &output)
{
	std::map<fs::path, markdown_page> pages {};
	for(auto &[path, body] : files)
		pages.emplace(output / utf8_path(path), inspect_markdown(body, path));

	for(auto &[file, page] : pages)
	{
		auto route = file.lexically_relative(output).generic_string();
		for(auto &href : page.links)
		{
			bool file_url = href.starts_with("file://");
			if( not file_url and external_url(href) )
				continue;

			auto hash = href.find('#');
			auto path = percent_decode(std::string_view(href).substr(0, href.find_first_of("?#")));

			if( file_url )
				path.erase(0, path.starts_with("file:///") ? 8 : 5);

			auto entry = utf8_path(path);
			verify (
				path.find('\\') == std::string::npos and
				(file_url ? entry.is_absolute() : not entry.has_root_path() and path.find(':') == std::string::npos),
				std::string(route).append(" has an invalid Markdown URL ").append(href)
			);
			auto target = (path.empty() ? file : file.parent_path() / entry).lexically_normal();
			auto destination = pages.find(target);

			if( destination == pages.end() )
			{
				auto build_path = target.lexically_relative(output);
				verify(build_path.empty() or *build_path.begin() == "..",
					std::string(route).append(" links to missing Markdown page ").append(href)
				);
				auto repo_path = target.lexically_relative(repository);
				verify (
					not repo_path.empty() and *repo_path.begin() != ".." and
					(fs::is_regular_file(target) or fs::is_directory(target)),
					std::string(route).append(" links to missing repository path ").append(href)
				);
				continue;
			}
			if( hash != std::string::npos and hash + 1 < href.size() )
			{
				auto id = percent_decode(std::string_view(href).substr(hash + 1));
				verify(destination->second.anchors.contains(id),
					std::string(route).append(" links to missing Markdown anchor ").append(href)
				);
			}
		}
	}
}

void check_site
(const documentation_contract &contract, const fs::path &output, const std::string &base_url, bool published_only)
{
	routes_t routes {};
	std::set<std::string> locales {};

	for(auto &locale : contract.locales.at("locales").array())
	{
		if( not locale.at("enabled").boolean() )
			continue;

		auto &id = locale.at("id").string();
		locales.insert(id);

		site_route landing {
			.locale = id,
			.html_lang = locale.at("html_lang").string()
		};
		routes.emplace(id + "/index.html", landing);
		routes.emplace(id + "/404.html", landing);

		if( id == contract.locales.at("default_locale").string() )
		{
			routes.emplace("index.html", landing);
			routes.emplace("404.html", landing);
		}
		if( id == "zh-CN" )
			routes.emplace("zh-CN.html", landing);

		for(auto &page : contract.pages.at("pages").array())
		{
			auto &local = page.at("localizations").at(id);

			if( published_only and local.at("status").string() != "published" )
				continue;

			std::string route = id + "/" + page.at("slug").string() + ".html";
			verify (
				routes.emplace(route, site_route {
					.locale = id, .html_lang = landing.html_lang, .page = &page
				}).second,
				"route collision: " + route
			);
		}
	}
	std::string base = base_url;
	if( not base.empty() and not base.ends_with('/') )
		base += '/';

	documents_t docs {};
	auto repository = repository_documents(contract, published_only);

	for(auto &route : routes | std::views::keys)
		docs.try_emplace(route);

	for(auto &path : repository | std::views::keys)
	{
		auto route = repository_route(path);
		verify(docs.try_emplace(route).second, "repository route collision: " + route);
	}
	read_documents(output, docs);
	for(auto &[route, info] : routes)
	{
		auto &doc = docs.at(route);
		verify(doc.lang == info.html_lang, "incorrect HTML language in " + route);
		verify(doc.ids.contains("main-content"), "missing main-content in " + route);

		if( info.page )
		{
			auto &page = *info.page;
			auto &local = page.at("localizations").at(info.locale);

			verify(doc.heading == local.at("title").string(), "incorrect page title in " + route);
			verify(doc.status == local.at("status").string(), "incorrect translation status in " + route);

			if( page.contains("origin") )
				verify(doc.ids.contains("related"), "missing source topic for " + route);
			else
			{
				for(auto &anchor :
					contract.schema.at("page_types").at(page.at("type").string()).at("required_sections").array())
				{
					verify(doc.ids.contains(anchor.string()),
						"missing required section " + route + "#" + anchor.string()
					);
				}
			}
		}
		if( route == "index.html" or route == "zh-CN.html" )
		{
			for(auto *anchor : {"build", "websocket", "versions"})
				verify(doc.ids.contains(anchor), "missing entry anchor " + route + "#" + anchor);
		}
		bool error_page = fs::path(route).filename() == "404.html";

		verify(doc.base == (error_page and not base.empty() ? base + route : ""),
			"incorrect deployment base for " + route
		);
		verify (
			not doc.search.empty() and
			resolve_path(route, doc.search, base) == "assets/search/" + info.locale + ".json",
			"incorrect search index in " + route
		);
		for(auto &locale : contract.locales.at("locales").array())
		{
			if( not locale.at("enabled").boolean() )
				continue;

			auto &id = locale.at("id").string();
			auto &lang = locale.at("html_lang").string();
			std::string destination = id + "/index.html";

			if( info.page )
			{
				std::string page_route = id + "/" + info.page->at("slug").string() + ".html";
				if( routes.contains(page_route) )
					destination = page_route;
			}
			verify (
				doc.translations.contains(lang) and
				resolve_path(route, doc.translations.at(lang), base) == destination,
				std::string(route).append(" has an incorrect language switch for ").append(id)
			);
		}
	}
	for(auto &[path, entries] : repository)
	{
		auto route = repository_route(path);
		const auto &doc = docs.at(route);

		verify(doc.heading == path and doc.title == path,
			"incorrect repository source title in " + route
		);
		for(auto &entry : entries)
		{
			auto link = relative_url(route, repository_route(entry));

			verify(std::ranges::find(doc.links, link) != doc.links.end(),
				std::string(route).append(" is missing repository directory entry ").append(entry)
			);
		}
	}
	for(auto &entry : fs::recursive_directory_iterator(output))
	{
		if( entry.path().extension() == ".html" )
		{
			auto path = entry.path().lexically_relative(output).generic_string();
			verify(docs.contains(path), "unexpected HTML file: " + path);
		}
	}
	size_t link_count = 0;
	for(auto &doc : docs | std::views::values)
		link_count += doc.links.size();

	progress_counter links("Checking links and anchors", link_count);
	std::unordered_set<std::string> files {};
	files.reserve(docs.size());

	for(auto &[route, doc] : docs)
	{
		for(auto &link : doc.links)
			check_link(output, docs, files, base, route, link);
		links.advance(route, doc.links.size());
	}
	for(auto &id : locales)
	{
		report_progress("Checking ", id, " API and search indexes");
		check_module_indexes(routes, docs, contract, id, published_only);
		check_search(output, routes, docs, contract, id, published_only);
	}
}

} // namespace docs
