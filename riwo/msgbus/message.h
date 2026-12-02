// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_MESSAGE_H
#define RIWO_MSGBUS_MESSAGE_H

#include <riwo/msgbus/global.h>
#include <span>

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
	message(msgbus::address source, message_id identity, std::string data);
	message(msgbus::address source, message_id identity, std::vector<std::byte> data);
	message(msgbus::address source, message_id identity, std::span<const std::byte> data);

	// Views stay valid while a message sharing the backing storage lives.
	[[nodiscard]] std::span<const std::byte> bytes() const noexcept;
	[[nodiscard]] std::string_view text() const noexcept;

	msgbus::address address {};
	message_id id {};

private:
	std::shared_ptr<const std::byte> m_data;
	size_t m_size = 0;
};

} //namespace riwo::msgbus


#endif //RIWO_MSGBUS_MESSAGE_H
