// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_DETAIL_PARTICIPANT_H
#define RIWO_BUS_DETAIL_PARTICIPANT_H

#include <riwo/bus/detail/address.h>
#include <riwo/bus/detail/completion.h>
#include <utility>

namespace riwo::bus
{

template<riwo::concepts::exec Exec>
class basic_participant<Exec>::impl
{
public:
	template<riwo::concepts::sched Scheduler>
	impl(Scheduler &&exec, std::string_view name, domain_options options) :
		domain(std::forward<Scheduler>(exec), name, std::move(options))
	{
	}

	domain_t domain;
};

template<riwo::concepts::exec Exec>
template<riwo::concepts::sched Scheduler>
basic_participant<Exec>::basic_participant(Scheduler &&exec, std::string_view name, domain_options options)
	requires riwo::concepts::match_sched<Scheduler, executor_t> :
	m_impl(std::make_unique<impl>(std::forward<Scheduler>(exec), name, std::move(options)))
{
}

template<riwo::concepts::exec Exec>
basic_participant<Exec>::basic_participant(std::string_view name, domain_options options)
	requires riwo::concepts::match_sched<io_executor_t, executor_t> :
	basic_participant(riwo::get_executor(), name, std::move(options))
{
}

template<riwo::concepts::exec Exec>
basic_participant<Exec>::basic_participant(basic_participant &&other) noexcept :
	m_impl(std::make_unique<impl>(std::move(*other.m_impl)))
{
}

template<riwo::concepts::exec Exec>
auto basic_participant<Exec>::operator=(basic_participant &&other) noexcept -> basic_participant &
{
	if( this != &other )
		*m_impl = std::move(*other.m_impl);
	return *this;
}

template<riwo::concepts::exec Exec>
basic_participant<Exec>::~basic_participant() = default;

template<riwo::concepts::exec Exec>
result<void> basic_participant<Exec>::set_backend(std::unique_ptr<backend> value)
{
	return m_impl->domain.set_backend(std::move(value));
}

template<riwo::concepts::exec Exec>
auto basic_participant<Exec>::get_executor() const noexcept -> executor_t
{
	return m_impl->domain.get_executor();
}

template<riwo::concepts::exec Exec>
auto basic_participant<Exec>::get_domain() const noexcept -> const domain_t &
{
	return m_impl->domain;
}

template<riwo::concepts::exec Exec>
template<riwo::concepts::tf_opt_token<error_code> Token>
auto basic_participant<Exec>::open(Token &&token)
{
	return m_impl->domain.open(std::forward<Token>(token));
}

template<riwo::concepts::exec Exec>
auto basic_participant<Exec>::publisher(std::string topic, publisher_options options) -> result<publisher_t>
{
	publisher_t handle;
	if( auto opened = handle.open(m_impl->domain, std::move(topic), options); not opened )
		return sys_unexpected(opened.error());
	return handle;
}

template<riwo::concepts::exec Exec>
template<riwo::concepts::tf_opt_token<error_code, basic_subscription<Exec>> Token>
auto basic_participant<Exec>::subscribe(detail::subscription_handler handler, Token &&token)
{
	return subscribe(detail::all_topics_star, std::move(handler), std::forward<Token>(token));
}

template<riwo::concepts::exec Exec>
template<std::same_as<subscribe_options> Options,
	riwo::concepts::tf_opt_token<error_code, basic_subscription<Exec>> Token>
auto basic_participant<Exec>::subscribe(Options options, detail::subscription_handler handler, Token &&token)
{
	return subscribe(detail::all_topics_star, std::move(options), std::move(handler), std::forward<Token>(token));
}

template<riwo::concepts::exec Exec>
template<riwo::concepts::tf_opt_token<error_code, basic_subscription<Exec>> Token>
auto basic_participant<Exec>::subscribe(std::string topic, detail::subscription_handler handler, Token &&token)
{
	return subscribe(std::move(topic), subscribe_options{}, std::move(handler), std::forward<Token>(token));
}

template<riwo::concepts::exec Exec>
template<riwo::concepts::tf_opt_token<error_code, basic_subscription<Exec>> Token>
auto basic_participant<Exec>::subscribe(std::string topic, subscribe_options options,
	detail::subscription_handler handler, Token &&token)
{
	const auto &owner = m_impl->domain;
	if constexpr( is_detached_v<token_unbound_t<Token>> )
	{
		subscription_t handle;
		handle.open(owner, std::move(topic), std::move(options), std::move(handler), std::forward<Token>(token));
		return handle;
	}
	else
	{
		auto executor = owner.get_endpoint_binding().serial_executor();
		auto handle = std::make_unique<subscription_t>();
		auto opening = handle->open(owner, std::move(topic), std::move(options), std::move(handler), riwo::deferred);
		return detail::perform<subscription_t>(executor, std::forward<Token>(token),
			[handle = std::move(handle), opening = std::move(opening)](auto done, auto slot) mutable {
				std::move(opening)(asio::bind_cancellation_slot(slot,
					[handle = std::move(handle), done = std::move(done)](error_code error) mutable {
						std::move(done)(error, error ? subscription_t{} : std::move(*handle));
					}));
			});
	}
}

template<riwo::concepts::exec Exec>
template<riwo::concepts::opt_token<error_code> Token>
auto basic_participant<Exec>::close(Token &&token)
{
	return m_impl->domain.close(std::forward<Token>(token));
}

template<riwo::concepts::exec Exec>
void basic_participant<Exec>::shutdown()
{
	m_impl->domain.shutdown();
}

} //namespace riwo::bus

#endif //RIWO_BUS_DETAIL_PARTICIPANT_H
