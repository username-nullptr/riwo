// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_SIMPLE_H
#define RIWO_MSGBUS_SIMPLE_H

#include <riwo/msgbus/participant.h>

namespace riwo::msgbus
{

// Register an existing domain by name. The caller owns and opens it.
RIWO_MSGBUS_API void set_domain(const domain &dom);
RIWO_MSGBUS_API void set_domain(const participant &par);

// Remove this particular domain, or remove the registration for a name.
// An empty name removes the registration for default_domain().
RIWO_MSGBUS_API void unset_domain(const domain &dom);
RIWO_MSGBUS_TAPI void unset_domain(const core_concepts::text_p<char> auto &dom);

// An empty address domain selects default_domain(). An absent registration reports operation_aborted.
template <riwo::concepts::tf_opt_token<error_code, publish_receipt> Token = use_sync_t>
RIWO_MSGBUS_TAPI auto publish(const address &addr,
	concepts::publish_payload auto &&payload, Token &&token = {}
);

template <riwo::concepts::tf_opt_token<error_code, publish_receipt> Token = use_sync_t>
RIWO_MSGBUS_TAPI auto publish(const address &addr,
	concepts::publish_payload auto &&payload, publish_options options, Token &&token = {}
);

// Omitting the address subscribes to all topics of default_domain().
template <typename Token = detached_t>
[[nodiscard]] RIWO_MSGBUS_TAPI auto subscribe (
	message_handler_t handler, Token &&token = {}
) requires
	riwo::concepts::tf_opt_token<Token, error_code, subscription>;

template <std::same_as<subscribe_options> Options, typename Token = detached_t>
[[nodiscard]] RIWO_MSGBUS_TAPI auto subscribe (
	Options options, message_handler_t handler, Token &&token = {}
) requires
	riwo::concepts::tf_opt_token<Token, error_code, subscription>;

template <typename Token = detached_t>
[[nodiscard]] RIWO_MSGBUS_TAPI auto subscribe (
	const address &addr, message_handler_t handler, Token &&token = {}
) requires
	riwo::concepts::tf_opt_token<Token, error_code, subscription>;

template <typename Token = detached_t>
[[nodiscard]] RIWO_MSGBUS_TAPI auto subscribe(const address &addr,
	subscribe_options options, message_handler_t handler, Token &&token = {}
) requires
	riwo::concepts::tf_opt_token<Token, error_code, subscription>;

} //namespace riwo::msgbus
#include <riwo/msgbus/detail/simple.h>


#endif //RIWO_MSGBUS_SIMPLE_H
