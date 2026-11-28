// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_DETAIL_PUBLISHER_H
#define RIWO_BUS_DETAIL_PUBLISHER_H

#include <riwo/bus/detail/completion.h>
#include <riwo/core/string_tools.h>

namespace riwo::bus
{

namespace detail
{

class publisher_state;
using publisher_ptr = std::shared_ptr<publisher_state>;

RIWO_BUS_API const strand &get_strand(const publisher_state &) noexcept;
RIWO_BUS_API void start_publish(publisher_state &, message, publish_options, asio::cancellation_slot,
	completion<publish_receipt>);
RIWO_BUS_API void request_close(publisher_state &, completion<>);

} //namespace detail

template<riwo::concepts::exec Exec>
class basic_publisher<Exec>::impl
{
public:
	explicit impl(const executor_t &executor) : exec(executor) {}

	const executor_t exec;
	detail::publisher_ptr state;
};

template<riwo::concepts::exec Exec>
basic_publisher<Exec>::basic_publisher(std::unique_ptr<impl> implementation) noexcept :
	m_impl(std::move(implementation))
{
}

template<riwo::concepts::exec Exec>
basic_publisher<Exec>::basic_publisher(basic_publisher &&) noexcept = default;

template<riwo::concepts::exec Exec>
auto basic_publisher<Exec>::operator=(basic_publisher &&other) noexcept -> basic_publisher &
{
	if( this != &other )
	{
		shutdown();
		m_impl = std::move(other.m_impl);
	}
	return *this;
}

template<riwo::concepts::exec Exec>
basic_publisher<Exec>::~basic_publisher()
{
	shutdown();
}

template<riwo::concepts::exec Exec>
void basic_publisher<Exec>::shutdown()
{
	if( m_impl )
		detail::request_close(*m_impl->state, {});
}

template<riwo::concepts::exec Exec>
auto basic_publisher<Exec>::get_executor() const noexcept -> executor_t
{
	return detail::handle_executor<executor_t>(m_impl.get());
}

namespace detail
{

template<concepts::publish_payload Payload>
message make_publish_message(Payload &&value)
{
	using value_type = std::remove_cvref_t<Payload>;
	if constexpr( std::same_as<Payload, std::vector<std::byte>> or std::same_as<Payload, std::string> )
		return {{}, {}, std::forward<Payload>(value)};

	else if constexpr( riwo::concepts::any_string_p<Payload> )
	{
		using char_type = strtls::get_char_t<Payload>;
		const auto text = [&]() -> std::basic_string_view<char_type>
		{
			if constexpr( riwo::is_any_std_string_v<value_type> or riwo::is_any_std_string_view_v<value_type> )
				return {value.data(), value.size()};

			else if constexpr( std::is_bounded_array_v<value_type> )
			{
				constexpr auto size = std::extent_v<value_type>;
				const auto *end = std::char_traits<char_type>::find(value, size, char_type{});
				return {value, end ? static_cast<std::size_t>(end - value) : size};
			}
			else
			{
				if constexpr( std::is_pointer_v<value_type> )
				{
					if( not value )
						return {};
				}
				return strtls::to_view(value);
			}
		}();
		return {{}, {}, std::as_bytes(std::span(text))};
	}
	else
		return {{}, {}, std::span<const std::byte>(std::forward<Payload>(value))};
}

} //namespace detail

template<riwo::concepts::exec Exec>
template<concepts::publish_payload Payload, riwo::concepts::tf_opt_token<error_code, publish_receipt> Token>
auto basic_publisher<Exec>::publish(Payload &&payload, Token &&token)
{
	return publish(std::forward<Payload>(payload), publish_options{}, std::forward<Token>(token));
}

template<riwo::concepts::exec Exec>
template<concepts::publish_payload Payload, riwo::concepts::tf_opt_token<error_code, publish_receipt> Token>
auto basic_publisher<Exec>::publish(Payload &&payload, publish_options options, Token &&token)
{
	auto state = m_impl ? m_impl->state : nullptr;
	return detail::perform<publish_receipt>(detail::serial_executor(state), std::forward<Token>(token),
		[state, value = detail::make_publish_message(std::forward<Payload>(payload)), options]
		(auto done, auto slot) mutable {
			if( state )
				detail::start_publish(*state, std::move(value), options, slot, std::move(done));
			else
				std::move(done)(asio::error::operation_aborted, publish_receipt{});
		});
}

template<riwo::concepts::exec Exec>
template<riwo::concepts::opt_token<error_code> Token>
auto basic_publisher<Exec>::close(Token &&token)
{
	return detail::close_handle(m_impl ? m_impl->state : nullptr, std::forward<Token>(token));
}

} //namespace riwo::bus

#endif //RIWO_BUS_DETAIL_PUBLISHER_H
