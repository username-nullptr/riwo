// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_MESSAGE_H
#define RIWO_MSGBUS_MESSAGE_H

#include <riwo/msgbus/payload.h>

namespace riwo::msgbus
{

struct address
{
	std::string domain {};
	std::string topic {};

	auto operator<=>(const address &other) const = default;
};

using message_id = std::array<std::byte,16>;

enum class acknowledgement {
	backend_accepted, subscribers_enqueued
};

struct publish_receipt
{
	message_id id{};
	acknowledgement confirmed = acknowledgement::backend_accepted;
};

class RIWO_MSGBUS_API message
{
public:
	message() = default;
	message(address sour, message_id identity, std::string data);
	message(address sour, message_id identity, std::vector<std::byte> data);
	message(address sour, message_id identity, std::span<const std::byte> data);
	message(address sour, message_id identity, payload data);

	// Views stay valid while an owner of the backing storage lives.
	[[nodiscard]] std::span<const std::byte> bytes() const noexcept;
	[[nodiscard]] std::string_view text() const noexcept;

	[[nodiscard]] const msgbus::payload &payload() const noexcept;

	address source {};
	message_id id {};

private:
	msgbus::payload m_payload {};
};

} //namespace riwo::msgbus


#endif //RIWO_MSGBUS_MESSAGE_H
