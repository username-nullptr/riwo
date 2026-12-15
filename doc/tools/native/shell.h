// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_DOC_TOOLS_NATIVE_SHELL_H
#define RIWO_DOC_TOOLS_NATIVE_SHELL_H

#include "contract.h"

namespace docs
{

// Keys are repository file names or directory paths ending in '/'. Each directory
// lists the referenced files and registered example sources available beneath it.
using repository_documents_t = std::map<std::string, std::set<std::string>>;

[[nodiscard]] repository_documents_t repository_documents (
	const documentation_contract &contract, bool published_only
);

void build_site(const documentation_contract &contract, const fs::path &source,
	const fs::path &output, const std::string &base_url, bool published_only
);

} // namespace docs


#endif //RIWO_DOC_TOOLS_NATIVE_SHELL_H
