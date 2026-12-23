// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifdef _WIN32

#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
# define NOMINMAX
#endif //NOMINMAX

#include "filesystem_watcher_native.h"
#include <Windows.h>

namespace riwo::system::detail
{

namespace fs = std::filesystem;

[[nodiscard]] static std::uintmax_t combine(DWORD high, DWORD low) noexcept {
	return (static_cast<uint64_t>(high) << 32) | low;
}

sys_expected<watch_entry> watch_entry::read(const fs::path &path)
{
	auto handle = CreateFileW(path.c_str(), 0,
		FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
		OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT, nullptr
	);
	if( handle == INVALID_HANDLE_VALUE )
		return sys_unexpected(error_code(static_cast<int>(GetLastError()), system_category()));

	BY_HANDLE_FILE_INFORMATION metadata {};
	const BOOL success = GetFileInformationByHandle(handle, &metadata);

	auto reason = success ? ERROR_SUCCESS : GetLastError();
	CloseHandle(handle);

	if( not success )
		return sys_unexpected(error_code(static_cast<int>(reason), system_category()));

	auto time = [](const FILETIME &value) {
		return combine(value.dwHighDateTime, value.dwLowDateTime);
	};
	return watch_entry {
		{metadata.dwVolumeSerialNumber, combine(metadata.nFileIndexHigh, metadata.nFileIndexLow)},
		combine(metadata.nFileSizeHigh, metadata.nFileSizeLow), metadata.dwFileAttributes,
		{time(metadata.ftLastWriteTime), time(metadata.ftCreationTime)}
	};
}

bool watch_entry::is_directory() const noexcept
{
	return (attributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT))
		== FILE_ATTRIBUTE_DIRECTORY;
}

struct watcher_native::directory_subscription
{
	HANDLE handle = INVALID_HANDLE_VALUE;
	HANDLE signal;

	PTP_IO io = nullptr;
	OVERLAPPED operation {};

	alignas(DWORD) std::array<char,4096> buffer {};
	std::atomic<ULONG> status {ERROR_IO_PENDING};

	explicit directory_subscription(HANDLE event) :
		signal(event) {}

	~directory_subscription()
	{
		if( io )
		{
			CancelIoEx(handle, &operation);
			WaitForThreadpoolIoCallbacks(io, FALSE);
			CloseThreadpoolIo(io);
		}
		if( handle != INVALID_HANDLE_VALUE )
			CloseHandle(handle);
	}

	static void CALLBACK complete
	(PTP_CALLBACK_INSTANCE, void *context, void *, ULONG result, ULONG_PTR, PTP_IO) noexcept
	{
		auto &self = *static_cast<directory_subscription*>(context);
		self.status.store(result, std::memory_order_release);
		SetEvent(self.signal);
	}

	bool open(const fs::path &dir)
	{
		handle = CreateFileW(dir.c_str(), FILE_LIST_DIRECTORY,
			FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
			OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OVERLAPPED, nullptr
		);
		if( handle == INVALID_HANDLE_VALUE )
			return false;

		io = CreateThreadpoolIo(handle, complete, this, nullptr);
		return io and start();
	}

	bool start()
	{
		constexpr DWORD mask = FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_DIR_NAME |
			FILE_NOTIFY_CHANGE_ATTRIBUTES | FILE_NOTIFY_CHANGE_SIZE | FILE_NOTIFY_CHANGE_LAST_WRITE |
			FILE_NOTIFY_CHANGE_CREATION;

		operation = {};
		StartThreadpoolIo(io);

		if( ReadDirectoryChangesW(handle, buffer.data(), static_cast<DWORD>(buffer.size()),
			FALSE, mask, nullptr, &operation, nullptr) or GetLastError() == ERROR_IO_PENDING )
			return true;

		CancelThreadpoolIo(io);
		return false;
	}
};

watcher_native::watcher_native(const asio::any_io_executor &exec) :
	m_signal(exec)
{
	if( auto event = CreateEventW(nullptr, TRUE, FALSE, nullptr) )
	{
		error_code error {};
		error = m_signal.assign(event, error);
		if( error )
			CloseHandle(event);
	}
}

watcher_native::~watcher_native() = default;

bool watcher_native::ready() noexcept
{
	return m_signal.is_open() and WaitForSingleObject(m_signal.native_handle(), 0) == WAIT_OBJECT_0;
}

void watcher_native::reconcile(const paths_t &wanted)
{
	if( not m_signal.is_open() )
		return;

	ResetEvent(m_signal.native_handle());
	std::set<fs::path> failed {};

	std::erase_if(m_subscriptions, [&](auto &entry)
	{
		auto &sub = *entry.second;
		if( not wanted.contains(entry.first) )
			return true;

		auto result = sub.status.exchange(ERROR_IO_PENDING, std::memory_order_acquire);
		if( result == ERROR_IO_PENDING )
			return false;

		if( (result == ERROR_SUCCESS or result == ERROR_NOTIFY_ENUM_DIR) and sub.start() )
			return false;

		// A filesystem may reject notification requests asynchronously.
		// Leave it on the fallback timer instead of immediately resubmitting.
		failed.insert(entry.first);
		return true;
	});
	for(auto &path : wanted)
	{
		if( m_subscriptions.contains(path) or failed.contains(path) )
			continue;

		if( auto sub = std::make_unique<directory_subscription>(m_signal.native_handle()); sub->open(path) )
			m_subscriptions.emplace(path, std::move(sub));
	}
}

void watcher_native::arm(std::function<void()> notify)
{
	if( m_signal.is_open() )
	{
		m_signal.async_wait([notify = std::move(notify)](error_code error) {
			if( not error )
				notify();
		});
	}
}

void watcher_native::disarm() noexcept
{
	error_code ignored {}; RIWO_UNUSED(ignored);
	if( m_signal.is_open() )
		ignored = m_signal.cancel(ignored);
}

} //namespace riwo::system::detail

#endif //_WIN32
