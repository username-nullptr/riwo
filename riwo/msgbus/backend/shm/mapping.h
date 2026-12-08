// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_BACKEND_SHM_MAPPING_H
#define RIWO_MSGBUS_BACKEND_SHM_MAPPING_H

#include <riwo/msgbus/backend/shm.h>

#if defined(_WIN32) && (defined(ASIO_HAS_WINDOWS_OBJECT_HANDLE) || defined(BOOST_ASIO_HAS_WINDOWS_OBJECT_HANDLE))
# define RIWO_MSGBUS_SHM_WINDOWS_EVENT
#endif

namespace riwo::msgbus::shm::detail
{

class RIWO_DECL_HIDDEN mapping
{
	RIWO_DISABLE_COPY_MOVE(mapping)

public:
	mapping() = default;
	~mapping();

	// Open leaves the mapping locked so the caller can validate its layout.
	[[nodiscard]] error_code open(const std::string &domain, size_t bytes);
	[[nodiscard]] error_code lock(bool wait);

	void unlock() noexcept;
	void close() noexcept;

	[[nodiscard]] std::byte *data() const noexcept;

#ifdef RIWO_MSGBUS_SHM_WINDOWS_EVENT
	[[nodiscard]] bool attach_notification(asio::windows::object_handle &target) const;
	void notify() const noexcept;

	void reset_notification() const noexcept;
#endif //RIWO_MSGBUS_SHM_WINDOWS_EVENT

private:
	std::byte *m_data = nullptr;

#ifdef _WIN32
	void *m_mutex = nullptr;
	void *m_mapping = nullptr;

# ifdef RIWO_MSGBUS_SHM_WINDOWS_EVENT
	void *m_event = nullptr;
# endif //RIWO_MSGBUS_SHM_WINDOWS_EVENT

#else //_WIN32
	size_t m_size = 0;
	int m_file = -1;
#endif //_WIN32
};

class RIWO_DECL_HIDDEN mapping_lock
{
	RIWO_DISABLE_COPY_MOVE(mapping_lock)

public:
	explicit mapping_lock(mapping &region) noexcept : m_region(region) {}
	~mapping_lock() { m_region.unlock(); }

private:
	mapping &m_region;
};

} //namespace riwo::msgbus::shm::detail


#endif //RIWO_MSGBUS_BACKEND_SHM_MAPPING_H
