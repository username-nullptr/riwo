// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_DOC_TOOLS_NATIVE_CHECK_H
#define RIWO_DOC_TOOLS_NATIVE_CHECK_H

#include "contract.h"

namespace docs {

void check_site (
	const documentation_contract &contract, const fs::path &output,
	const std::string &base_url, bool published_only
);
void check_markdown_links (
	const std::map<std::string, std::string> &files,
	const fs::path &repository, const fs::path &output
);

} // namespace docs


#endif //RIWO_DOC_TOOLS_NATIVE_CHECK_H
