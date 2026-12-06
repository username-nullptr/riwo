// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/toolkit/modules.h>
#include <riwo/toolkit/logger.h>
#include <iostream>

RIWO_TOOLKIT_MODULE_INIT("foundation", {.parents = {"logs"}}, []{
	std::cout << "foundation initialized\n";
});

RIWO_TOOLKIT_MODULE_DEINIT("foundation", []{
	std::cout << "foundation stopped\n";
});

RIWO_TOOLKIT_MODULE_DEINIT("logs", []
{
	riwo::toolkit::logger::instance("Riwo.Toolkit").flush();
	std::cout << "logs flushed\n";
});
