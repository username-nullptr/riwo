// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_DETAIL_PUBLISHER_H
#define RIWO_MSGBUS_DETAIL_PUBLISHER_H

#include <riwo/msgbus/detail/completion.h>
#include <riwo/core/string_tools.h>

namespace riwo::msgbus { namespace detail
{

[[nodiscard]] RIWO_MSGBUS_API const strand_t &get_strand(const publisher_state &state) noexcept;
[[nodiscard]] RIWO_MSGBUS_API bool is_closed(const publisher_state &state) noexcept;

RIWO_MSGBUS_API void start_publish(const std::weak_ptr<domain_state> &owner,
	const publisher_state_ptr &publisher, message value, publish_options options,
	asio::cancellation_slot slot, completion_t<publish_receipt> done
);

RIWO_MSGBUS_API void request_close(const std::weak_ptr<domain_state> &owner,
	const publisher_state_ptr &publisher, completion_t<> done
);

template <concepts::publish_payload Payload>
[[nodiscard]] RIWO_MSGBUS_TAPI std::span<const std::byte> publish_bytes(Payload &&value)
{
	using value_t = std::remove_cvref_t<Payload>;
	if constexpr( riwo::concepts::any_string_p<Payload> )
	{
		using char_t = strtls::get_char_t<Payload>;
		const auto text = [&]() -> std::basic_string_view<char_t>
		{
			if constexpr( riwo::is_any_std_string_v<value_t> or riwo::is_any_std_string_view_v<value_t> )
				return {value.data(), value.size()};

			else if constexpr( std::is_bounded_array_v<value_t> )
			{
				constexpr auto size = std::extent_v<value_t>;
				const auto *end = std::char_traits<char_t>::find(value, size, char_t{});
				return {value, end ? static_cast<size_t>(end - value) : size};
			}
			else
			{
				if constexpr( std::is_pointer_v<value_t> )
				{
					if( not value )
						return {};
				}
				return strtls::as_view(value);
			}
		}();
		return std::as_bytes(std::span(text));
	}
	else
		return std::span<const std::byte>(std::forward<Payload>(value));
}

template <concepts::publish_payload Payload>
[[nodiscard]] RIWO_MSGBUS_TAPI message make_publish_message(Payload &&value)
{
	if constexpr( std::same_as<Payload, std::vector<std::byte>> or std::same_as<Payload, std::string> )
		return {{}, {}, std::forward<Payload>(value)};
	else
		return {{}, {}, publish_bytes(std::forward<Payload>(value))};
}

} //namespace detail

template <riwo::concepts::exec Exec>
class RIWO_MSGBUS_TAPI basic_publisher<Exec>::impl
{
	RIWO_DISABLE_COPY(impl)

public:
	impl() = default;
	impl(impl &&other) noexcept :
		m_exec(other.m_exec),
		m_owner(std::move(other.m_owner)),
		m_state(std::move(other.m_state)) {}

	impl &operator=(impl &&other) noexcept
	{
		m_exec = other.m_exec;
		m_owner = std::move(other.m_owner);
		m_state = std::move(other.m_state);
		return *this;
	}

public:
	std::shared_ptr<const executor_t> m_exec {};
	std::weak_ptr<detail::domain_state> m_owner {};
	detail::publisher_state_ptr m_state {};
};

template <riwo::concepts::exec Exec>
basic_publisher<Exec>::basic_publisher() :
	m_impl(std::make_unique<impl>())
{

}

template <riwo::concepts::exec Exec>
basic_publisher<Exec>::~basic_publisher()
{
	shutdown();
}

template <riwo::concepts::exec Exec>
basic_publisher<Exec>::basic_publisher(basic_publisher &&other) noexcept :
	m_impl(std::make_unique<impl>(std::move(*other.m_impl)))
{

}

template <riwo::concepts::exec Exec>
basic_publisher<Exec> &basic_publisher<Exec>::operator=(basic_publisher &&other) noexcept
{
	if( this != &other )
	{
		shutdown();
		*m_impl = std::move(*other.m_impl);
	}
	return *this;
}

template <riwo::concepts::exec Exec>
template <core_concepts::text_p<char> Topic>
sys_expected<void> basic_publisher<Exec>::open
(const domain_t &owner, Topic &&topic, publisher_options options)
{
	if( m_impl->m_state and not detail::is_closed(*m_impl->m_state) )
		return sys_unexpected(error_code(asio::error::already_open));

	const auto binding = owner.endpoint_binding();
	auto state = binding.make_publisher (
		strtls::as_string(std::forward<Topic>(topic)), options
	);
	if( not state )
		return sys_unexpected(state.error());

	m_impl->m_exec = binding.executor();
	m_impl->m_owner = binding.owner();
	m_impl->m_state = std::move(*state);
	return {};
}

template <riwo::concepts::exec Exec>
template <riwo::concepts::opt_token<error_code> Token>
auto basic_publisher<Exec>::close(Token &&token)
{
	return detail::close_handle(m_impl->m_state, m_impl->m_owner, std::forward<Token>(token));
}

template <riwo::concepts::exec Exec>
void basic_publisher<Exec>::shutdown()
{
	if( m_impl->m_state )
		detail::request_close(m_impl->m_owner, m_impl->m_state, {});
}

template <riwo::concepts::exec Exec>
auto basic_publisher<Exec>::get_executor() const noexcept -> executor_t
{
	return detail::handle_executor(m_impl->m_exec);
}

template <riwo::concepts::exec Exec>
template <riwo::concepts::tf_opt_token<error_code, publish_receipt> Token>
auto basic_publisher<Exec>::publish(concepts::publish_payload auto &&payload, Token &&token)
{
	return publish(std::forward<decltype(payload)>(payload), publish_options{}, std::forward<Token>(token));
}

template <riwo::concepts::exec Exec>
template <riwo::concepts::tf_opt_token<error_code, publish_receipt> Token>
auto basic_publisher<Exec>::publish
(concepts::publish_payload auto &&payload, publish_options options, Token &&token)
{
	auto state = m_impl->m_state;
	return detail::perform<publish_receipt>(
		detail::serial_executor(state), std::forward<Token>(token), [
			owner = m_impl->m_owner, state,
			value = detail::make_publish_message(std::forward<decltype(payload)>(payload)), options
		](auto done, auto slot) mutable
		{
			if( state )
				detail::start_publish(owner, state, std::move(value), options, slot, std::move(done));
			else
				std::move(done)(asio::error::operation_aborted, publish_receipt{});
		});
}

} //namespace riwo::msgbus


#endif //RIWO_MSGBUS_DETAIL_PUBLISHER_H
