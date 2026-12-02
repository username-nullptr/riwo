// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_SIMPLE_H
#define RIWO_MSGBUS_SIMPLE_H

#include <riwo/msgbus/participant.h>

namespace riwo::msgbus
{

template <riwo::concepts::tf_opt_token<error_code, publish_receipt> Token = use_sync_t>
RIWO_MSGBUS_TAPI void publish (
	const core_concepts::text_p<char> auto &topic,
	concepts::publish_payload auto &&payload,
	Token &&token = {}
);

template <riwo::concepts::tf_opt_token<error_code, publish_receipt> Token = use_sync_t>
RIWO_MSGBUS_TAPI void publish (
	const core_concepts::text_p<char> auto &topic,
	concepts::publish_payload auto &&payload,
	publish_options options, Token &&token = {}
);

// TODO ... ...

} //namespace riwo::msgbus


#endif //RIWO_MSGBUS_SIMPLE_H
