// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_DETAIL_COMPLETION_H
#define RIWO_BUS_DETAIL_COMPLETION_H

#include <riwo/core/async_expected.h>
#include <riwo/core/operation/error_code_adapter.h>
#include <riwo/core/sys_expected.h>
#include <future>

namespace riwo::bus::detail
{

using strand = asio::strand<asio::any_io_executor>;

template <typename... Values>
using completion = asio::any_completion_handler<void(error_code, Values...)>;

template <typename State>
strand serial_executor(const std::shared_ptr<State> &state)
{
	return state ? get_strand(*state) : strand(asio::system_executor{});
}

template <typename Exec>
Exec handle_executor(const std::shared_ptr<const Exec> &executor) noexcept
{
	if( executor )
		return *executor;
	if constexpr( std::same_as<Exec, asio::any_io_executor> )
		return {};
	else
		std::terminate();
}

template <typename... Values, typename Token, typename Start>
auto perform(const strand &executor, Token &&token, Start start)
{
	const auto track_work = []<typename Executor>(const Executor &target) {
		if constexpr( asio::execution::is_executor<Executor>::value )
			return asio::prefer(target, asio::execution::outstanding_work.tracked);
		else
			return asio::make_work_guard(target);
	};
	const asio::any_io_executor io(executor);
	if constexpr( is_sync_opt_token_v<Token> )
	{
		using value_type = std::conditional_t<sizeof...(Values) == 0, void,
			std::tuple_element_t<0, std::tuple<Values..., int>>>;
		using completion_values = std::tuple<error_code, Values...>;
		completion_values values;
		if( executor.running_in_this_thread() )
		{
			std::get<0>(values) = make_system_error_code(std::errc::operation_would_block);
		}
		else
		{
			auto work = track_work(io);
			std::promise<completion_values> pending;
			auto future = pending.get_future();
			start([pending = std::move(pending)](error_code error, Values... result) mutable {
				pending.set_value(completion_values(riwo::detail::canonical_error(error), std::move(result)...));
			}, asio::cancellation_slot{});
			values = future.get();
		}

		const auto error = std::get<0>(values);
		if constexpr( riwo::concepts::as_tuple_p<Token> )
		{
			return values;
		}
		else if constexpr( riwo::concepts::as_expected_p<Token> )
		{
			if( error )
				return sys_expected<value_type>(sys_unexpected(error));
			if constexpr( sizeof...(Values) == 0 )
				return sys_expected<void>{};
			else
				return sys_expected<value_type>(std::get<1>(std::move(values)));
		}
		else
		{
			if constexpr( is_error_code_token_v<Token> )
			{
				auto adapted = adapt_error_code(token);
				adapted.get() = error;
			}
			else if( error )
			{
				system_error::loc_throw(error);
			}
			if constexpr( sizeof...(Values) != 0 )
				return value_type(std::get<1>(std::move(values)));
		}
	}
	else
	{
		auto initiate = [io, track_work, start = std::move(start)](auto handler) mutable {
			auto slot = asio::get_associated_cancellation_slot(handler);
			auto target = asio::get_associated_executor(handler, io);
			auto allocator = asio::get_associated_allocator(handler);
			start(asio::bind_allocator(allocator,
				[handler = std::move(handler), target, allocator, work = track_work(target),
					domain_work = track_work(io)](error_code error, Values... values) mutable {
					asio::post(target, asio::bind_allocator(allocator,
						[handler = std::move(handler), error, ...values = std::move(values)]() mutable {
							std::move(handler)(error, std::move(values)...);
						}));
					(void)work;
					(void)domain_work;
				}), slot);
		};
		if constexpr( sizeof...(Values) == 0 )
			return initiate_io_void(io, std::move(initiate), std::forward<Token>(token));
		else
			return initiate_io<std::tuple_element_t<0, std::tuple<Values...>>>(
				io, std::move(initiate), std::forward<Token>(token));
	}
}

template <typename State, typename Token>
auto close_handle(const std::shared_ptr<State> &state, Token &&token)
{
	return perform<>(serial_executor(state), std::forward<Token>(token), [state](auto done, auto) {
		if( state )
			request_close(*state, std::move(done));
		else
			std::move(done)(error_code{});
	});
}

} //namespace riwo::bus::detail

#endif //RIWO_BUS_DETAIL_COMPLETION_H
