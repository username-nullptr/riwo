// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_DETAIL_SUBSCRIPTION_H
#define RIWO_BUS_DETAIL_SUBSCRIPTION_H

#include <riwo/bus/detail/completion.h>

namespace riwo::bus::detail
{

class subscription_state;
using subscription_ptr = std::shared_ptr<subscription_state>;

RIWO_BUS_API const strand &get_strand(const subscription_state &) noexcept;
RIWO_BUS_API std::size_t dropped_messages(const subscription_state &) noexcept;
RIWO_BUS_API void wait_subscription_reply(subscription_state &, asio::cancellation_slot, completion<>);
RIWO_BUS_API void request_close(subscription_state &, completion<>);

} //namespace riwo::bus::detail

namespace riwo::bus
{

template<riwo::concepts::exec Exec>
class basic_subscription<Exec>::impl
{
public:
	explicit impl(const executor_t &executor) : exec(executor) {}

	const executor_t exec;
	detail::subscription_ptr state;
	bool detached = false;
};

template<riwo::concepts::exec Exec>
basic_subscription<Exec>::basic_subscription(std::unique_ptr<impl> implementation) noexcept :
	m_impl(std::move(implementation))
{
}

template<riwo::concepts::exec Exec>
basic_subscription<Exec>::basic_subscription(basic_subscription &&) noexcept = default;

template<riwo::concepts::exec Exec>
auto basic_subscription<Exec>::operator=(basic_subscription &&other) noexcept -> basic_subscription &
{
	if( this != &other )
	{
		if( m_impl and not m_impl->detached )
			cancel();
		m_impl = std::move(other.m_impl);
	}
	return *this;
}

template<riwo::concepts::exec Exec>
basic_subscription<Exec>::~basic_subscription()
{
	if( m_impl and not m_impl->detached )
		cancel();
}

template<riwo::concepts::exec Exec>
void basic_subscription<Exec>::cancel() noexcept
{
	if( m_impl )
		detail::request_close(*m_impl->state, {});
}

template<riwo::concepts::exec Exec>
void basic_subscription<Exec>::detach() noexcept
{
	if( m_impl )
		m_impl->detached = true;
}

template<riwo::concepts::exec Exec>
std::size_t basic_subscription<Exec>::dropped_messages() const noexcept
{
	return m_impl ? detail::dropped_messages(*m_impl->state) : 0;
}

template<riwo::concepts::exec Exec>
auto basic_subscription<Exec>::get_executor() const noexcept -> executor_t
{
	return detail::handle_executor<executor_t>(m_impl.get());
}

template<riwo::concepts::exec Exec>
template<riwo::concepts::dis_detached_tf_opt_token<error_code> Token>
auto basic_subscription<Exec>::reply(Token &&token)
{
	auto state = m_impl ? m_impl->state : nullptr;
	auto executor = detail::serial_executor(state);
	return detail::perform<>(executor, std::forward<Token>(token),
		[state = std::move(state)](auto done, auto slot) {
			if( state )
				detail::wait_subscription_reply(*state, slot, std::move(done));
			else
				std::move(done)(asio::error::operation_aborted);
		});
}

template<riwo::concepts::exec Exec>
template<riwo::concepts::opt_token<error_code> Token>
auto basic_subscription<Exec>::close(Token &&token)
{
	return detail::close_handle(m_impl ? m_impl->state : nullptr, std::forward<Token>(token));
}

} //namespace riwo::bus

#endif //RIWO_BUS_DETAIL_SUBSCRIPTION_H
