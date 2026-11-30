// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_DETAIL_DOMAIN_H
#define RIWO_BUS_DETAIL_DOMAIN_H

#include <riwo/bus/detail/completion.h>
#include <riwo/bus/message_handler.h>
#include <riwo/core/string_tools.h>
#include <utility>

namespace riwo::bus::detail
{

class domain_state;
struct publisher_state;
struct subscription_state;
using publisher_ptr = std::shared_ptr<publisher_state>;
using subscription_ptr = std::shared_ptr<subscription_state>;

RIWO_BUS_API sys_expected<std::shared_ptr<domain_state>> make_domain_state(strand, std::string_view, domain_options);
RIWO_BUS_API const strand &get_strand(const domain_state &) noexcept;
RIWO_BUS_API sys_expected<void> set_domain_backend(domain_state &, std::unique_ptr<backend>);
RIWO_BUS_API void open_domain(domain_state &, asio::cancellation_slot, completion<>);
RIWO_BUS_API void request_close(domain_state &, completion<>);
RIWO_BUS_API sys_expected<publisher_ptr> make_domain_publisher(domain_state &, std::string, publisher_options);
RIWO_BUS_API subscription_ptr subscribe_domain(domain_state &, std::string, subscribe_options, message_handler);

std::string make_topic_string(core_concepts::text_p<char> auto &&topic)
{
	if constexpr( std::same_as<std::remove_cvref_t<decltype(topic)>, std::string> )
		return std::forward<decltype(topic)>(topic);
	else
		return std::string(strtls::to_view(topic));
}

template <typename State, typename Token>
auto close_handle(const std::shared_ptr<State> &state, const std::weak_ptr<domain_state> &owner, Token &&token)
{
	return perform<>(serial_executor(state), std::forward<Token>(token), [state, owner](auto done, auto) {
		if( state )
			request_close(owner, state, std::move(done));
		else
			std::move(done)(error_code{});
	});
}

template <typename Exec>
strand make_domain_strand(const Exec &executor)
{
	return asio::make_strand(asio::any_io_executor(executor));
}

template <typename Exec>
strand make_domain_strand(const asio::strand<Exec> &executor)
{
	return executor;
}

} //namespace riwo::bus::detail

namespace riwo::bus
{

void set_default_domain(const core_concepts::text_p<char> auto &name)
{
	set_default_domain(std::string_view{strtls::to_view(name)});
}

template <core_concepts::exec Exec>
class basic_domain<Exec>::impl
{
public:
	impl(executor_t executor, std::shared_ptr<detail::domain_state> implementation) :
		exec(std::make_shared<const executor_t>(std::move(executor))), state(std::move(implementation))
	{
	}

	impl(impl &&other) noexcept : exec(other.exec), state(std::move(other.state)) {}

	impl &operator=(impl &&other) noexcept
	{
		exec = other.exec;
		state = std::move(other.state);
		return *this;
	}

	std::shared_ptr<const executor_t> exec;
	std::shared_ptr<detail::domain_state> state;
};

template <core_concepts::exec Exec>
class basic_domain<Exec>::endpoint_binding
{
public:
	endpoint_binding(std::shared_ptr<const executor_t> executor,
		std::shared_ptr<detail::domain_state> state) noexcept :
		m_executor(std::move(executor)), m_state(std::move(state))
	{
	}

	std::shared_ptr<const executor_t> executor() const noexcept { return m_executor; }
	detail::strand serial_executor() const { return detail::serial_executor(m_state); }
	std::weak_ptr<detail::domain_state> owner() const noexcept { return m_state; }

	sys_expected<detail::publisher_ptr> make_publisher(std::string topic, publisher_options options) const
	{
		if( not m_state )
			return sys_unexpected(error_code(asio::error::operation_aborted));
		return detail::make_domain_publisher(*m_state, std::move(topic), options);
	}

