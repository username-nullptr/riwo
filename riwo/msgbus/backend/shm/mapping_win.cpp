// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifdef _WIN32

#include "mapping.h"
#include <windows.h>

namespace riwo::msgbus::shm::detail { namespace
{

[[nodiscard]] error_code last_error() {
	return {static_cast<int>(GetLastError()), system_category()};
}

} //namespace

mapping::~mapping()
{
	close();
}

error_code mapping::open(const std::string &domain, size_t bytes)
{
	const auto name =
		L"Local\\riwo.msgbus.shm.v1." + std::wstring(domain.begin(), domain.end());

	const auto mutex_name = name + L".mutex";
	const auto mapping_name = name + L".mapping";

	m_mutex = CreateMutexW(nullptr, FALSE, mutex_name.c_str());
	if( not m_mutex )
		return last_error();

	if( auto error = lock(true) )
		return error;

	m_mapping = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr,
		PAGE_READWRITE, 0, static_cast<DWORD>(bytes), mapping_name.c_str()
	);
	if( m_mapping )
	{
		m_data = static_cast<std::byte*>(
			MapViewOfFile(m_mapping, FILE_MAP_WRITE, 0, 0, bytes)
		);
	}
	if( m_data )
	{
#ifdef RIWO_MSGBUS_SHM_WINDOWS_EVENT
		m_event = CreateEventW(nullptr, TRUE, FALSE, (name + L".changed").c_str());
#endif //RIWO_MSGBUS_SHM_WINDOWS_EVENT
		return {};
	}
	auto error = last_error();
	unlock();
	return error;
}

error_code mapping::lock(bool wait)
{
	switch( WaitForSingleObject(m_mutex, wait ? 20 : 0) )
	{
	case WAIT_OBJECT_0:
	case WAIT_ABANDONED:
		return {};

	case WAIT_TIMEOUT:
		return make_error_code(errc::queue_full);

	default: break;
	}
	return last_error();
}

void mapping::unlock() noexcept
{
	ReleaseMutex(m_mutex);
}

void mapping::close() noexcept
{
#ifdef RIWO_MSGBUS_SHM_WINDOWS_EVENT
	if( auto handle = std::exchange(m_event, nullptr) )
		CloseHandle(handle);
#endif //RIWO_MSGBUS_SHM_WINDOWS_EVENT

	if( auto *data = std::exchange(m_data, nullptr) )
		UnmapViewOfFile(data);

	if( auto handle = std::exchange(m_mapping, nullptr) )
		CloseHandle(handle);

	if( auto handle = std::exchange(m_mutex, nullptr) )
		CloseHandle(handle);
}

std::byte *mapping::data() const noexcept
{
	return m_data;
}

#ifdef RIWO_MSGBUS_SHM_WINDOWS_EVENT

bool mapping::attach_notification(asio::windows::object_handle &target) const
{
	HANDLE duplicate = nullptr;
	const auto process = GetCurrentProcess();

	if( not m_event or not DuplicateHandle(process, m_event, process, &duplicate, SYNCHRONIZE, FALSE, 0) )
		return false;

	error_code error;
	error = target.assign(duplicate, error);

	if( error )
		CloseHandle(duplicate);
	return not error;
}

void mapping::notify() const noexcept
{
	if( m_event )
		SetEvent(m_event);
}

void mapping::reset_notification() const noexcept
{
	ResetEvent(m_event);
}

#endif //RIWO_MSGBUS_SHM_WINDOWS_EVENT

} //namespace riwo::msgbus::shm::detail

#endif //_WIN32
