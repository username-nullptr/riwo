// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifdef __linux__

#include "filesystem_watcher_native.h"
#include <sys/inotify.h>
#include <unistd.h>

namespace riwo::system::detail
{

int watcher_native::open_signal() noexcept
{
	return ::inotify_init1(IN_NONBLOCK | IN_CLOEXEC);
}

// Closing the inotify descriptor releases all remaining watches.
watcher_native::~watcher_native() = default;

int watcher_native::subscribe(const path_t &path) noexcept
{
	return ::inotify_add_watch(m_signal.native_handle(), path.c_str(),
		IN_CREATE | IN_DELETE | IN_MODIFY | IN_ATTRIB | IN_MOVED_FROM | IN_MOVED_TO |
		IN_DELETE_SELF | IN_MOVE_SELF | IN_ONLYDIR | IN_DONT_FOLLOW
	);
}

void watcher_native::unsubscribe(int id) noexcept
{
#ifdef __ANDROID__
	// Bionic takes an unsigned descriptor. Only successful subscriptions are stored.
	::inotify_rm_watch(m_signal.native_handle(), static_cast<std::uint32_t>(id));
#else //__ANDROID__
	::inotify_rm_watch(m_signal.native_handle(), id);
#endif //__ANDROID__
}

bool watcher_native::drain() noexcept
{
	bool stale = false;
	alignas(inotify_event) char buffer[16384];

	for(int batch=0; batch<16; ++batch)
	{
		auto count = ::read(m_signal.native_handle(), buffer, sizeof buffer);
		if( count <= 0 )
			break;

		for(size_t pos=0; pos<static_cast<size_t>(count); )
		{
			auto &event = *reinterpret_cast<const inotify_event*>(buffer + pos);
			if( event.mask & (IN_IGNORED | IN_DELETE_SELF | IN_MOVE_SELF | IN_Q_OVERFLOW) )
				stale = true;
			pos += sizeof event + event.len;
		}
	}
	return stale;
}

} //namespace riwo::system::detail

#endif //__linux__
