// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_DETAIL_REQUEST_H
#define RIWO_MSGBUS_DETAIL_REQUEST_H

#include <riwo/msgbus/detail/completion.h>

namespace riwo::msgbus::detail
{

struct RIWO_DECL_HIDDEN operation
{
	std::atomic_bool cancelled {false};
	asio::cancellation_signal signal {};
	std::function<void()> cancel_wait {};
	void cancel();
};
using operation_ptr = std::shared_ptr<operation>;

template <typename...Values>
struct RIWO_DECL_HIDDEN request : operation
{
	completion_t<Values...> done {};

	explicit request(completion_t<Values...> handler) :
		done(std::move(handler)) {}

	void finish(error_code error, Values... values)
	{
		cancel_wait = {};
		signal.slot().clear();

		if( done )
			std::exchange(done, {})(error, std::move(values)...);
	}
};

RIWO_DECL_HIDDEN void connect_cancel (
	const operation_ptr &op, const strand_t &serial, asio::cancellation_slot slot
);

template <typename... Values>
[[nodiscard]] RIWO_DECL_HIDDEN auto make_request
(completion_t<Values...> done, const strand_t &serial, asio::cancellation_slot slot)
{
	auto op = std::make_shared<request<Values...>>(std::move(done));
	op->cancel_wait = [weak = std::weak_ptr(op)]
	{
		if( auto waiting = weak.lock() )
			waiting->finish(asio::error::operation_aborted, Values{}...);
	};
	connect_cancel(op, serial, slot);
	return op;
}

} //namespace riwo::msgbus::detail


#endif //RIWO_MSGBUS_DETAIL_REQUEST_H
