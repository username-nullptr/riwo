// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_DOC_TOOLS_NATIVE_MARKDOWN_H
#define RIWO_DOC_TOOLS_NATIVE_MARKDOWN_H

#include "contract.h"

namespace docs
{

struct heading
{
	int level = 0;
	std::string anchor {};
	std::string title {};
};

struct rendered_markdown
{
	std::string html {};
	std::vector<heading> headings {};
};

struct article_link
{
	std::string label {};
	std::string url {};
};

enum class article_format {
	html, markdown
};

[[nodiscard]] article_link resolve_article_link (
	const documentation_contract &contract, const std::string &locale, const std::string &route,
	article_format format, bool published_only, const std::string &target, std::string label = {},
	const fs::path &markdown_output = {}
);

using api_groups_t = std::map <
	std::string, std::map<std::string, std::vector<const json*>>
>;

constexpr const char *api_categories_v[] = {
	"class", "struct", "union", "alias", "enum", "enumerator", "concept", "constructor",
	"destructor", "member-function", "field", "function", "constant", "macro"
};
[[nodiscard]] api_groups_t group_entities (
	const documentation_contract &contract, const std::vector<const json*> &entities
);
[[nodiscard]] std::vector<const json*> module_index_entries (
	const documentation_contract &contract, const std::string &module,
	const std::string &locale, bool published_only
);

[[nodiscard]] std::string html_escape(const std::string &text);
[[nodiscard]] std::string relative_url(const std::string &from_page, const std::string &destination);
[[nodiscard]] std::string repository_route(const std::string &path);

[[nodiscard]] rendered_markdown render_markdown(const std::string &body,
	const documentation_contract &contract, const std::string &locale, const std::string &route,
	bool published_only, const json &page, const json &labels
);

} // namespace docs


#endif //RIWO_DOC_TOOLS_NATIVE_MARKDOWN_H
