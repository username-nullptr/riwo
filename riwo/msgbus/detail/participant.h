// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_DETAIL_PARTICIPANT_H
#define RIWO_MSGBUS_DETAIL_PARTICIPANT_H

#include <riwo/msgbus/detail/address.h>

namespace riwo::msgbus { namespace detail
{

template <typename Handle, typename Domain, typename Options, typename Token>
[[nodiscard]] RIWO_MSGBUS_TAPI auto make_topic_state
(const Domain &owner, topic_state::binding binding, Options options, Token &&token)
{
	auto handle = std::make_unique<Handle>();
	auto opening = handle->open(owner, std::move(binding), std::move(options), deferred);

	return perform<Handle>(owner.endpoint_binding().serial_executor(), std::forward<Token>(token),
	[handle = std::move(handle), opening = std::move(opening)](auto done, auto slot) mutable
	{
		auto allocator = asio::get_associated_allocator(done);
		std::move(opening)(asio::bind_allocator(allocator, asio::bind_cancellation_slot(slot,
			[handle = std::move(handle), done = std::move(done)](error_code error) mutable {
				std::move(done)(error, error ? Handle{} : std::move(*handle));
			})
		));
	});
}

} //namespace detail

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
template <typename Exec0>
basic_participant<Exec>::basic_participant(Exec0 &&exec, domain_options options) requires
	(not std::same_as<std::remove_cvref_t<Exec0>, basic_participant>) and
	core_concepts::sched<Exec0> and riwo::concepts::match_sched<Exec0, executor_t> :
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
auto basic_participant<Exec>::subscribe(message_handler_t handler, Token &&token)
	requires riwo::concepts::tf_opt_token<Token, error_code, subscription_t>
{
	return subscribe(detail::all_topics_star,
		std::move(handler), std::forward<Token>(token)
	);
}

template <riwo::concepts::exec Exec>
template <std::same_as<subscribe_options> Options, typename Token>
auto basic_participant<Exec>::subscribe(Options options, message_handler_t handler, Token &&token)
	requires riwo::concepts::tf_opt_token<Token, error_code, subscription_t>
{
	return subscribe(detail::all_topics_star,
		std::move(options), std::move(handler), std::forward<Token>(token)
	);
}

template <riwo::concepts::exec Exec>
template <typename Token>
auto basic_participant<Exec>::subscribe
(core_concepts::text_p<char> auto &&topic, message_handler_t handler, Token &&token)
	requires riwo::concepts::tf_opt_token<Token, error_code, subscription_t>
{
	return subscribe(std::forward<decltype(topic)>(topic),
		subscribe_options{}, std::move(handler), std::forward<Token>(token)
	);
}

template <riwo::concepts::exec Exec>
template <typename Token>
auto basic_participant<Exec>::subscribe
(core_concepts::text_p<char> auto &&topic, subscribe_options options, message_handler_t handler, Token &&token)
	requires riwo::concepts::tf_opt_token<Token, error_code, subscription_t>
{
	const auto &owner = m_impl->m_domain;
	return detail::make_subscription<subscription_t>(owner.endpoint_binding().serial_executor(),
		std::forward<Token>(token), [&](subscription_t &handle) {
			return std::optional(handle.open(owner, std::forward<decltype(topic)>(topic),
				std::move(options), std::move(handler), deferred));
		});
}

template <riwo::concepts::exec Exec>
template <typename Token>
auto basic_participant<Exec>::authority_state
(topic_state::binding binding, topic_state::authority_options options, Token &&token)
	requires riwo::concepts::dis_detached_tf_opt_token<Token, error_code, authority_t>
{
	return detail::make_topic_state<authority_t>(domain(),
		std::move(binding), std::move(options), std::forward<Token>(token)
	);
}

template <riwo::concepts::exec Exec>
template <typename Token>
auto basic_participant<Exec>::authority_state(topic_state::binding binding, Token &&token)
	requires riwo::concepts::dis_detached_tf_opt_token<Token, error_code, authority_t>
{
	return detail::make_topic_state<authority_t>(domain(),
		std::move(binding), std::forward<Token>(token)
	);
}

template <riwo::concepts::exec Exec>
template <typename Token>
auto basic_participant<Exec>::replica_state
(topic_state::binding binding, topic_state::replica_options options, Token &&token)
	requires riwo::concepts::dis_detached_tf_opt_token<Token, error_code, replica_t>
{
	return detail::make_topic_state<replica_t>(domain(),
		std::move(binding), std::move(options), std::forward<Token>(token)
	);
}

template <riwo::concepts::exec Exec>
template <typename Token>
auto basic_participant<Exec>::replica_state
(topic_state::binding binding, core_concepts::text_p<char> auto &&replica_id, Token &&token)
	requires riwo::concepts::dis_detached_tf_opt_token<Token, error_code, replica_t>
{
	return detail::make_topic_state<replica_t>(domain(), std::move(binding),
		std::forward<decltype(replica_id)>(replica_id), std::forward<Token>(token)
	);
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
