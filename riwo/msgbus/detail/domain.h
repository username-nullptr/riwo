// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_DETAIL_DOMAIN_H
#define RIWO_MSGBUS_DETAIL_DOMAIN_H

#include <riwo/msgbus/detail/completion.h>
#include <riwo/msgbus/error.h>

namespace riwo::msgbus { namespace detail
{

class domain_state;
struct publisher_state;
struct subscription_state;

using domain_state_ptr = std::shared_ptr<domain_state>;
using publisher_state_ptr = std::shared_ptr<publisher_state>;
using subscription_state_ptr = std::shared_ptr<subscription_state>;

struct domain_reference
{
	std::mutex mutex;
	const domain *owner = nullptr;
};

[[nodiscard]] RIWO_MSGBUS_API domain_reference &get_domain_reference(domain_state &state) noexcept;

// Keep the registered handle stable while a simple operation calls its endpoint API.
class locked_domain
{
public:
	explicit locked_domain(domain_state_ptr state) :
		m_state(std::move(state)),
		m_reference(m_state ? &get_domain_reference(*m_state) : nullptr),
		m_lock(m_reference ? std::unique_lock(m_reference->mutex) : std::unique_lock<std::mutex>{}) {}

	[[nodiscard]] const domain *get() const noexcept {
		return m_reference ? m_reference->owner : nullptr;
	}

	void set(const domain *owner) noexcept
	{
		if( m_reference )
			m_reference->owner = owner;
	}

private:
	domain_state_ptr m_state;
	domain_reference *m_reference;
	std::unique_lock<std::mutex> m_lock;
};

template <typename Domain, typename Rebind>
void rebind_simple_domain(const domain_state_ptr &state, const Domain *owner, Rebind rebind)
{
	if constexpr( std::same_as<Domain, domain> )
	{
		locked_domain reference(state);
		rebind();
		reference.set(owner);
	}
	else
		rebind();
}

[[nodiscard]] RIWO_MSGBUS_API sys_expected<domain_state_ptr>
make_domain_state(strand_t exec, std::string_view dom, domain_options options);

[[nodiscard]] RIWO_MSGBUS_API
const strand_t &get_strand(const domain_state &state) noexcept;

[[nodiscard]] RIWO_MSGBUS_API sys_expected<void>
set_domain_backend(domain_state &state, std::unique_ptr<backend> value);

RIWO_MSGBUS_API void open_domain(domain_state &state, asio::cancellation_slot slot, completion_t<> done);
RIWO_MSGBUS_API void request_close(domain_state &state, completion_t<> done);

[[nodiscard]] RIWO_MSGBUS_API sys_expected<publisher_state_ptr>
make_domain_publisher(domain_state &state, std::string topic, publisher_options options);

[[nodiscard]] RIWO_MSGBUS_API subscription_state_ptr subscribe_domain
(domain_state &state, std::string topic, subscribe_options options, message_handler_t handler);

template <typename State, typename Token>
[[nodiscard]] RIWO_MSGBUS_TAPI auto close_handle
(const std::shared_ptr<State> &state, const std::weak_ptr<domain_state> &owner, Token &&token)
{
	return perform<>(serial_executor(state), std::forward<Token>(token),
		[state, owner](auto done, [[maybe_unused]] auto slot)
		{
			if( state )
				request_close(owner, state, std::move(done));
			else
				std::move(done)(error_code{});
		});
}

template <typename Exec>
[[nodiscard]] RIWO_MSGBUS_TAPI strand_t make_domain_strand(const Exec &executor) {
	return asio::make_strand(asio::any_io_executor(executor));
}

template <typename Exec>
[[nodiscard]] RIWO_MSGBUS_TAPI strand_t make_domain_strand(const asio::strand<Exec> &executor) {
	return executor;
}

} //namespace detail

template <core_concepts::exec Exec>
class RIWO_MSGBUS_TAPI basic_domain<Exec>::impl
{
	RIWO_DISABLE_COPY(impl)

public:
	impl(executor_t exec, detail::domain_state_ptr state) :
		m_exec(std::make_shared<const executor_t>(std::move(exec))),
		m_state(std::move(state)) {}

	impl(impl &&other) noexcept :
		m_exec(other.m_exec), m_state(std::move(other.m_state)) {}

	impl &operator=(impl &&other) noexcept
	{
		m_exec = other.m_exec;
		m_state = std::move(other.m_state);
		return *this;
	}

public:
	std::shared_ptr<const executor_t> m_exec {};
	detail::domain_state_ptr m_state {};
};

template <core_concepts::exec Exec>
class RIWO_MSGBUS_TAPI basic_domain<Exec>::endpoint_binding_t
{
public:
	endpoint_binding_t
	(std::shared_ptr<const executor_t> exec, detail::domain_state_ptr state) noexcept :
		m_exec(std::move(exec)), m_state(std::move(state)) {}

public:
	[[nodiscard]] sys_expected<detail::publisher_state_ptr>
	make_publisher(std::string topic, publisher_options options) const
	{
		if( not m_state )
			return sys_unexpected(error_code(asio::error::operation_aborted));
		return detail::make_domain_publisher(*m_state, std::move(topic), options);
	}

