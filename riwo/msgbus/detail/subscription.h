// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_DETAIL_SUBSCRIPTION_H
#define RIWO_MSGBUS_DETAIL_SUBSCRIPTION_H

#include <riwo/msgbus/detail/completion.h>
#include <riwo/core/string_tools.h>

namespace riwo::msgbus { namespace detail
{

[[nodiscard]] RIWO_MSGBUS_API const strand_t &get_strand(const subscription_state &state) noexcept;
[[nodiscard]] RIWO_MSGBUS_API bool is_closed(const subscription_state &state) noexcept;

[[nodiscard]] RIWO_MSGBUS_API
size_t dropped_messages(const subscription_state &state) noexcept;

RIWO_MSGBUS_API void wait_subscription_registration (
	subscription_state &state, asio::cancellation_slot slot, completion_t<> done
);
RIWO_MSGBUS_API void request_close (
	const std::weak_ptr<domain_state> &owner,
	const subscription_state_ptr &subscriber, completion_t<> done
);

struct subscription_access
{
	template <typename Subscription, typename Token>
	[[nodiscard]] static auto subscribe(auto binding, std::string topic,
		subscribe_options options, message_handler handler, Token &&token)
	{
		if constexpr( is_detached_v<token_unbound_t<Token>> )
		{
			Subscription handle;
			handle.open_bound(std::move(binding), std::move(topic), std::move(options),
				std::move(handler), std::forward<Token>(token));
			return handle;
		}
		else
		{
			auto executor = binding.serial_executor();
			auto handle = std::make_unique<Subscription>();
			auto opening = handle->open_bound(std::move(binding), std::move(topic),
				std::move(options), std::move(handler), deferred);
			return perform<Subscription>(executor, std::forward<Token>(token),
				[handle = std::move(handle), opening = std::move(opening)](auto done, auto slot) mutable
				{
					std::move(opening)(asio::bind_cancellation_slot(slot,
					[handle = std::move(handle), done = std::move(done)](error_code error) mutable {
						std::move(done)(error, error ? Subscription{} : std::move(*handle));
					}));
				});
		}
	}
};

} //namespace detail

template <core_concepts::exec Exec>
class RIWO_MSGBUS_TAPI basic_subscription<Exec>::impl
{
	RIWO_DISABLE_COPY(impl)

public:
	impl() = default;
	impl(impl &&other) noexcept :
		m_owner(std::move(other.m_owner)), m_exec(other.m_exec),
		m_state(std::move(other.m_state)),
		m_detached(std::exchange(other.m_detached, false)) {}

	impl &operator=(impl &&other) noexcept
	{
		m_exec = other.m_exec;
		m_owner = std::move(other.m_owner);
		m_state = std::move(other.m_state);
		m_detached = std::exchange(other.m_detached, false);
		return *this;
	}

public:
	std::weak_ptr<detail::domain_state> m_owner {};
	std::shared_ptr<const executor_t> m_exec {};

	detail::subscription_state_ptr m_state {};
	bool m_detached = false;
};

template <core_concepts::exec Exec>
basic_subscription<Exec>::basic_subscription() :
	m_impl(std::make_unique<impl>())
{

}

template <core_concepts::exec Exec>
basic_subscription<Exec>::~basic_subscription()
{
	if( not m_impl->m_detached )
		cancel();
}

template <core_concepts::exec Exec>
basic_subscription<Exec>::basic_subscription(basic_subscription &&other) noexcept :
	m_impl(std::make_unique<impl>(std::move(*other.m_impl)))
{

}

template <core_concepts::exec Exec>
basic_subscription<Exec> &basic_subscription<Exec>::operator=(basic_subscription &&other) noexcept
{
	if( this != &other )
	{
		if( not m_impl->m_detached )
			cancel();
		*m_impl = std::move(*other.m_impl);
	}
	return *this;
}

template <core_concepts::exec Exec>
template <core_concepts::tf_opt_token<error_code> Token>
auto basic_subscription<Exec>::open
(const domain_t &dom, core_concepts::text_p<char> auto &&topic, message_handler handler, Token &&token)
{
	return open(dom, std::forward<decltype(topic)>(topic), subscribe_options{},
		std::move(handler), std::forward<Token>(token));
}

template <core_concepts::exec Exec>
template <core_concepts::tf_opt_token<error_code> Token>
auto basic_subscription<Exec>::open(const domain_t &dom, core_concepts::text_p<char> auto &&topic,
	subscribe_options options, message_handler handler, Token &&token)
{
	return open_bound(dom.endpoint_binding(), strtls::as_string(std::forward<decltype(topic)>(topic)),
		std::move(options), std::move(handler), std::forward<Token>(token));
}

template <core_concepts::exec Exec>
template <core_concepts::tf_opt_token<error_code> Token>
auto basic_subscription<Exec>::open_bound(auto binding, std::string topic,
	subscribe_options options, message_handler handler, Token &&token)
{
	auto executor = binding.serial_executor();

	return detail::perform<>(executor, std::forward<Token>(token), [
		this, binding = std::move(binding), topic = std::move(topic),
		options = std::move(options), handler = std::move(handler)
	](auto done, auto slot) mutable
	{
		if( m_impl->m_state and not detail::is_closed(*m_impl->m_state) )
			return std::move(done)(asio::error::already_open);

		auto state = binding.subscribe(std::move(topic), std::move(options), std::move(handler));
		if( not state )
			return std::move(done)(asio::error::operation_aborted);

		m_impl->m_exec = binding.executor();
		m_impl->m_owner = binding.owner();
		m_impl->m_state = state;
		m_impl->m_detached = false;
		detail::wait_subscription_registration(*state, slot, std::move(done));
	});
}

template <core_concepts::exec Exec>
template <core_concepts::opt_token<error_code> Token>
auto basic_subscription<Exec>::close(Token &&token)
{
	return detail::close_handle(m_impl->m_state, m_impl->m_owner, std::forward<Token>(token));
}

template <core_concepts::exec Exec>
void basic_subscription<Exec>::cancel() noexcept
{
	if( m_impl->m_state )
		detail::request_close(m_impl->m_owner, m_impl->m_state, {});
}

template <core_concepts::exec Exec>
void basic_subscription<Exec>::detach() noexcept
{
	if( m_impl->m_state )
		m_impl->m_detached = true;
}

template <core_concepts::exec Exec>
template <core_concepts::dis_detached_tf_opt_token<error_code> Token>
auto basic_subscription<Exec>::wait_registered(Token &&token)
{
	auto state = m_impl->m_state;
	auto executor = detail::serial_executor(state);

	return detail::perform<>(executor, std::forward<Token>(token),
		[state = std::move(state)](auto done, auto slot)
		{
			if( state )
				detail::wait_subscription_registration(*state, slot, std::move(done));
			else
				std::move(done)(asio::error::operation_aborted);
		});
}

template <core_concepts::exec Exec>
size_t basic_subscription<Exec>::dropped_messages() const noexcept
{
	return m_impl->m_state ? detail::dropped_messages(*m_impl->m_state) : 0;
}

template <core_concepts::exec Exec>
auto basic_subscription<Exec>::get_executor() const noexcept -> executor_t
{
	return detail::handle_executor(m_impl->m_exec);
}

} //namespace riwo::msgbus


#endif //RIWO_MSGBUS_DETAIL_SUBSCRIPTION_H
