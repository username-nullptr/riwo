// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "library_module.h"

namespace riwo::system
{

library::impl::module::~module()
{
	auto error = close();
	ignore_unused(error);
}

} //namespace riwo::system
