// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_SYSTEM_DETAIL_FILESYSTEM_WATCHER_NATIVE_H
#define RIWO_SYSTEM_DETAIL_FILESYSTEM_WATCHER_NATIVE_H

#include <riwo/system/global.h>
#include <riwo/core/sys_expected.h>
#include <map>
#include <set>

namespace riwo::system::detail
{

struct RIWO_DECL_HIDDEN watch_entry
{
	using identity_t = std::pair<std::uintmax_t,std::uintmax_t>;

	identity_t identity {};

	std::uintmax_t size = 0;
	std::uintmax_t attributes = 0;

	std::array<std::uintmax_t,4> timestamps {};

	[[nodiscard]] static sys_expected<watch_entry> read(const std::filesystem::path &path);
	[[nodiscard]] bool is_directory() const noexcept;

	[[nodiscard]] bool operator==(const watch_entry &) const = default;
};

// Native events wake the watcher. Snapshot comparisons determine the changes.
class RIWO_DECL_HIDDEN watcher_native
{
	RIWO_DISABLE_COPY_MOVE(watcher_native)

public:
	using path_t = std::filesystem::path;
	using paths_t = std::set<path_t>;

#if defined(__APPLE__) || defined(__FreeBSD__)
	// kqueue directory events describe membership, not child writes.
	static constexpr bool watches_files_v = true;
#else //unix
	static constexpr bool watches_files_v = false;
#endif //unix

	explicit watcher_native(const asio::any_io_executor &exec);
	~watcher_native();

	void reconcile(const paths_t &wanted);
	[[nodiscard]] bool ready() noexcept;
	void arm(std::function<void()> notify);
	void disarm() noexcept;

private:
#ifdef _WIN32
	struct directory_subscription;

	asio::windows::object_handle m_signal;

	// Construct the map in the Windows translation unit where its pointee is complete.
	std::map<path_t,std::unique_ptr<directory_subscription>> m_subscriptions;

#elif defined(__linux__) || defined(__APPLE__) || defined(__FreeBSD__)
	asio::posix::stream_descriptor m_signal;
	std::map<path_t,int> m_subscriptions {};

	[[nodiscard]] static int open_signal() noexcept;

	[[nodiscard]] int subscribe(const path_t &path) noexcept;
	void unsubscribe(int id) noexcept;

	[[nodiscard]] bool drain() noexcept;
#endif //_WIN32
};

} //namespace riwo::system::detail


#endif //RIWO_SYSTEM_DETAIL_FILESYSTEM_WATCHER_NATIVE_H
