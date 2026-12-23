// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#if defined(__APPLE__) || defined(__FreeBSD__)

#include "filesystem_watcher_native.h"
#include <sys/event.h>
#include <unistd.h>
#include <fcntl.h>

namespace riwo::system::detail
{

int watcher_native::open_signal() noexcept
{
	int fd = ::kqueue();
	if( fd >= 0 )
		::fcntl(fd, F_SETFD, FD_CLOEXEC);
	return fd;
}

watcher_native::~watcher_native()
{
	for(auto &[path, fd] : m_subscriptions)
		unsubscribe(fd);
}

int watcher_native::subscribe(const path_t &path) noexcept
{
#ifdef __APPLE__
	constexpr int flags = O_EVTONLY | O_CLOEXEC | O_SYMLINK;
#else //__APPLE__
	constexpr int flags = O_PATH | O_CLOEXEC | O_NOFOLLOW;
#endif //__APPLE__

	int fd = ::open(path.c_str(), flags);
	if( fd < 0 )
		return -1;

	struct kevent event {};
	EV_SET(&event, static_cast<uintptr_t>(fd), EVFILT_VNODE, EV_ADD | EV_CLEAR,
		NOTE_WRITE | NOTE_EXTEND | NOTE_ATTRIB | NOTE_LINK | NOTE_RENAME | NOTE_DELETE | NOTE_REVOKE,
		0, nullptr
	);
	if( ::kevent(m_signal.native_handle(), &event, 1, nullptr, 0, nullptr) == 0 )
		return fd;

	::close(fd);
	return -1;
}

void watcher_native::unsubscribe(int id) noexcept
{
	::close(id);
}

bool watcher_native::drain() noexcept
{
	bool stale = false;
	struct kevent events[64] {};
	const timespec timeout {};

	for(int batch=0; batch<16; ++batch)
	{
		int count = ::kevent(m_signal.native_handle(), nullptr, 0, events, 64, &timeout);
		if( count <= 0 )
			break;

		for(int i=0; i<count; ++i)
		{
			if( events[i].fflags & (NOTE_DELETE | NOTE_RENAME | NOTE_REVOKE) )
				stale = true;
		}
	}
	return stale;
}

} //namespace riwo::system::detail

#endif //__APPLE__ || __FreeBSD__
