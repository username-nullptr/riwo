// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_TOPIC_STATE_DETAIL_REPLICA_H
#define RIWO_MSGBUS_TOPIC_STATE_DETAIL_REPLICA_H

#include <riwo/msgbus/topic_state/detail/atomic_endpoint.h>
#include <riwo/msgbus/detail/completion.h>

namespace riwo::msgbus::topic_state { namespace detail
{

class replica_state;
using replica_state_ptr = std::shared_ptr<replica_state>;

[[nodiscard]] RIWO_MSGBUS_API
const msgbus::detail::strand_t &get_strand(const replica_state &state) noexcept;

[[nodiscard]] RIWO_MSGBUS_API replica_state_ptr make_replica_state
(const msgbus::detail::domain_state_ptr &owner, binding binding, replica_options options);

RIWO_MSGBUS_API void open_replica(const replica_state_ptr &state,
	asio::cancellation_slot cancel, msgbus::detail::completion_t<> done
);
RIWO_MSGBUS_API void close_replica
(const replica_state_ptr &state, msgbus::detail::completion_t<> done);

[[nodiscard]] RIWO_MSGBUS_API
bool is_closed(const replica_state &state) noexcept;

[[nodiscard]] RIWO_MSGBUS_API sys_expected<void> set_replica
(const replica_state_ptr &state, std::span<const std::byte> value, optional<version> expected = {});

[[nodiscard]] RIWO_MSGBUS_API
view replica_snapshot(const replica_state_ptr &state);

[[nodiscard]] RIWO_MSGBUS_API
sys_expected<void> rollback_replica(const replica_state_ptr &state);

RIWO_MSGBUS_API void bind_replica_changed
(const replica_state_ptr &state, replica::value_handler_t handler);

RIWO_MSGBUS_API void bind_replica_snapshot
(const replica_state_ptr &state, replica::snapshot_handler_t handler);

RIWO_MSGBUS_API void commit_replica(replica_state_ptr state, bool retry,
	asio::cancellation_slot cancel, msgbus::detail::completion_t<commit_result> done
);
RIWO_MSGBUS_API void refresh_replica(replica_state_ptr state,
	asio::cancellation_slot cancel, msgbus::detail::completion_t<view> done
);
RIWO_MSGBUS_API void wait_replica(replica_state_ptr state, optional<version> version,
	asio::cancellation_slot cancel, msgbus::detail::completion_t<view> done
);

} //namespace detail

template <core_concepts::exec Exec>
class RIWO_MSGBUS_TAPI basic_replica<Exec>::impl
{
	RIWO_DISABLE_COPY_MOVE(impl)

	struct endpoint
	{
		std::shared_ptr<const executor_t> executor;
		detail::replica_state_ptr state;
	};

public:
	impl() = default;
	~impl() {
		detail::close_replica(state(), {});
	}

	[[nodiscard]] detail::replica_state_ptr state() const noexcept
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
		std::shared_ptr<const executor_t> executor, binding binding, replica_options options,
		asio::cancellation_slot cancel, msgbus::detail::completion_t<> done)
	{
		if( not owner )
			return std::move(done)(asio::error::not_connected);

		const auto next = std::make_shared<const endpoint>(std::move(executor),
			detail::make_replica_state(owner, std::move(binding), std::move(options))
		);
		auto previous = m_endpoint.load();
		do {
			if( previous and not detail::is_closed(*previous->state) )
				return std::move(done)(asio::error::already_open);
		}
		while( not m_endpoint.compare_exchange_weak(previous, next) );

		detail::open_replica(next->state, cancel, std::move(done));
	}

private:
	detail::atomic_endpoint<endpoint> m_endpoint {};
};

template <core_concepts::exec Exec>
basic_replica<Exec>::basic_replica() :
	m_impl(std::make_shared<impl>())
{

}

template <core_concepts::exec Exec>
basic_replica<Exec>::~basic_replica() = default;

template <core_concepts::exec Exec>
basic_replica<Exec>::basic_replica(basic_replica &&other) noexcept :
	m_impl(std::exchange(other.m_impl, std::make_shared<impl>()))
{

}

template <core_concepts::exec Exec>
basic_replica<Exec> &basic_replica<Exec>::operator=(basic_replica &&other) noexcept
{
	if( this != &other )
		m_impl = std::exchange(other.m_impl, std::make_shared<impl>());
	return *this;
}

