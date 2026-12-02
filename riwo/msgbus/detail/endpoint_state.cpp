// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "endpoint_state.h"

namespace riwo::msgbus::detail
{

endpoint_state::endpoint_state(strand_t exec, std::string name) :
	serial(std::move(exec)), topic(std::move(name))
{

}

bool endpoint_state::begin_close(completion_t<> done)
{
	if( finished )
	{
		if( done )
			std::move(done)(close_error);
		return false;
	}
	if( done )
		waiters.push_back(std::move(done));

	return not std::exchange(close_started, true);
}

void endpoint_state::finish(error_code error)
{
	close_error = error;
	finished = true;

	for(auto &done : std::exchange(waiters, {}))
		std::move(done)(error);
}

} //namespace riwo::msgbus::detail
