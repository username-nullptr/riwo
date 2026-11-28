// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_DETAIL_DOMAIN_H
#define RIWO_BUS_DETAIL_DOMAIN_H

#include <riwo/bus/detail/completion.h>

namespace riwo::bus::detail
{

class domain_state;

RIWO_BUS_API result<std::shared_ptr<domain_state>> make_domain_state(strand, std::string_view, domain_options);
RIWO_BUS_API const strand &get_strand(const domain_state &) noexcept;
RIWO_BUS_API result<void> set_domain_backend(domain_state &, std::unique_ptr<backend>);
RIWO_BUS_API void open_domain(domain_state &, asio::cancellation_slot, completion<>);
RIWO_BUS_API result<publisher_ptr> make_domain_publisher(domain_state &, std::string, publisher_options);
RIWO_BUS_API subscription_ptr subscribe_domain(domain_state &, std::string, subscribe_options, message_handler);
RIWO_BUS_API void request_close(domain_state &, completion<>);

template<class Exec>
strand make_domain_strand(const Exec &executor)
{
	return asio::make_strand(asio::any_io_executor(executor));
}

template<class Exec>
strand make_domain_strand(const asio::strand<Exec> &executor)
{
	return executor;
}

} //namespace riwo::bus::detail

namespace riwo::bus
{

template<riwo::concepts::exec Exec>
class basic_domain<Exec>::impl
{
public:
	impl(executor_t executor, std::shared_ptr<detail::domain_state> implementation) :
		exec(std::move(executor)), state(std::move(implementation))
	{
	}

	const executor_t exec;
	const std::shared_ptr<detail::domain_state> state;
};

template<riwo::concepts::exec Exec>
basic_domain<Exec>::basic_domain(basic_domain &&) noexcept = default;

template<riwo::concepts::exec Exec>
auto basic_domain<Exec>::operator=(basic_domain &&other) noexcept -> basic_domain &
{
	if( this != &other )
	{
		shutdown();
		m_impl = std::move(other.m_impl);
	}
	return *this;
}

template<riwo::concepts::exec Exec>
basic_domain<Exec>::~basic_domain()
{
	shutdown();
}

template<riwo::concepts::exec Exec>
template<riwo::concepts::sched Scheduler>
basic_domain<Exec>::basic_domain(Scheduler &&exec, std::string_view name, domain_options options)
	requires riwo::concepts::match_sched<Scheduler, executor_t>
{
	executor_t executor(get_executor_helper(std::forward<Scheduler>(exec)));
	if constexpr( requires { static_cast<bool>(executor); } )
	{
		if( not static_cast<bool>(executor) )
			system_error::loc_throw(make_error_code(errc::invalid_configuration));
	}
	auto state = detail::make_domain_state(detail::make_domain_strand(executor), name, std::move(options));
	if( not state )
		system_error::loc_throw(state.error());
	if constexpr( std::same_as<executor_t, asio::any_io_executor> )
		executor = detail::get_strand(**state);
	m_impl = std::make_shared<impl>(std::move(executor), std::move(*state));
}

template<riwo::concepts::exec Exec>
basic_domain<Exec>::basic_domain(std::string_view name, domain_options options)
	requires riwo::concepts::match_sched<io_executor_t, executor_t> :
	basic_domain(riwo::get_executor(), name, std::move(options))
{
}

template<riwo::concepts::exec Exec>
result<void> basic_domain<Exec>::set_backend(std::unique_ptr<backend> value)
{
	if( not m_impl )
		return sys_unexpected(error_code(asio::error::operation_aborted));
	return detail::set_domain_backend(*m_impl->state, std::move(value));
}

template<riwo::concepts::exec Exec>
auto basic_domain<Exec>::get_executor() const noexcept -> executor_t
{
	return detail::handle_executor<executor_t>(m_impl.get());
}

template<riwo::concepts::exec Exec>
template<riwo::concepts::tf_opt_token<error_code> Token>
auto basic_domain<Exec>::open(Token &&token)
{
	return detail::perform<>(detail::serial_executor(m_impl ? m_impl->state : nullptr),
		std::forward<Token>(token),
		[implementation = m_impl](auto done, auto slot) {
			if( implementation )
				detail::open_domain(*implementation->state, slot, std::move(done));
			else
				std::move(done)(asio::error::operation_aborted);
		});
}

template<riwo::concepts::exec Exec>
auto basic_domain<Exec>::publisher(std::string topic, publisher_options options) -> result<publisher_t>
{
	if( not m_impl )
		return sys_unexpected(error_code(asio::error::operation_aborted));
	auto handle = std::make_unique<typename publisher_t::impl>(m_impl->exec);
	auto state = detail::make_domain_publisher(*m_impl->state, std::move(topic), options);
	if( not state )
		return sys_unexpected(state.error());
	handle->state = std::move(*state);
	return publisher_t(std::move(handle));
}

template<riwo::concepts::exec Exec>
auto basic_domain<Exec>::subscribe(std::string topic, message_handler handler) -> subscription_t
{
	return subscribe(std::move(topic), subscribe_options{}, std::move(handler));
}

template<riwo::concepts::exec Exec>
auto basic_domain<Exec>::subscribe(std::string topic, subscribe_options options, message_handler handler)
	-> subscription_t
{
	if( not m_impl )
		return {};
	auto handle = std::make_unique<typename subscription_t::impl>(m_impl->exec);
	handle->state = detail::subscribe_domain(*m_impl->state, std::move(topic), std::move(options), std::move(handler));
	return subscription_t(std::move(handle));
}

template<riwo::concepts::exec Exec>
template<riwo::concepts::opt_token<error_code> Token>
auto basic_domain<Exec>::close(Token &&token)
{
	return detail::close_handle(m_impl ? m_impl->state : nullptr, std::forward<Token>(token));
}

template<riwo::concepts::exec Exec>
void basic_domain<Exec>::shutdown()
{
	if( m_impl )
		detail::request_close(*m_impl->state, {});
}

} //namespace riwo::bus

#endif //RIWO_BUS_DETAIL_DOMAIN_H
