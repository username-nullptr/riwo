// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_DETAIL_REQUEST_H
#define RIWO_BUS_DETAIL_REQUEST_H

#include <riwo/bus/detail/completion.h>
#include <atomic>

namespace riwo::bus::detail
{

struct operation
{
	std::atomic_bool cancelled{false};
	asio::cancellation_signal signal;
	std::function<void()> cancel_wait;

	void cancel()
	{
		cancelled = true;
		if( auto waiting = std::exchange(cancel_wait, {}) )
			waiting();
		else
			signal.emit(asio::cancellation_type::terminal);
	}
};

template <typename... Values>
struct request : operation
{
	explicit request(completion_t<Values...> handler) : done(std::move(handler)) {}

	void finish(error_code error, Values... values)
	{
		cancel_wait = {};
		signal.slot().clear();
		if( done )
			std::exchange(done, {})(error, std::move(values)...);
	}

	completion_t<Values...> done;
};

inline void connect_cancel(const std::shared_ptr<operation> &op, const strand_t &serial, asio::cancellation_slot slot)
{
	if( slot.is_connected() )
		slot.assign([weak = std::weak_ptr(op), serial](asio::cancellation_type type) {
			if( type != asio::cancellation_type::none )
			{
				if( auto current = weak.lock(); current and not current->cancelled.exchange(true) )
					asio::post(serial, [current] { current->cancel(); });
			}
		});
}

template <typename... Values>
auto make_request(completion_t<Values...> done, const strand_t &serial, asio::cancellation_slot slot)
{
	auto op = std::make_shared<request<Values...>>(std::move(done));
	op->cancel_wait = [weak = std::weak_ptr(op)] {
		if( auto waiting = weak.lock() )
			waiting->finish(asio::error::operation_aborted, Values{}...);
	};
	connect_cancel(op, serial, slot);
	return op;
}

} //namespace riwo::bus::detail

#endif //RIWO_BUS_DETAIL_REQUEST_H
