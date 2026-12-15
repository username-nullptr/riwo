// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_DOC_TOOLS_NATIVE_INVENTORY_H
#define RIWO_DOC_TOOLS_NATIVE_INVENTORY_H

#include "contract.h"

namespace docs
{

[[nodiscard]] json::array_t scan_header_declarations (
	const std::string &header, const std::string &source, bool include_source = false
);

enum class inventory_mode {
	review, write, check, coverage
};
void api_inventory(const fs::path &repo, const fs::path &source,
	const fs::path &output, inventory_mode mode, bool require_complete
);

} // namespace docs


#endif //RIWO_DOC_TOOLS_NATIVE_INVENTORY_H
