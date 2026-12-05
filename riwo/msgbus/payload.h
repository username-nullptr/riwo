// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_PAYLOAD_H
#define RIWO_MSGBUS_PAYLOAD_H

#include <riwo/msgbus/global.h>
#include <span>

namespace riwo::msgbus
{

class RIWO_MSGBUS_API payload
{
public:
	payload() = default;
	explicit payload(std::string data);
	explicit payload(std::vector<std::byte> data);
	explicit payload(std::span<const std::byte> data);

public:
	// Copies share the storage. Views are valid while an owner of that storage lives.
	[[nodiscard]] std::span<const std::byte> bytes() const noexcept;

	// A view of the original bytes, with no encoding conversion or validation.
	[[nodiscard]] std::string_view text() const noexcept;

	[[nodiscard]] size_t size() const noexcept;
	[[nodiscard]] bool empty() const noexcept;

	[[nodiscard]] bool operator==(const payload &other) const noexcept;

private:
	std::shared_ptr<const std::byte> m_data;
	size_t m_size = 0;
};

} //namespace riwo::msgbus


#endif //RIWO_MSGBUS_PAYLOAD_H
