// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#if defined(__unix__) || defined(__APPLE__)
#include "riwo/core/cxx/cplusplus.h"

#include "filesystem_watcher_native.h"

#include <cerrno>
#include <sys/stat.h>

#if defined(__linux__) || defined(__APPLE__) || defined(__FreeBSD__)
# include <unistd.h>
# include <poll.h>
#endif

namespace riwo::system::detail
{

sys_expected<watch_entry> watch_entry::read(const std::filesystem::path &path)
{
	struct stat metadata {};
	if( ::lstat(path.c_str(), &metadata) < 0 )
		return sys_unexpected(error_code(errno, riwo::system_category()));

#ifdef __APPLE__
	auto &modified = metadata.st_mtimespec;
	auto &changed = metadata.st_ctimespec;
#else //__APPLE__
	auto &modified = metadata.st_mtim;
	auto &changed = metadata.st_ctim;
#endif //__APPLE__

	return watch_entry {
		{
			static_cast<std::uintmax_t>(metadata.st_dev),
			static_cast<std::uintmax_t>(metadata.st_ino)
		},
		static_cast<std::uintmax_t>(metadata.st_size),
		static_cast<std::uintmax_t>(metadata.st_mode),
		{
			static_cast<std::uintmax_t>(modified.tv_sec),
			static_cast<std::uintmax_t>(modified.tv_nsec),
			static_cast<std::uintmax_t>(changed.tv_sec),
			static_cast<std::uintmax_t>(changed.tv_nsec)
		}
	};
}

bool watch_entry::is_directory() const noexcept
{
	return S_ISDIR(static_cast<mode_t>(attributes));
}

#if defined(__linux__) || defined(__APPLE__) || defined(__FreeBSD__)

watcher_native::watcher_native(const asio::any_io_executor &exec) :
	m_signal(exec)
{
	if( int fd = open_signal(); fd >= 0 )
	{
		error_code error {};
		m_signal.assign(fd, error);
		if( error )
			::close(fd);
	}
}

bool watcher_native::ready() noexcept
{
	if( not m_signal.is_open() )
		return false;

	pollfd descriptor {m_signal.native_handle(), POLLIN, 0};
	return ::poll(&descriptor, 1, 0) > 0;
}

void watcher_native::reconcile(const paths_t &wanted)
{
	if( not m_signal.is_open() )
		return;

	// A moved or deleted path may still have a watch on the old inode.
	bool stale = drain();
	std::erase_if(m_subscriptions, [&](auto &entry)
	{
		if( not stale and wanted.contains(entry.first) )
			return false;

		unsubscribe(entry.second);
		return true;
	});
#ifdef __linux__
	// inotify_rm_watch enqueues IN_IGNORED. Consume it before reusing IDs.
	if( stale )
		RIWO_UNUSED(drain());
#endif //__linux__

	for(auto &path : wanted)
	{
		if( m_subscriptions.contains(path) )
			continue;

		if( int id = subscribe(path); id >= 0 )
			m_subscriptions.emplace(path, id);
	}
}

void watcher_native::arm(std::function<void()> notify)
{
	if( m_signal.is_open() )
	{
		m_signal.async_wait(asio::posix::stream_descriptor::wait_read,
		[notify = std::move(notify)](error_code error)
		{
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

#else //unix

// Other Unix platforms use the watcher's periodic snapshot scan.
watcher_native::watcher_native(const asio::any_io_executor &)
{

}

watcher_native::~watcher_native() = default;

bool watcher_native::ready() noexcept
{
	return false;
}

void watcher_native::reconcile(const paths_t&)
{

}

void watcher_native::arm(std::function<void()>)
{

}

void watcher_native::disarm() noexcept
{

}

#endif //unix

} //namespace riwo::system::detail

#endif //__unix__
