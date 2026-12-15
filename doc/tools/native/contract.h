// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_DOC_TOOLS_NATIVE_CONTRACT_H
#define RIWO_DOC_TOOLS_NATIVE_CONTRACT_H

#include "json.h"
#include <unordered_map>
#include <set>

namespace docs
{

namespace fs = std::filesystem;

struct api_declaration
{
	std::string category {};
	std::string spelling {};

	bool top_level = false;
	std::string declared_in {};
};

struct documentation_contract
{
	json locales {}, pages {}, glossary {}, api {}, examples {}, schema {};

	std::map<std::string, std::string> snippets {};
	std::map<std::string, api_declaration> declarations {};

	fs::path repository_root {};
	std::map<std::string, std::set<std::string>> repository_links {};
	std::map<std::string, std::string> source_bodies {};

	// Offsets stay valid when a prepared contract is copied or moved.
	using index_t = std::unordered_map<std::string, std::size_t>;
	index_t page_index {}, entity_index {}, example_index {};

	[[nodiscard]] const json &page(const std::string &id) const;
	[[nodiscard]] const json &entity(const std::string &id) const;
	[[nodiscard]] const json &example(const std::string &id) const;
	[[nodiscard]] const std::string &article_body(const json &page, const std::string &locale) const;
};

[[nodiscard]] documentation_contract load_contract (
	const fs::path &source, const fs::path &repo, const fs::path &inventory, const fs::path &previous
);
void prepare_references (
	documentation_contract &contract, const fs::path &source, bool published_only
);
[[nodiscard]] std::map<std::string, std::string> extract_snippets(const fs::path &repo);

} // namespace docs


#endif //RIWO_DOC_TOOLS_NATIVE_CONTRACT_H
