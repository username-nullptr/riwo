// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_TOPIC_STATE_STORE_H
#define RIWO_MSGBUS_TOPIC_STATE_STORE_H

#include <riwo/core/sys_expected.h>
#include <riwo/msgbus/global.h>

namespace riwo::msgbus::topic_state
{

// One record, owned by one open client or authority. Replacing it must be
// atomic. A successful replace guarantees that the replacement survives restart.
// The session serializes load and replace per store. Worker threads may
// change between calls, and different stores may run concurrently.
class RIWO_MSGBUS_API store
{
	RIWO_DISABLE_COPY_MOVE(store)

public:
	class lease;
	using record_type = std::vector<std::byte>;

	store() = default;
	virtual ~store() = 0;

	[[nodiscard]] virtual sys_expected<optional<record_type>> load() = 0;
	[[nodiscard]] virtual sys_expected<void> replace(std::span<const std::byte> record) = 0;

private:
	std::atomic_bool m_in_use {false};
};

using store_ptr = std::shared_ptr<store>;

// Explicitly use this store for simulations or state that can be lost on restart.
[[nodiscard]] RIWO_MSGBUS_API store_ptr make_memory_store();

// The lock is held for the lifetime of the returned store. Use one path per record.
[[nodiscard]] RIWO_MSGBUS_API sys_expected<store_ptr> make_file_store (
	const std::filesystem::path &path, size_t max_record_bytes = 64 * 1024 * 1024
);

// Holds exclusive use of one store instance until destroyed.
class RIWO_MSGBUS_API store::lease
{
public:
	lease(lease &&) noexcept = default;
	~lease();

	[[nodiscard]] static sys_expected<lease> acquire(store_ptr record_store) noexcept;
	[[nodiscard]] const store_ptr &get() const noexcept;

private:
	explicit lease(store_ptr record_store) noexcept;
	store_ptr m_store {};
};

} //namespace riwo::msgbus::topic_state


#endif //RIWO_MSGBUS_TOPIC_STATE_STORE_H
