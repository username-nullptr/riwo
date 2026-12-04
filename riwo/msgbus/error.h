// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_ERROR_H
#define RIWO_MSGBUS_ERROR_H

#include <riwo/msgbus/global.h>

namespace riwo::msgbus
{

enum class errc
{
	invalid_configuration = 1,
	invalid_topic,
	message_too_large,
	qos_not_supported,
	queue_full,
	no_subscribers,
	backend_unavailable,
	invalid_message,
	callback_failed,
	rate_limited,
	reassembly_limit,
	state_no_draft,
	state_needs_rebase,
	state_commit_in_progress,
	state_no_pending_commit,
	state_generation_mismatch,
	state_superseded,
	state_apply_failed,
	state_version_unavailable,
	state_storage_failed,
	state_protocol_error
};

[[nodiscard]] RIWO_MSGBUS_API const error_category_t &error_category() noexcept;
[[nodiscard]] RIWO_MSGBUS_API error_code make_error_code(errc code) noexcept;

} //namespace riwo::msgbus

template <>
struct std::is_error_code_enum<riwo::msgbus::errc> : std::true_type {};

#if RIWO_USING_BOOST_ASIO
template <>
struct boost::system::is_error_code_enum<riwo::msgbus::errc> : std::true_type {};
#endif //RIWO_USING_BOOST_ASIO


#endif //RIWO_MSGBUS_ERROR_H
