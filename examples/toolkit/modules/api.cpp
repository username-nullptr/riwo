// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/toolkit/modules.h>
#include <iostream>

RIWO_TOOLKIT_MODULE_INIT(
	"api",
	{.parents = {"cache"}}, []{
		std::cout << "api initialized after cache\n";
	}
);
