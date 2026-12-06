// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/toolkit/modules.h>
#include <algorithm>
#include <iostream>

RIWO_TOOLKIT_MODULE_INIT (
	"api",
	{.parents = {"cache"}}, [](const riwo::string_vector &args)
	{
		if( std::ranges::find(args, "--fail-api") != args.end() )
			return false;

		std::cout << "api initialized after cache\n";
		return true;
	}
);

RIWO_TOOLKIT_MODULE_DEINIT("api", []{
	std::cout << "api stopped\n";
});