	[[nodiscard]] detail::subscription_state_ptr
	subscribe(std::string topic, subscribe_options options, message_handler_t handler) const
	{
		if( not m_state )
			return {};

		return detail::subscribe_domain(*m_state,
			std::move(topic), std::move(options), std::move(handler)
		);
	}

public:
	[[nodiscard]] std::weak_ptr<detail::domain_state> owner() const noexcept {
		return m_state;
	}
	[[nodiscard]] std::shared_ptr<const executor_t> executor() const noexcept {
		return m_exec;
	}
	[[nodiscard]] detail::strand_t serial_executor() const {
		return detail::serial_executor(m_state);
	}

private:
	std::shared_ptr<const executor_t> m_exec {};
	detail::domain_state_ptr m_state {};
};

template <core_concepts::exec Exec>
template <core_concepts::sched Exec0>
basic_domain<Exec>::basic_domain
(Exec0 &&exec, const core_concepts::text_p<char> auto &dom, domain_options options)
	requires core_concepts::match_sched<Exec0, executor_t>
{
	executor_t executor(get_executor_helper(std::forward<Exec0>(exec)));
	if constexpr( requires { static_cast<bool>(executor); } )
	{
		if( not static_cast<bool>(executor) )
			system_error::loc_throw(make_error_code(errc::invalid_configuration));
	}
	auto state = detail::make_domain_state (
		detail::make_domain_strand(executor), strtls::as_view(dom), std::move(options)
	);
	if( not state )
		system_error::loc_throw(state.error());

	if constexpr( std::same_as<executor_t, asio::any_io_executor> )
		executor = detail::get_strand(**state);

	m_impl = std::make_unique<impl>(std::move(executor), std::move(*state));
	detail::rebind_simple_domain(m_impl->m_state, this, [] {});
}

template <core_concepts::exec Exec>
basic_domain<Exec>::basic_domain(const core_concepts::text_p<char> auto &dom, domain_options options)
	requires core_concepts::match_sched<io_executor_t, executor_t> :
	basic_domain(riwo::get_executor(), dom, std::move(options))
{

}

template <core_concepts::exec Exec>
template <typename Exec0>
basic_domain<Exec>::basic_domain(Exec0 &&exec, domain_options options) requires
	(not std::same_as<std::remove_cvref_t<Exec0>, basic_domain>) and
	core_concepts::sched<Exec0> and core_concepts::match_sched<Exec0, executor_t> :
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
basic_domain<Exec>::~basic_domain()
{
	detail::rebind_simple_domain(m_impl->m_state, static_cast<const basic_domain *>(nullptr), [] {});
	shutdown();
}

template <core_concepts::exec Exec>
basic_domain<Exec>::basic_domain(basic_domain &&other) noexcept
{
	detail::rebind_simple_domain(other.m_impl->m_state, this, [&] {
		m_impl = std::make_unique<impl>(std::move(*other.m_impl));
	});
}

template <core_concepts::exec Exec>
basic_domain<Exec> &basic_domain<Exec>::operator=(basic_domain &&other) noexcept
{
	if( this != &other )
	{
		detail::rebind_simple_domain(m_impl->m_state, static_cast<const basic_domain *>(nullptr), [] {});
		shutdown();
		detail::rebind_simple_domain(other.m_impl->m_state, this, [&] {
			*m_impl = std::move(*other.m_impl);
		});
	}
	return *this;
}

template <core_concepts::exec Exec>
template <core_concepts::tf_opt_token<error_code> Token>
auto basic_domain<Exec>::open(Token &&token)
{
	return detail::perform<>(detail::serial_executor(m_impl->m_state), std::forward<Token>(token),
		[state = m_impl->m_state](auto done, auto slot)
		{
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
	return detail::close_handle(m_impl->m_state, std::forward<Token>(token));
}

template <core_concepts::exec Exec>
void basic_domain<Exec>::shutdown()
{
	if( m_impl->m_state )
		detail::request_close(*m_impl->m_state, {});
}

template <core_concepts::exec Exec>
sys_expected<void> basic_domain<Exec>::set_backend(std::unique_ptr<backend> value)
{
	if( not m_impl->m_state )
		return sys_unexpected(error_code(asio::error::operation_aborted));
	return detail::set_domain_backend(*m_impl->m_state, std::move(value));
}

template <core_concepts::exec Exec>
auto basic_domain<Exec>::endpoint_binding() const noexcept
{
	return endpoint_binding_t(m_impl->m_exec, m_impl->m_state);
}

template <core_concepts::exec Exec>
auto basic_domain<Exec>::get_executor() const noexcept -> executor_t
{
	return *m_impl->m_exec;
}

} //namespace riwo::msgbus


#endif //RIWO_MSGBUS_DETAIL_DOMAIN_H
