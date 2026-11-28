// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_MESSAGE_H
#define RIWO_BUS_MESSAGE_H

#include <riwo/bus/global.h>
#include <span>

namespace riwo::bus
{

struct topic_address
{
	std::string domain;
	std::string topic;

	auto operator<=>(const topic_address &) const = default;
};

using message_id = std::array<std::byte, 16>;

struct RIWO_BUS_API message
{
	topic_address address;
	message_id id{};

	message() = default;
	message(topic_address, message_id, std::vector<std::byte>);
	message(topic_address, message_id, std::string);
	message(topic_address, message_id, std::span<const std::byte>);

	// Views stay valid while a message sharing the backing storage lives.
	[[nodiscard]] std::span<const std::byte> bytes() const noexcept;
	[[nodiscard]] std::string_view text() const noexcept;

private:
	std::shared_ptr<const std::byte> m_data;
	std::size_t m_size = 0;
};

enum class acknowledgement { backend_accepted, subscribers_enqueued };

struct publish_receipt
{
	message_id id{};
	acknowledgement confirmed = acknowledgement::backend_accepted;
};

using message_handler = std::function<void(message)>;

} //namespace riwo::bus

#endif //RIWO_BUS_MESSAGE_H
