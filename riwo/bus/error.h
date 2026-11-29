// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_ERROR_H
#define RIWO_BUS_ERROR_H

#include <riwo/bus/global.h>
#include <riwo/core/sys_expected.h>

namespace riwo::bus
{

template<typename T>
using result = sys_expected<T>;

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
	reassembly_limit
};

[[nodiscard]] RIWO_BUS_API const error_category_t &error_category() noexcept;
[[nodiscard]] RIWO_BUS_API error_code make_error_code(errc) noexcept;

} //namespace riwo::bus

#if RIWO_USING_BOOST_ASIO
template<> struct boost::system::is_error_code_enum<riwo::bus::errc> : std::true_type {};
#else
template<> struct std::is_error_code_enum<riwo::bus::errc> : std::true_type {};
#endif


#endif //RIWO_BUS_ERROR_H
