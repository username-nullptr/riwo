// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_TOPIC_STATE_DETAIL_AUTHORITY_H
#define RIWO_MSGBUS_TOPIC_STATE_DETAIL_AUTHORITY_H

#include <riwo/msgbus/topic_state/detail/atomic_endpoint.h>
#include <riwo/msgbus/detail/completion.h>

namespace riwo::msgbus::topic_state
{

namespace detail
{

class authority_state;
using authority_state_ptr = std::shared_ptr<authority_state>;

[[nodiscard]] RIWO_MSGBUS_API
const msgbus::detail::strand_t &get_strand(const authority_state &state) noexcept;

[[nodiscard]] RIWO_MSGBUS_API
bool is_closed(const authority_state &state) noexcept;

[[nodiscard]] RIWO_MSGBUS_API authority_state_ptr make_authority_state
(const msgbus::detail::domain_state_ptr &owner, binding binding, authority_options options);

RIWO_MSGBUS_API void open_authority (const authority_state_ptr &state,
	asio::cancellation_slot cancel, msgbus::detail::completion_t<> done
);
RIWO_MSGBUS_API void close_authority
(const authority_state_ptr &state, msgbus::detail::completion_t<> done);

RIWO_MSGBUS_API void report_authority(authority_state_ptr state, version version,
	apply_report result, asio::cancellation_slot cancel, msgbus::detail::completion_t<> done
);
RIWO_MSGBUS_API void execute_authority(authority_state_ptr state, version version,
	std::function<error_code()> command, asio::cancellation_slot cancel, msgbus::detail::completion_t<> done
);

} //namespace detail

template <core_concepts::exec Exec>
class RIWO_MSGBUS_TAPI basic_authority<Exec>::impl
{
	RIWO_DISABLE_COPY_MOVE(impl)

	struct endpoint
	{
		std::shared_ptr<const executor_t> executor;
		detail::authority_state_ptr state;
	};

public:
	impl() = default;
	~impl() {
		detail::close_authority(state(), {});
	}

	[[nodiscard]] detail::authority_state_ptr state() const noexcept
	{
		const auto current = m_endpoint.load();
		return current ? current->state : nullptr;
	}

	[[nodiscard]] executor_t get_executor() const noexcept
	{
		const auto current = m_endpoint.load();
		return msgbus::detail::handle_executor(current ? current->executor : nullptr);
	}

	void open(const msgbus::detail::domain_state_ptr &owner,
		std::shared_ptr<const executor_t> executor, binding binding, authority_options options,
		asio::cancellation_slot cancel, msgbus::detail::completion_t<> done)
	{
		if( not owner )
			return std::move(done)(asio::error::not_connected);

		const auto next = std::make_shared<const endpoint>(std::move(executor),
			detail::make_authority_state(owner, std::move(binding), std::move(options))
		);
		auto previous = m_endpoint.load();
		do {
			if( previous and not detail::is_closed(*previous->state) )
				return std::move(done)(asio::error::already_open);
		}
		while( not m_endpoint.compare_exchange_weak(previous, next) );

		detail::open_authority(next->state, cancel, std::move(done));
	}

private:
	detail::atomic_endpoint<endpoint> m_endpoint {};
};

template <core_concepts::exec Exec>
basic_authority<Exec>::basic_authority() :
	m_impl(std::make_shared<impl>())
{

}

template <core_concepts::exec Exec>
basic_authority<Exec>::~basic_authority() = default;

template <core_concepts::exec Exec>
basic_authority<Exec>::basic_authority(basic_authority &&other) noexcept :
	m_impl(std::exchange(other.m_impl, std::make_shared<impl>()))
{

}

template <core_concepts::exec Exec>
basic_authority<Exec> &basic_authority<Exec>::operator=(basic_authority &&other) noexcept
{
	if( this != &other )
		m_impl = std::exchange(other.m_impl, std::make_shared<impl>());
	return *this;
}

template <core_concepts::exec Exec>
template <typename Token>
auto basic_authority<Exec>::open
(const domain_t &dom, binding binding, authority_options options, Token &&token)
{
	auto bound = dom.endpoint_binding();
	auto serial = bound.serial_executor();

	return msgbus::detail::perform<>(serial, std::forward<Token>(token), [
		weak = std::weak_ptr<impl>(m_impl), bound = std::move(bound),
		binding = std::move(binding), options = std::move(options)
	](auto done, auto cancel) mutable
	{
		if( auto target = weak.lock() )
		{
			target->open(bound.owner().lock(), bound.executor(),
				std::move(binding), std::move(options), cancel, std::move(done)
			);
		}
		else
			std::move(done)(asio::error::operation_aborted);
	});
}

template <core_concepts::exec Exec>
template <typename Token>
auto basic_authority<Exec>::open(const domain_t &dom, binding binding, Token &&token)
{
	return open(dom, binding, {}, token);
}

template <core_concepts::exec Exec>
template <typename Token>
auto basic_authority<Exec>::close(Token &&token)
{
	auto state = m_impl->state();
	auto serial = msgbus::detail::serial_executor(state);

	return msgbus::detail::perform<>(serial, std::forward<Token>(token),
		[state = std::move(state)](auto done, auto) {
			detail::close_authority(state, std::move(done));
		});
}

template <core_concepts::exec Exec>
template <typename Token>
auto basic_authority<Exec>::report(version version, apply_report result, Token &&token)
{
	auto state = m_impl->state();
	auto serial = msgbus::detail::serial_executor(state);

	return msgbus::detail::perform<>(serial, std::forward<Token>(token), [
		state = std::move(state), version, result = std::move(result)
	](auto done, auto cancel) mutable {
		detail::report_authority(state, version, std::move(result), cancel, std::move(done));
	});
}

template <core_concepts::exec Exec>
template <typename Token>
auto basic_authority<Exec>::execute(version version, std::function<error_code()> command, Token &&token)
{
	auto state = m_impl->state();
	auto serial = msgbus::detail::serial_executor(state);

	return msgbus::detail::perform<>(serial, std::forward<Token>(token), [
		state = std::move(state), version, command = std::move(command)
	](auto done, auto cancel) mutable {
		detail::execute_authority(state, version, std::move(command), cancel, std::move(done));
	});
}

template <core_concepts::exec Exec>
auto basic_authority<Exec>::get_executor() const noexcept -> executor_t
{
	return m_impl->get_executor();
}

} //namespace riwo::msgbus::topic_state


#endif //RIWO_MSGBUS_TOPIC_STATE_DETAIL_AUTHORITY_H
