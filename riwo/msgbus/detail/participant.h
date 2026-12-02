// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_DETAIL_PARTICIPANT_H
#define RIWO_MSGBUS_DETAIL_PARTICIPANT_H

#include <riwo/msgbus/detail/address.h>
#include <riwo/msgbus/detail/completion.h>
#include <riwo/core/string_tools.h>
#include <utility>

namespace riwo::msgbus
{

template <riwo::concepts::exec Exec>
class RIWO_MSGBUS_TAPI basic_participant<Exec>::impl
{
public:
	template <core_concepts::sched Exec0>
	impl(Exec0 &&exec, std::string_view name, domain_options options) :
		m_domain(std::forward<Exec0>(exec), name, std::move(options)) {}

	domain_t m_domain {};
};

template <riwo::concepts::exec Exec>
template <core_concepts::sched Exec0>
basic_participant<Exec>::basic_participant
(Exec0 &&exec, const core_concepts::text_p<char> auto &dom, domain_options options)
	requires riwo::concepts::match_sched<Exec0, executor_t> :
	m_impl(std::make_unique<impl>(
		std::forward<Exec0>(exec), strtls::as_view(dom), std::move(options)
	))
{

}

template <riwo::concepts::exec Exec>
basic_participant<Exec>::basic_participant
(const core_concepts::text_p<char> auto &dom, domain_options options)
	requires riwo::concepts::match_sched<io_executor_t, executor_t> :
	basic_participant(riwo::get_executor(), dom, std::move(options))
{

}

template <riwo::concepts::exec Exec>
template <core_concepts::sched Exec0>
basic_participant<Exec>::basic_participant(Exec0 &&exec, domain_options options)
	requires riwo::concepts::match_sched<Exec0, executor_t> :
	basic_participant(std::forward<Exec0>(exec), default_domain(), std::move(options))
{

}

template <riwo::concepts::exec Exec>
basic_participant<Exec>::basic_participant(domain_options options)
	requires riwo::concepts::match_sched<io_executor_t, executor_t> :
	basic_participant(riwo::get_executor(), std::move(options))
{

}

template <riwo::concepts::exec Exec>
basic_participant<Exec>::~basic_participant() = default;

template <riwo::concepts::exec Exec>
basic_participant<Exec>::basic_participant(basic_participant &&other) noexcept :
	m_impl(std::make_unique<impl>(std::move(*other.m_impl)))
{

}

template <riwo::concepts::exec Exec>
basic_participant<Exec> &basic_participant<Exec>::operator=(basic_participant &&other) noexcept
{
	if( this != &other )
		*m_impl = std::move(*other.m_impl);
	return *this;
}

template <riwo::concepts::exec Exec>
template <riwo::concepts::tf_opt_token<error_code> Token>
auto basic_participant<Exec>::open(Token &&token)
{
	return m_impl->m_domain.open(std::forward<Token>(token));
}

template <riwo::concepts::exec Exec>
template <riwo::concepts::opt_token<error_code> Token>
auto basic_participant<Exec>::close(Token &&token)
{
	return m_impl->m_domain.close(std::forward<Token>(token));
}

template <riwo::concepts::exec Exec>
void basic_participant<Exec>::shutdown()
{
	m_impl->m_domain.shutdown();
}

template <riwo::concepts::exec Exec>
auto basic_participant<Exec>::publisher
(std::string topic, publisher_options options) -> sys_expected<publisher_t>
{
	publisher_t handle;
	if( auto opened = handle.open(m_impl->m_domain, std::move(topic), options); not opened )
		return sys_unexpected(opened.error());
	return handle;
}

template <riwo::concepts::exec Exec>
template <typename Token>
auto basic_participant<Exec>::subscribe(message_handler handler, Token &&token)
	requires riwo::concepts::tf_opt_token<Token, error_code, subscription_t>
{
	return subscribe(detail::all_topics_star,
		std::move(handler), std::forward<Token>(token)
	);
}

template <riwo::concepts::exec Exec>
template <std::same_as<subscribe_options> Options, typename Token>
auto basic_participant<Exec>::subscribe(Options options, message_handler handler, Token &&token)
	requires riwo::concepts::tf_opt_token<Token, error_code, subscription_t>
{
	return subscribe(detail::all_topics_star,
		std::move(options), std::move(handler), std::forward<Token>(token)
	);
}

template <riwo::concepts::exec Exec>
template <typename Token>
auto basic_participant<Exec>::subscribe
(core_concepts::text_p<char> auto &&topic, message_handler handler, Token &&token)
	requires riwo::concepts::tf_opt_token<Token, error_code, subscription_t>
{
	return subscribe(std::forward<decltype(topic)>(topic),
		subscribe_options{}, std::move(handler), std::forward<Token>(token)
	);
}

template <riwo::concepts::exec Exec>
template <typename Token>
auto basic_participant<Exec>::subscribe
(core_concepts::text_p<char> auto &&topic, subscribe_options options, message_handler handler, Token &&token)
	requires riwo::concepts::tf_opt_token<Token, error_code, subscription_t>
{
	using Topic = decltype(topic);
	const auto &owner = m_impl->m_domain;

	if constexpr( is_detached_v<token_unbound_t<Token>> )
	{
		subscription_t handle;
		handle.open(owner, std::forward<Topic>(topic),
			std::move(options), std::move(handler), std::forward<Token>(token)
		);
		return handle;
	}
	else
	{
		auto executor = owner.endpoint_binding().serial_executor();
		auto handle = std::make_unique<subscription_t>();

		auto opening = handle->open(owner,
			std::forward<Topic>(topic), std::move(options), std::move(handler),
			deferred
		);
		return detail::perform<subscription_t>(executor, std::forward<Token>(token),
			[handle = std::move(handle), opening = std::move(opening)](auto done, auto slot) mutable
			{
				std::move(opening)(asio::bind_cancellation_slot(slot,
				[handle = std::move(handle), done = std::move(done)](error_code error) mutable {
					std::move(done)(error, error ? subscription_t{} : std::move(*handle));
				}));
			});
	}
}

template <riwo::concepts::exec Exec>
sys_expected<void> basic_participant<Exec>::set_backend(std::unique_ptr<backend> value)
{
	return m_impl->m_domain.set_backend(std::move(value));
}

template <riwo::concepts::exec Exec>
auto basic_participant<Exec>::domain() const noexcept -> const domain_t&
{
	return m_impl->m_domain;
}

template <riwo::concepts::exec Exec>
auto basic_participant<Exec>::get_executor() const noexcept -> executor_t
{
	return m_impl->m_domain.get_executor();
}

} //namespace riwo::msgbus


#endif //RIWO_MSGBUS_DETAIL_PARTICIPANT_H
