// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_SYSTEM_FILESYSTEM_WATCHER_H
#define RIWO_SYSTEM_FILESYSTEM_WATCHER_H

#include <riwo/system/global.h>
#include <riwo/core/async_expected.h>

namespace riwo::system
{

enum class filesystem_change_kind {
	created, modified, removed, renamed
};

struct filesystem_change
{
	filesystem_change_kind kind {};
	std::filesystem::path path {};
	std::filesystem::path old_path {};
};

// Registrations follow paths, including after removal and recreation.
// The executor's context must outlive the watcher.
template <concepts::exec Exec = asio::any_io_executor>
class RIWO_SYSTEM_TAPI basic_filesystem_watcher
{
	RIWO_DISABLE_COPY(basic_filesystem_watcher)

public:
	using executor_type = Exec;
	using executor_t = executor_type;

	using path_t = std::filesystem::path;
	using changes_t = std::vector<filesystem_change>;

public:
	basic_filesystem_watcher() noexcept = default;
	~basic_filesystem_watcher();

	basic_filesystem_watcher(basic_filesystem_watcher &&other) noexcept = default;
	basic_filesystem_watcher &operator=(basic_filesystem_watcher &&other) noexcept;

public:
	template <concepts::sched Scheduler,
		typename Rep = milliseconds::rep, typename Period = milliseconds::period>
	[[nodiscard]] static sys_expected<basic_filesystem_watcher> open (
		Scheduler &&scheduler, const duration<Rep,Period> &interval = milliseconds(2000)
	) requires
		concepts::match_sched<Scheduler,executor_t>;

	template <typename Rep = milliseconds::rep, typename Period = milliseconds::period>
	[[nodiscard]] static sys_expected<basic_filesystem_watcher> open (
		const duration<Rep,Period> &interval = milliseconds(2000)
	) requires
		concepts::match_sched<io_executor_t,executor_t>;

public:
	sys_expected<> add_file(const path_t &path);
	sys_expected<> add_directory(const path_t &path, bool recursive = false);
	sys_expected<> remove(const path_t &path);

	// One wait may be active. Synchronous waits run on the calling thread.
	template <typename Token = use_sync_t>
	auto wait(Token &&token = {}) requires
		concepts::tf_opt_token<Token,error_code,changes_t> or
		concepts::time_p<Token>;

	void cancel() noexcept;
	[[nodiscard]] executor_t get_executor() const
		noexcept(concepts::match_def_exec<executor_t>);

private:
	class impl;
	std::shared_ptr<impl> m_impl {};
};

using filesystem_watcher = basic_filesystem_watcher<>;

} //namespace riwo::system
#include <riwo/system/detail/filesystem_watcher.h>


#endif //RIWO_SYSTEM_FILESYSTEM_WATCHER_H
