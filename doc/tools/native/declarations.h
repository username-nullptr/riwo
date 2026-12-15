// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_DOC_TOOLS_NATIVE_DECLARATIONS_H
#define RIWO_DOC_TOOLS_NATIVE_DECLARATIONS_H

#include "json.h"

namespace docs::declarations
{

using tokens_t = std::vector<std::string>;

// Compare display spellings without formatting, export macros or standard
// attributes. Preserve identifiers, literals, qualifiers and default values.
[[nodiscard]] tokens_t tokens(std::string_view text);

[[nodiscard]] bool same_kind(const std::string &manifest, const std::string &candidate);

[[nodiscard]] std::string canonical_name(std::string name);

// Return the scanner row identifying the matched overload, or std::string::npos.
[[nodiscard]] std::size_t find (
	const json::array_t &rows, const std::string &name,
	const std::string &kind, const std::string &signature
);

} // namespace docs::declarations


#endif //RIWO_DOC_TOOLS_NATIVE_DECLARATIONS_H
