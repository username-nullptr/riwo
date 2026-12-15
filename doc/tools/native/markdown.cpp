// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "markdown.h"
#include <riwo/core/percent_encoding.h>
#include <regex>

namespace docs { namespace
{

struct article_links
{
	const documentation_contract &contract;

	const std::string &locale;
	const std::string &route;

	bool published_only = false;
	const json &labels;

	[[nodiscard]] std::string link(const std::string &target, const std::string &label) const
	{
		auto resolved = resolve_article_link (
			contract, locale, route, article_format::html, published_only, target, label
		);
		if( resolved.url.empty() )
			return html_escape(resolved.label);

		return "<a href=\"" + html_escape(resolved.url) + "\">" +
			html_escape(resolved.label) + "</a>";
	}

	[[nodiscard]] std::string inline_text(const std::string &text) const
	{
		static const std::regex token (
			R"(`([^`]+)`|(\{\{(?:api|page|repo):[^{}]+\}\})|\[([^\]]+)\]\(([^)]+)\))"
		);
		std::string html {};
		size_t cursor = 0;

		for(std::sregex_iterator it(text.begin(), text.end(), token), end; it != end; ++it)
		{
			auto &m = *it;
			auto pos = static_cast<size_t>(m.position());

			html += html_escape(text.substr(cursor, pos - cursor));
			if( m[1].matched )
				html.append("<code>").append(html_escape(m[1])).append("</code>");

			else if( m[2].matched )
				html += link(m[2], {});
			else
				html += link(m[4], m[3]);

			cursor = pos + m.length();
		}
		return html + html_escape(text.substr(cursor));
	}

	[[nodiscard]] std::string member_summary(const std::vector<const json*> &entities,
		const std::map<std::string, std::string> &member_titles) const
	{
		auto groups = group_entities(contract, entities);
		std::string html {};

		for(auto category : api_categories_v)
		{
			auto group = groups.find(category);
			if( group == groups.end() )
				continue;

			html.append("<section class=\"api-category\"><h3>")
				.append(html_escape(labels.at("apiGroups").at(category).string()))
				.append("</h3>\n");

			html += "<ul class=\"api-summary\">\n";
			for(auto &overloads : group->second | std::views::values)
			{
				for(auto *entity : overloads)
				{
					auto &anchor = entity->at("anchor").string();

					html.append("<li><a href=\"#").append(html_escape(anchor))
						.append("\"><code>").append(html_escape(member_titles.at(anchor)))
						.append("</code></a></li>\n");
				}
			}
			html += "</ul></section>\n";
		}
		return html;
	}

