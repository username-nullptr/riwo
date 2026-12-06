// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/toolkit/modules.h>
#include <iostream>

int main()
{
	std::cout << "Registered module graph:\n"
		<< riwo::toolkit::modules::sprint() << '\n';

	riwo::toolkit::modules::do_init();

	std::cout << "All modules initialized\n";
	return 0;
}
