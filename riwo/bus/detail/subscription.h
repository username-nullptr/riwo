// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_DETAIL_SUBSCRIPTION_H
#define RIWO_BUS_DETAIL_SUBSCRIPTION_H

#include <riwo/bus/detail/completion.h>

namespace riwo::bus::detail
{

RIWO_BUS_API const strand &get_strand(const subscription_state &) noexcept;
RIWO_BUS_API bool is_closed(const subscription_state &) noexcept;
RIWO_BUS_API std::size_t dropped_messages(const subscription_state &) noexcept;
RIWO_BUS_API void wait_subscription_registration(subscription_state &, asio::cancellation_slot, completion<>);
RIWO_BUS_API void request_close(const std::weak_ptr<domain_state> &, const subscription_ptr &, completion<>);

} //namespace riwo::bus::detail

namespace riwo::bus
{

template <core_concepts::exec Exec>
class basic_subscription<Exec>::impl
{
public:
	impl() = default;
	impl(impl &&other) noexcept :
		exec(other.exec), owner(std::move(other.owner)), state(std::move(other.state)),
		detached(std::exchange(other.detached, false)) {}

	impl &operator=(impl &&other) noexcept
	{
		exec = other.exec;
		owner = std::move(other.owner);
		state = std::move(other.state);
		detached = std::exchange(other.detached, false);
		return *this;
	}

	std::shared_ptr<const executor_t> exec;
	std::weak_ptr<detail::domain_state> owner;
	detail::subscription_ptr state;
	bool detached = false;
};

template <core_concepts::exec Exec>
basic_subscription<Exec>::basic_subscription() :
	m_impl(std::make_unique<impl>())
{

}

template <core_concepts::exec Exec>
basic_subscription<Exec>::~basic_subscription()
{
	if( not m_impl->detached )
		cancel();
}

template <core_concepts::exec Exec>
basic_subscription<Exec>::basic_subscription(basic_subscription &&other) noexcept :
	m_impl(std::make_unique<impl>(std::move(*other.m_impl)))
{
}

template <core_concepts::exec Exec>
auto basic_subscription<Exec>::operator=(basic_subscription &&other) noexcept -> basic_subscription &
{
	if( this != &other )
	{
		if( not m_impl->detached )
			cancel();
		*m_impl = std::move(*other.m_impl);
	}
	return *this;
}

template <core_concepts::exec Exec>
template <core_concepts::tf_opt_token<error_code> Token>
auto basic_subscription<Exec>::open(const domain_t &domain, core_concepts::text_p<char> auto &&topic,
	message_handler handler, Token &&token)
{
	return open(domain, std::forward<decltype(topic)>(topic), subscribe_options{},
		std::move(handler), std::forward<Token>(token));
}

template <core_concepts::exec Exec>
template <core_concepts::tf_opt_token<error_code> Token>
auto basic_subscription<Exec>::open(const domain_t &domain, core_concepts::text_p<char> auto &&topic,
	subscribe_options options, message_handler handler, Token &&token)
{
	auto binding = domain.get_endpoint_binding();
	auto executor = binding.serial_executor();

	return detail::perform<>(executor, std::forward<Token>(token),
		[this, binding = std::move(binding),
			topic = detail::make_topic_string(std::forward<decltype(topic)>(topic)),
			options = std::move(options), handler = std::move(handler)](auto done, auto slot) mutable
		{
			if( m_impl->state and not detail::is_closed(*m_impl->state) )
				return std::move(done)(asio::error::already_open);
			auto state = binding.subscribe(std::move(topic), std::move(options), std::move(handler));
			if( not state )
				return std::move(done)(asio::error::operation_aborted);

			m_impl->exec = binding.executor();
			m_impl->owner = binding.owner();
			m_impl->state = state;
			m_impl->detached = false;
			detail::wait_subscription_registration(*state, slot, std::move(done));
		});
}

template <core_concepts::exec Exec>
template <core_concepts::opt_token<error_code> Token>
auto basic_subscription<Exec>::close(Token &&token)
{
	return detail::close_handle(m_impl->state, m_impl->owner, std::forward<Token>(token));
}

template <core_concepts::exec Exec>
void basic_subscription<Exec>::cancel() noexcept
{
	if( m_impl->state )
		detail::request_close(m_impl->owner, m_impl->state, {});
}

template <core_concepts::exec Exec>
void basic_subscription<Exec>::detach() noexcept
{
	if( m_impl->state )
		m_impl->detached = true;
}

template <core_concepts::exec Exec>
template <core_concepts::dis_detached_tf_opt_token<error_code> Token>
auto basic_subscription<Exec>::wait_registered(Token &&token)
{
	auto state = m_impl->state;
	auto executor = detail::serial_executor(state);
	return detail::perform<>(executor, std::forward<Token>(token),
		[state = std::move(state)](auto done, auto slot) {
			if( state )
				detail::wait_subscription_registration(*state, slot, std::move(done));
			else
				std::move(done)(asio::error::operation_aborted);
		});
}

template <core_concepts::exec Exec>
std::size_t basic_subscription<Exec>::dropped_messages() const noexcept
{
	return m_impl->state ? detail::dropped_messages(*m_impl->state) : 0;
}

template <core_concepts::exec Exec>
auto basic_subscription<Exec>::get_executor() const noexcept -> executor_t
{
	return detail::handle_executor(m_impl->exec);
}

} //namespace riwo::bus


#endif //RIWO_BUS_DETAIL_SUBSCRIPTION_H