	void append_index(const std::string &module, rendered_markdown &result) const
	{
		auto groups = group_entities(contract,
			module_index_entries(contract, module, locale, published_only)
		);
		for(auto category : api_categories_v)
		{
			auto group = groups.find(category);
			if( group == groups.end() )
				continue;

			auto &title = labels.at("apiGroups").at(category).string();
			auto anchor = "api-" + module + "-" + category;

			result.headings.push_back ({
				.level = 3, .anchor = anchor, .title = title
			});
			result.html.append(R"(<section class="api-category"><h3 id=")")
				.append(html_escape(anchor)).append("\">").append(html_escape(title))
				.append("</h3>\n<ul class=\"api-index\">\n");

			for(auto &[name, entries] : group->second)
			{
				auto &id = entries.front()->at("entity_id").string();

				auto [label, url] = resolve_article_link (
					contract, locale, route, article_format::html,
					published_only, "{{api:" + id + "}}"
				);
				result.html.append("<li><a href=\"").append(html_escape(url))
					.append("\"><code>").append(html_escape(name))
					.append("</code></a></li>\n");
			}
			result.html += "</ul></section>\n";
		}
	}
};

std::string trim(const std::string &s)
{
	auto start = s.find_first_not_of(" \t\r\n");
	return start == std::string::npos ?
		std::string() : s.substr(start, s.find_last_not_of(" \t\r\n") - start + 1);
}

} //namespace

std::string html_escape(const std::string &text)
{
	std::string out {};
	for(char c : text)
	{
		switch( c )
		{
		case '&' : out += "&amp;" ; break;
		case '<' : out += "&lt;"  ; break;
		case '>' : out += "&gt;"  ; break;
		case '"' : out += "&quot;"; break;
		case '\'': out += "&#39;" ; break;
		default  : out += c;
		}
	}
	return out;
}

std::string relative_url(const std::string &from_page, const std::string &destination)
{
	auto parent = fs::path(from_page).parent_path();
	return fs::path(destination)
		.lexically_relative(parent.empty() ? "." : parent).generic_string();
}

std::string repository_route(const std::string &path)
{
	return "repo-files/" + path + (path.ends_with('/') ? "index.html" : ".html");
}

article_link resolve_article_link(const documentation_contract &contract, const std::string &locale,
	const std::string &route, article_format format, bool published_only, const std::string &target,
	std::string label, const fs::path &markdown_output)
{
	static const std::regex internal (
		R"(^\{\{(api|page):([A-Za-z0-9_.-]+)(#[A-Za-z0-9_.-]+)?\}\}$)"
	);
	std::smatch match {};
	std::string url = target;

	if( std::regex_match(target, match, internal) )
	{
		std::string id = match[2];
		std::string fragment = match[3];
		const json *symbol = nullptr;

		if( match[1] == "api" )
		{
			auto &entity = contract.entity(id);
			id = entity.at("page_id").string();
			symbol = &entity;

			if( label.empty() )
			{
				label = entity.at("qualified_name").string();
				if( format == article_format::markdown )
				{
					label.insert(0, 1, '`');
					label += '`';
				}
			}
			if( published_only and entity.at("localizations").at(locale).at("status").string() != "published" )
				return {.label = label, .url = {}};
		}
		auto &page = contract.page(id);
		if( symbol and page.at("primary").string() != symbol->at("entity_id").string() )
			fragment = "#" + symbol->at("anchor").string();

		auto &translated = page.at("localizations").at(locale);
		if( label.empty() )
			label = translated.at("title").string();

		if( published_only and translated.at("status").string() != "published" )
			return {.label = label, .url = {}};

		auto suffix = format == article_format::html ?
			".html" : ".md";

		url = relative_url(route, std::string(locale)
			.append("/").append(page.at("slug").string()).append(suffix)
		);
		url += fragment;
	}
	else if( target.starts_with("{{repo:") and target.ends_with("}}") )
	{
		auto path = target.substr(7, target.size() - 9);
		if( format == article_format::markdown )
		{
			auto destination = contract.repository_root / path;
			auto relative = destination.lexically_relative((markdown_output / route).parent_path());

			auto utf8 = (relative.empty() ? destination : relative).generic_u8string();
			url = riwo::to_percent_encoding(std::string(utf8.begin(), utf8.end()), "/:");

			if( relative.empty() )
				url.insert(0, url.starts_with("//") ? "file:" : "file:///");
		}
		else
			url = relative_url(route, repository_route(path));

		if( label.empty() )
			label = path;
	}
	else
	{
		static const std::regex scheme (
			R"(^[A-Za-z][A-Za-z0-9+.-]*:)"
		);
		static const std::regex allowed (
			R"(^(https?:|mailto:))", std::regex::icase
		);
		if( url.empty() or url.find_first_of(" \r\n\t\\") != std::string::npos or url.starts_with("//") or
			(std::regex_search(url, scheme) and not std::regex_search(url, allowed)) )
			riwo::runtime_error::loc_throw("invalid documentation URL: " + url);
	}
	return {.label = label, .url = url};
}

api_groups_t group_entities
(const documentation_contract &contract, const std::vector<const json*> &entities)
{
	api_groups_t groups {};
	for(auto *entity : entities)
	{
		auto &declaration = contract.declarations.at(entity->at("entity_id").string());
		groups[declaration.category][entity->at("qualified_name").string()].push_back(entity);
	}
	return groups;
}

std::vector<const json*> module_index_entries(const documentation_contract &contract,
	const std::string &module, const std::string &locale, bool published_only)
{
	std::vector<const json*> entities {};

	// Use the first visible declaration in manifest order for an overload
	// family. Detail pages and full-text search retain every declaration.
	std::set<std::string> names {};

	for(auto &entity : contract.api.at("entities").array())
	{
		if( entity.at("module").string() != module or
			not contract.declarations.at(entity.at("entity_id").string()).top_level )
			continue;

		if( published_only and
			entity.at("localizations").at(locale).at("status").string() != "published" )
			continue;

		if( names.insert(entity.at("qualified_name").string()).second )
			entities.push_back(&entity);
	}
	auto &pages = contract.pages.at("pages").array();

	if( entities.empty() and std::ranges::none_of(pages, [&](const json &page) {
			return page.at("module").string() == module;
		}) )
		riwo::runtime_error::loc_throw("unknown API index module: " + module);
	return entities;
}

rendered_markdown render_markdown(const std::string &body, const documentation_contract &contract,
	const std::string &locale, const std::string &route, bool published_only, const json &page, const json &labels)
{
	static const std::regex heading (
		R"(^(#{2,4})\s+(.+?)\s+\{#([A-Za-z0-9][A-Za-z0-9_.-]*)\}\s*$)"
	);
	static const std::regex linked_title (
		R"(^\[([^\]]+)\]\([^)]+\)$)"
	);
	static const std::regex snippet (
		R"(^\{\{snippet:([A-Za-z0-9_.-]+)\}\}$)"
	);
	static const std::regex signature (
		R"(^\{\{signature:([A-Za-z0-9_.-]+)\}\}$)"
	);
	static const std::regex api_index (
		R"(^\{\{api-index:([^{}]+)\}\}$)"
	);
	static const std::regex alias (
		R"(^\{\{anchor:([A-Za-z0-9_.-]+)\}\}$)"
	);
	static const std::regex item (
		R"(^\s*([-*]|[0-9]+\.)\s+(.+)$)"
	);
	rendered_markdown result {};

	article_links links {
		.contract = contract,
		.locale = locale,
		.route = route,
		.published_only = published_only,
		.labels = labels
	};
	std::map<std::string, const json*> member_anchors {};
	std::map<std::string, std::string> member_titles {};

	std::vector<const json*> members {};
	size_t synopsis_position = std::string::npos;

	if( page.contains("entities") )
	{
		for(auto &id : page.at("entities").array())
		{
			auto &entity = contract.entity(id.string());
			if( published_only and
				entity.at("localizations").at(locale).at("status").string() != "published" )
				continue;

			if( not page.contains("origin") or id.string() != page.at("primary").string() )
				members.push_back(&entity);

			member_anchors.emplace(entity.at("anchor").string(), &entity);
		}
	}
	std::set<std::string> anchors {};
	std::string paragraph {};
	std::string list {};

	std::string language {};
	std::string code {};

	auto close_paragraph = [&]
	{
		if( not paragraph.empty() )
			result.html.append("<p>").append(links.inline_text(paragraph)).append("</p>\n");
		paragraph.clear();
	};
	auto close_list = [&]
	{
		if( not list.empty() )
			result.html.append("</").append(list).append(">\n");
		list.clear();
	};
	auto code_block = [&](const std::string &lang, const std::string &content)
	{
		result.html.append("<pre><code class=\"language-")
			.append(html_escape(lang)).append("\">").append(html_escape(content))
			.append("</code></pre>\n");
	};
	std::istringstream input(body);
	for(std::string line; std::getline(input, line); )
	{
		if( line.starts_with("```") )
		{
			close_paragraph();
			close_list();

			if( not language.empty() )
			{
				code_block(language, code);
				code.clear();
				language.clear();
			}
			else
			{
				language = trim(line.substr(3));
				if( language.empty() )
					language = "text";
			}
		}
		else if( not language.empty() )
			code.append(line).append("\n");
		else
		{
			std::smatch m {};
			auto trimmed = trim(line);

			if( std::regex_match(line, m, heading) )
			{
				close_paragraph();
				close_list();

				std::string title = m[2], anchor = m[3];
				if( not anchors.insert(anchor).second )
					riwo::runtime_error::loc_throw("duplicate anchor: " + anchor);

				int level = static_cast<int>(m.length(1));
				std::smatch label {};

				bool linked = std::regex_match(title, label, linked_title);
				std::string plain = linked ? label[1].str() : title;

				plain.erase(std::ranges::remove(plain, '`').begin(), plain.end());
				result.headings.push_back ({
					.level = level, .anchor = anchor, .title = plain
				});
				std::string tag = "h" + std::to_string(level);
				result.html.append("<").append(tag).append(" id=\"")
					.append(anchor).append("\"");

				if( linked )
					result.html += " class=\"linked-heading\"";
				result.html.append(">").append(links.inline_text(title));

				if( auto member = member_anchors.find(anchor); member != member_anchors.end() )
				{
					auto &kind = contract.declarations.at(member->second->at("entity_id").string()).category;
					member_titles.emplace(anchor, plain);

					result.html.append(" <span class=\"api-kind\">")
						.append(html_escape(labels.at("apiKinds").at(kind).string()))
						.append("</span>");
				}
				result.html.append("</").append(tag).append(">\n");

				if( anchor == "declarations" and not members.empty() )
					synopsis_position = result.html.size();
			}
			else if( std::regex_match(trimmed, m, alias) )
			{
				close_paragraph();
				close_list();

				result.html.append("<span id=\"")
					.append(m[1].str()).append("\"></span>\n");
			}
			else if( std::regex_match(trimmed, m, snippet) )
			{
				close_paragraph();
				close_list();
				code_block("cpp", contract.snippets.at(m[1]));
			}
			else if( std::regex_match(trimmed, m, signature) )
			{
				close_paragraph();
				close_list();

				result.html.append(R"(<pre class="api-signature"><code class="language-cpp">)")
					.append(html_escape(contract.declarations.at(m[1]).spelling))
					.append("</code></pre>\n");
			}
			else if( std::regex_match(trimmed, m, api_index) )
			{
				close_paragraph();
				close_list();
				links.append_index(m[1], result);
			}
			else if( std::regex_match(line, m, item) )
			{
				close_paragraph();
				if( std::string type = m[1].str().back() == '.' ? "ol" : "ul";
					list != type )
				{
					close_list();
					list = type;
					result.html.append("<").append(type).append(">\n");
				}
				result.html.append("<li>").append(links.inline_text(m[2])).append("</li>\n");
			}
			else
			{
				close_list();
				if( trimmed.empty() )
					close_paragraph();
				else
				{
					if( not paragraph.empty() )
						paragraph += ' ';
					paragraph += trimmed;
				}
			}
		}
	}
	if( not language.empty() )
		riwo::runtime_error::loc_throw("unclosed code fence in " + route);

	close_paragraph();
	close_list();

	if( synopsis_position != std::string::npos )
	{
		result.html.insert (
			synopsis_position, "<div class=\"api-synopsis\">" +
			links.member_summary(members, member_titles) + "</div>\n"
		);
	}
	return result;
}

} // namespace docs
