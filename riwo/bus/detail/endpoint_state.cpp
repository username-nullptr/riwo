// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "endpoint_state.h"
#include "domain_state.h"

namespace riwo::bus::detail
{

endpoint_state::endpoint_state(const std::shared_ptr<domain_state> &state, std::string name) :
	owner(state), serial(state->serial), topic(std::move(name))
{
}

void endpoint_state::close(completion<> done)
{
	deactivate();
	if( not closing.exchange(true) or done )
		asio::post(serial, [self = shared_from_this(), state = owner.lock(), done = std::move(done)]() mutable {
			if( self->finished )
			{
				if( done )
					std::move(done)(self->close_error);
				return;
			}
			if( done )
				self->waiters.push_back(std::move(done));
			if( not std::exchange(self->close_started, true) )
				self->close_endpoint(std::move(state));
		});
}

void endpoint_state::finish(const std::shared_ptr<domain_state> &state, error_code error)
{
	close_error = error;
	finished = true;
	for(auto &done : std::exchange(waiters, {}))
		std::move(done)(error);
	if( state )
		state->release_endpoint(shared_from_this(), error);
}

} //namespace riwo::bus::detail
