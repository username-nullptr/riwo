// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/toolkit/modules.h>
#include <iostream>

RIWO_TOOLKIT_MODULE_INIT (
	"cache",
	{.parents = {"foundation"}}, []{
		std::cout << "cache initialized after foundation\n";
	}
);

RIWO_TOOLKIT_MODULE_DEINIT("cache", []{
	std::cout << "cache stopped\n";
});
