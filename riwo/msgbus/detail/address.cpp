// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "address.h"
#include <algorithm>

namespace riwo::msgbus::detail { namespace
{

[[nodiscard]] bool name_char(char ch)
{
	return (ch >= 'a' and ch <= 'z') or (ch >= '0' and ch <= '9') or
		ch == '.' or ch == '_' or ch == '-';
}

} //namespace

bool valid_domain(std::string_view name)
{
	return not name.empty() and name.size() <= 128 and std::ranges::all_of(name, name_char);
}

bool valid_topic(std::string_view name)
{
	if( name.empty() or name.size() > 1024 or name.front() == '/' or name.back() == '/' )
		return false;

	char previous = '/';
	for(char ch : name)
	{
		if( ch == '/' ? previous == '/' : not name_char(ch) and not (ch >= 'A' and ch <= 'Z') )
			return false;
		previous = ch;
	}
	return true;
}

} //namespace riwo::msgbus::detail