template <core_concepts::exec Exec>
template <typename Token>
auto basic_replica<Exec>::open(const domain_t &dom, binding binding, replica_options options, Token &&token)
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
auto basic_replica<Exec>::open
(const domain_t &dom, binding binding, core_concepts::text_p<char> auto &&replica_id, Token &&token)
{
	return open(dom, binding, {
		.replica_id = strtls::as_string (
			std::forward<decltype(replica_id)>(replica_id)
		)
	},
	std::forward<Token>(token));
}

template <core_concepts::exec Exec>
template <typename Token>
auto basic_replica<Exec>::close(Token &&token)
{
	auto state = m_impl->state();
	auto serial = msgbus::detail::serial_executor(state);

	return msgbus::detail::perform<>(serial, std::forward<Token>(token),
		[state = std::move(state)](auto done, auto) {
			detail::close_replica(state, std::move(done));
		});
}

template <core_concepts::exec Exec>
sys_expected<void> basic_replica<Exec>::set(std::span<const std::byte> value)
{
	return detail::set_replica(m_impl->state(), value);
}

template <core_concepts::exec Exec>
optional<value_t> basic_replica<Exec>::get() const
{
	return snapshot().value;
}

template <core_concepts::exec Exec>
view basic_replica<Exec>::snapshot() const
{
	return detail::replica_snapshot(m_impl->state());
}

template <core_concepts::exec Exec>
sys_expected<void> basic_replica<Exec>::rollback()
{
	return detail::rollback_replica(m_impl->state());
}

template <core_concepts::exec Exec>
template <typename Token>
auto basic_replica<Exec>::commit(Token &&token)
{
	auto state = m_impl->state();
	auto serial = msgbus::detail::serial_executor(state);

	return msgbus::detail::perform<commit_result>(serial, std::forward<Token>(token),
		[state = std::move(state)](auto done, auto cancel) {
			detail::commit_replica(state, false, cancel, std::move(done));
		});
}

template <core_concepts::exec Exec>
template <typename Token>
auto basic_replica<Exec>::resolve_commit(Token &&token)
{
	auto state = m_impl->state();
	auto serial = msgbus::detail::serial_executor(state);

	return msgbus::detail::perform<commit_result>(serial, std::forward<Token>(token),
		[state = std::move(state)](auto done, auto cancel) {
			detail::commit_replica(state, true, cancel, std::move(done));
		});
}

template <core_concepts::exec Exec>
template <typename Token>
auto basic_replica<Exec>::refresh(Token &&token)
{
	auto state = m_impl->state();
	auto serial = msgbus::detail::serial_executor(state);

	return msgbus::detail::perform<view>(serial, std::forward<Token>(token),
		[state = std::move(state)](auto done, auto cancel) {
			detail::refresh_replica(state, cancel, std::move(done));
		});
}

template <core_concepts::exec Exec>
sys_expected<void> basic_replica<Exec>::rebase(std::span<const std::byte> value, version expected)
{
	return detail::set_replica(m_impl->state(), value, expected);
}

template <core_concepts::exec Exec>
void basic_replica<Exec>::on_changed(value_handler_t handler)
{
	detail::bind_replica_changed(m_impl->state(), std::move(handler));
}

template <core_concepts::exec Exec>
void basic_replica<Exec>::on_snapshot(snapshot_handler_t handler)
{
	detail::bind_replica_snapshot(m_impl->state(), std::move(handler));
}

template <core_concepts::exec Exec>
template <typename Token>
auto basic_replica<Exec>::wait_applied(version version, Token &&token)
{
	auto state = m_impl->state();
	auto serial = msgbus::detail::serial_executor(state);

	return msgbus::detail::perform<view>(serial, std::forward<Token>(token),
		[state = std::move(state), version](auto done, auto cancel) {
			detail::wait_replica(state, version, cancel, std::move(done));
		});
}

template <core_concepts::exec Exec>
template <typename Token>
auto basic_replica<Exec>::wait_changed(Token &&token)
{
	auto state = m_impl->state();
	auto serial = msgbus::detail::serial_executor(state);

	return msgbus::detail::perform<view>(serial, std::forward<Token>(token),
		[state = std::move(state)](auto done, auto cancel) {
			detail::wait_replica(state, {}, cancel, std::move(done));
		});
}

template <core_concepts::exec Exec>
void basic_replica<Exec>::unbind_changed()
{
	on_changed({});
}

template <core_concepts::exec Exec>
void basic_replica<Exec>::unbind_snapshot()
{
	on_snapshot({});
}

template <core_concepts::exec Exec>
auto basic_replica<Exec>::get_executor() const noexcept -> executor_t
{
	return m_impl->get_executor();
}

} //namespace riwo::msgbus::topic_state


#endif //RIWO_MSGBUS_TOPIC_STATE_DETAIL_REPLICA_H
