// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/msgbus/error.h>

namespace riwo::msgbus { namespace
{

#if RIWO_USING_BOOST_ASIO && defined(__GNUC__) && !defined(__clang__)
// The static category is never deleted through its Boost.System base class.
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wnon-virtual-dtor"
#endif //BOOST & GNU

class RIWO_DECL_HIDDEN msgbus_category final : public error_category_t
{
	RIWO_DISABLE_COPY_MOVE(msgbus_category);

public:
	msgbus_category() = default;
#if !RIWO_USING_BOOST_ASIO
	~msgbus_category() override = default;
#endif //RIWO_USING_BOOST_ASIO

public:
	[[nodiscard]] const char *name() const noexcept override {
		return "riwo.msgbus";
	}
	[[nodiscard]] std::string message(int code) const override
	{
		switch( static_cast<errc>(code) )
		{
		case errc::invalid_configuration: return "Invalid msgbus configuration"             ;
		case errc::invalid_topic        : return "Invalid topic name"                    ;
		case errc::message_too_large    : return "Message exceeds backend payload limit" ;
		case errc::qos_not_supported    : return "Backend does not support requested QoS";
		case errc::queue_full           : return "Msgbus queue is full"                     ;
		case errc::no_subscribers       : return "No matching subscribers"               ;
		case errc::backend_unavailable  : return "Msgbus backend is unavailable"            ;
		case errc::invalid_message      : return "Invalid msgbus message"                   ;
		case errc::callback_failed      : return "Subscription callback failed"          ;
		case errc::rate_limited         : return "Msgbus backend receive rate exceeded"     ;
		case errc::reassembly_limit     : return "UDP reassembly capacity exceeded"      ;
		}
		return "Unknown msgbus error";
	}
};

#if RIWO_USING_BOOST_ASIO && defined(__GNUC__) && !defined(__clang__)
# pragma GCC diagnostic pop
#endif //BOOST & GNU

} // namespace

const error_category_t &error_category() noexcept
{
	static constexpr msgbus_category category;
	return category;
}

error_code make_error_code(errc code) noexcept
{
	return { static_cast<int>(code), error_category() };
}

} // namespace riwo::msgbus