	detail::subscription_ptr subscribe(std::string topic, subscribe_options options, message_handler handler) const
	{
		if( not m_state )
			return {};
		return detail::subscribe_domain(*m_state, std::move(topic), std::move(options), std::move(handler));
	}

private:
	std::shared_ptr<const executor_t> m_executor;
	std::shared_ptr<detail::domain_state> m_state;
};

template <core_concepts::exec Exec>
basic_domain<Exec>::basic_domain(basic_domain &&other) noexcept :
	m_impl(std::make_unique<impl>(std::move(*other.m_impl)))
{
}

template <core_concepts::exec Exec>
auto basic_domain<Exec>::operator=(basic_domain &&other) noexcept -> basic_domain &
{
	if( this != &other )
	{
		shutdown();
		*m_impl = std::move(*other.m_impl);
	}
	return *this;
}

template <core_concepts::exec Exec>
basic_domain<Exec>::~basic_domain()
{
	shutdown();
}

template <core_concepts::exec Exec>
template <core_concepts::sched Exec0>
basic_domain<Exec>::basic_domain(Exec0 &&exec, const core_concepts::text_p<char> auto &name, domain_options options)
	requires core_concepts::match_sched<Exec0, executor_t>
{
	executor_t executor(get_executor_helper(std::forward<Exec0>(exec)));
	if constexpr( requires { static_cast<bool>(executor); } )
	{
		if( not static_cast<bool>(executor) )
			system_error::loc_throw(make_error_code(errc::invalid_configuration));
	}
	auto state = detail::make_domain_state(detail::make_domain_strand(executor), strtls::to_view(name), std::move(options));
	if( not state )
		system_error::loc_throw(state.error());
	if constexpr( std::same_as<executor_t, asio::any_io_executor> )
		executor = detail::get_strand(**state);
	m_impl = std::make_unique<impl>(std::move(executor), std::move(*state));
}

template <core_concepts::exec Exec>
basic_domain<Exec>::basic_domain(const core_concepts::text_p<char> auto &name, domain_options options)
	requires core_concepts::match_sched<io_executor_t, executor_t> :
	basic_domain(riwo::get_executor(), name, std::move(options))
{

}

template <core_concepts::exec Exec>
template <core_concepts::sched Exec0>
basic_domain<Exec>::basic_domain(Exec0 &&exec, domain_options options)
	requires core_concepts::match_sched<Exec0, executor_t> :
	basic_domain(std::forward<Exec0>(exec), default_domain(), std::move(options))
{

}

template <core_concepts::exec Exec>
basic_domain<Exec>::basic_domain(domain_options options)
	requires core_concepts::match_sched<io_executor_t, executor_t> :
	basic_domain(riwo::get_executor(), std::move(options))
{

}

template <core_concepts::exec Exec>
sys_expected<void> basic_domain<Exec>::set_backend(std::unique_ptr<backend> value)
{
	if( not m_impl->state )
		return sys_unexpected(error_code(asio::error::operation_aborted));
	return detail::set_domain_backend(*m_impl->state, std::move(value));
}

template <core_concepts::exec Exec>
auto basic_domain<Exec>::get_executor() const noexcept -> executor_t
{
	return *m_impl->exec;
}

template <core_concepts::exec Exec>
auto basic_domain<Exec>::get_endpoint_binding() const noexcept
{
	return endpoint_binding(m_impl->exec, m_impl->state);
}

template <core_concepts::exec Exec>
template <core_concepts::tf_opt_token<error_code> Token>
auto basic_domain<Exec>::open(Token &&token)
{
	return detail::perform<>(detail::serial_executor(m_impl->state), std::forward<Token>(token),
		[state = m_impl->state](auto done, auto slot) {
			if( state )
				detail::open_domain(*state, slot, std::move(done));
			else
				std::move(done)(asio::error::operation_aborted);
		});
}

template <core_concepts::exec Exec>
template <core_concepts::opt_token<error_code> Token>
auto basic_domain<Exec>::close(Token &&token)
{
	return detail::close_handle(m_impl->state, std::forward<Token>(token));
}

template <core_concepts::exec Exec>
void basic_domain<Exec>::shutdown()
{
	if( m_impl->state )
		detail::request_close(*m_impl->state, {});
}

} //namespace riwo::bus

#endif //RIWO_BUS_DETAIL_DOMAIN_H
