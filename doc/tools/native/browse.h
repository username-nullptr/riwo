// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_DOC_TOOLS_NATIVE_BROWSE_H
#define RIWO_DOC_TOOLS_NATIVE_BROWSE_H

#include "contract.h"

namespace docs {

[[nodiscard]] std::string render_browse_markdown (
	const std::string &body, const documentation_contract &contract, const std::string &locale,
	const json &page, const json &labels, const fs::path &output
);

} // namespace docs


#endif //RIWO_DOC_TOOLS_NATIVE_BROWSE_H
