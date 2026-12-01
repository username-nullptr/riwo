// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/bus/error.h>

namespace riwo::bus { namespace
{

class RIWO_DECL_HIDDEN bus_category final : public error_category_t
{
public:
	[[nodiscard]] const char *name() const noexcept override {
		return "riwo.bus";
	}
	[[nodiscard]] std::string message(int code) const override
	{
		switch( static_cast<errc>(code) )
		{
		case errc::invalid_configuration: return "Invalid bus configuration"             ;
		case errc::invalid_topic        : return "Invalid topic name"                    ;
		case errc::message_too_large    : return "Message exceeds backend payload limit" ;
		case errc::qos_not_supported    : return "Backend does not support requested QoS";
		case errc::queue_full           : return "Bus queue is full"                     ;
		case errc::no_subscribers       : return "No matching subscribers"               ;
		case errc::backend_unavailable  : return "Bus backend is unavailable"            ;
		case errc::invalid_message      : return "Invalid bus message"                   ;
		case errc::callback_failed      : return "Subscription callback failed"          ;
		case errc::rate_limited         : return "Bus backend receive rate exceeded"     ;
		case errc::reassembly_limit     : return "UDP reassembly capacity exceeded"      ;
		}
		return "Unknown bus error";
	}
};
} // namespace

const error_category_t &error_category() noexcept
{
	static const bus_category category;
	return category;
}

error_code make_error_code(errc code) noexcept
{
	return { static_cast<int>(code), error_category() };
}

} // namespace riwo::bus
