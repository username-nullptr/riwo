// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "browse.h"

#include <ranges>

#include "markdown.h"

#include <riwo/core/cxx/exception.h>
#include <regex>
#include <string>

namespace docs { namespace
{

[[nodiscard]] std::string cpp_block(const std::string &code)
{
	size_t fence_size = 3;
	for(size_t i=0; (i = code.find('`', i)) != std::string::npos; )
	{
		auto start = i;
		while( i < code.size() and code[i] == '`' )
			++i;
		fence_size = std::max(fence_size, i - start + 1);
	}
	std::string block {};
	block.reserve(2 * fence_size + code.size() + 6);
	block.append(fence_size, '`').append("cpp\n").append(code);

	if( not code.ends_with('\n') )
		block += '\n';

	block.append(fence_size, '`');
	block += '\n';
	return block;
}

struct browse_article
{
	const documentation_contract &contract;
	const std::string &locale;

	const json &labels;
	const fs::path &output;

	std::string route {};
	std::map<std::string, std::string> example_sources {};

	[[nodiscard]] std::string link(const std::string &target, const std::string &label = {}) const
	{
		auto resolved = resolve_article_link(contract, locale, route,
			article_format::markdown, false, target, label, output
		);
		return "[" + resolved.label + "](" + resolved.url + ")";
	}

	[[nodiscard]] std::string inline_text(const std::string &line) const
	{
		static const std::regex token (
			R"(`([^`]+)`|(\{\{(?:api|page|repo):[^{}]+\}\})|\[([^\]]+)\]\(([^)]+)\))"
		);
		std::string result {};
		size_t cursor = 0;

		for(std::sregex_iterator it(line.begin(), line.end(), token), end; it != end; ++it)
		{
			auto &m = *it;
			result.append(line, cursor, m.position() - cursor);

			if( m[1].matched )
			{
				auto source = example_sources.find(m[1]);
				result += source == example_sources.end() ?
					m.str() : link(source->second, m.str());
			}
			else if( m[2].matched )
				result += link(m[2]);
			else
				result += link(m[4], m[3]);

			cursor = m.position() + m.length();
		}
		return result.append(line, cursor);
	}

	[[nodiscard]] std::string index(const std::string &module) const
	{
		auto groups = group_entities(contract,
			module_index_entries(contract, module, locale, false)
		);
		std::string result {};

		for(auto category : api_categories_v)
		{
			auto group = groups.find(category);
			if( group == groups.end() )
				continue;

			result.append("### ").append(labels.at("apiGroups").at(category).string()).append("\n\n");
			for(auto &entries : group->second | std::views::values)
			{
				auto &id = entries.front()->at("entity_id").string();
				result.append("- ").append(link("{{api:" + id + "}}")).append("\n");
			}
			result += '\n';
		}
		if( not result.empty() )
			result.pop_back();
		return result;
	}

	[[nodiscard]] std::string member_summary(const std::vector<const json*> &members, const std::map<std::string, std::string> &titles) const
	{
		auto groups = group_entities(contract, members);
		std::string result = "\n";

		for(auto category : api_categories_v)
		{
			auto group = groups.find(category);
			if( group == groups.end() )
				continue;

			result.append("- **").append(labels.at("apiGroups").at(category).string()).append("**");
			for(auto &overloads : group->second | std::views::values)
			{
				for(auto *entity : overloads)
				{
					auto &anchor = entity->at("anchor").string();

					result.append(" · [").append(titles.at(anchor))
						.append("](#").append(anchor).append(")");
				}
			}
			result += '\n';
		}
		return result;
	}
};
}

std::string render_browse_markdown(const std::string &body, const documentation_contract &contract,
	const std::string &locale, const json &page, const json &labels, const fs::path &output)
{
	browse_article article {
		.contract = contract,
		.locale = locale,
		.labels = labels,
		.output = output,
		.route = locale + "/" + page.at("slug").string() + ".md",
		.example_sources = {}
	};
	const json *example = nullptr;

	for(auto &item : contract.examples.at("examples").array())
	{
		auto &path = item.at("source").string();
		article.example_sources.emplace(path, "{{repo:" + path + "}}");

		if( item.at("page_id").string() == page.at("id").string() )
			example = &item;
	}
	std::map<std::string, std::string> member_kinds {};
	std::vector<const json*> members {};

	if( page.contains("entities") )
	{
		for(auto &value : page.at("entities").array())
		{
			auto &entity = contract.entity(value.string());
			member_kinds.emplace(entity.at("anchor").string(),
				contract.declarations.at(value.string()).category
			);
			if( not page.contains("origin") or value.string() != page.at("primary").string() )
				members.push_back(&entity);
		}
	}
	static const std::regex heading (
		R"(^(#{2,4})[ \t]+(.+?)[ \t]+\{#([A-Za-z0-9][A-Za-z0-9_.-]*)\}\s*$)"
	);
	static const std::regex block (
		R"(^\s*\{\{(snippet|signature|api-index|anchor):([A-Za-z0-9_.-]+)\}\}\s*$)"
	);
	std::string result {};
	std::map<std::string, std::string> member_titles {};

	size_t synopsis_position = std::string::npos;
	std::istringstream lines(body);

	bool fenced = false;
	for(std::string line; std::getline(lines, line); )
	{
		std::smatch match {};
		if( line.starts_with("```") )
		{
			fenced = not fenced;
			result.append(line).append("\n");
		}
		else if( fenced )
			result.append(line).append("\n");

		else if( std::regex_match(line, match, heading) )
		{
			std::string anchor = match[3];

			// Explicit targets survive translation, punctuation and repeated overload names.
			result.append("<a name=\"").append(anchor).append("\"></a>\n\n")
				.append(match[1].str()).append(" ").append(article.inline_text(match[2]));

			if( auto kind = member_kinds.find(anchor); kind != member_kinds.end() )
			{
				member_titles.emplace(anchor, match[2].str());
				result.append(" · ").append(labels.at("apiKinds").at(kind->second).string());
			}
			result += '\n';

			if( anchor == "declarations" and not members.empty() )
				synopsis_position = result.size();
		}
		else if( std::regex_match(line, match, block) )
		{
			std::string id = match[2];
			if( match[1] == "api-index" )
				result += article.index(id);

			else if( match[1] == "anchor" )
				result.append("<a name=\"").append(id).append("\"></a>\n");

			else if( match[1] == "signature" )
				result += cpp_block(contract.declarations.at(id).spelling);
			else
				result += cpp_block(contract.snippets.at(id));
		}
		else
			result.append(article.inline_text(line)).append("\n");
	}
	if( fenced )
		riwo::runtime_error::loc_throw("unclosed code fence in " + article.route);

	if( synopsis_position != std::string::npos )
		result.insert(synopsis_position, article.member_summary(members, member_titles));

	if( example )
	{
		auto &path = example->at("source").string();

		auto url = resolve_article_link(contract, locale, article.route,
			article_format::markdown, false, article.example_sources.at(path), {}, output
		).url;

		if( result.find("](" + url + ")") == std::string::npos )
			result.insert(0, std::string("[`").append(path).append("`](").append(url).append(")\n\n"));
	}
	if( example and not example->at("related_api").array().empty() )
	{
		result.append("\n<a name=\"related-api\"></a>\n\n## ")
			.append(labels.at("API Reference").string()).append("\n\n");

		for(auto &id : example->at("related_api").array())
			result.append("- ").append(article.link("{{api:" + id.string() + "}}")).append("\n");
	}
	return result;
}

} // namespace docs
