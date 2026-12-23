// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "filesystem_watcher.h"
#include "detail/filesystem_watcher_native.h"
#include <optional>

namespace riwo::system::detail { namespace
{

namespace fs = std::filesystem;

using snapshot_t = std::map<fs::path,watch_entry>;
using identity_t = watch_entry::identity_t;

[[nodiscard]] bool missing(const error_code &error) {
	return error == std::errc::no_such_file_or_directory or error == std::errc::not_a_directory;
}

[[nodiscard]] sys_expected<> scan
(snapshot_t &entries, const fs::path &root, watch_mode mode, bool initial)
{
	auto metadata = watch_entry::read(root);
	if( not metadata )
	{
		if( missing(metadata.error()) and (not initial or mode == watch_mode::file) )
			return {};
		return sys_unexpected(metadata.error());
	}
	bool directory = metadata->is_directory();
	if( initial and directory == (mode == watch_mode::file) )
	{
		return sys_unexpected(make_system_error_code(directory ?
			std::errc::is_a_directory : std::errc::not_a_directory
		));
	}
	entries.emplace(root, *metadata);
	if( mode == watch_mode::file or not directory )
		return {};

	// Descend only into real directories. Do not follow symlinks or junctions.
	std::vector pending {root};
	while( not pending.empty() )
	{
		auto dir = std::move(pending.back());
		pending.pop_back();

		std::error_code error {};
		fs::directory_iterator item(dir, error);

		for(; not error and item != fs::directory_iterator{}; item.increment(error) )
		{
			auto &path = item->path();
			auto child = watch_entry::read(path);

			if( not child )
			{
				if( missing(child.error()) )
					continue;
				return sys_unexpected(child.error());
			}
			entries.emplace(path, *child);
			if( mode == watch_mode::recursive and child->is_directory() )
				pending.push_back(path);
		}
		if( error and error != std::errc::no_such_file_or_directory and
			error != std::errc::not_a_directory )
			return sys_unexpected(error_code(error));
	}
	return {};
}

[[nodiscard]] std::vector<filesystem_change> compare(const snapshot_t &before, const snapshot_t &after)
{
	using enum filesystem_change_kind;
	std::vector<filesystem_change> changes {};

	std::map<identity_t,std::optional<size_t>> removed_ids {};
	std::map<identity_t,size_t> new_counts {};

	for(auto &[path, entry] : before)
	{
		if( auto it = after.find(path); it == after.end() )
		{
			if( auto [id,unique] = removed_ids.emplace(entry.identity, changes.size()); not unique )
				id->second.reset();
			changes.push_back({removed, path});
		}
		else if( entry != it->second and (
				not entry.is_directory() or entry.identity != it->second.identity or
				entry.attributes != it->second.attributes
			) )
			changes.push_back({modified, path});
	}
	for(auto &[path, entry] : after)
	{
		if( not before.contains(path) )
			++new_counts[entry.identity];
	}
	for(auto &[path, entry] : after)
	{
		if( before.contains(path) )
			continue;

		auto id = entry.identity;
		if( auto from = removed_ids.find(id);
			id.second and from != removed_ids.end() and from->second and new_counts[id] == 1 )
		{
			auto &change = changes[*from->second];
			change = {
				.kind = renamed,
				.path = path,
				.old_path = std::move(change.path)
			};
		}
		else
			changes.push_back({created, path});
	}
	return changes;
}

} //namespace

struct RIWO_DECL_HIDDEN watch_set
{
	std::map<fs::path,watch_mode> roots {};

	snapshot_t snapshot {};
	watcher_native native;

	explicit watch_set(const asio::any_io_executor &executor) :
		native(executor) {}

	[[nodiscard]] bool covers(const fs::path &path, bool recursive_only = false) const
	{
		if( not recursive_only and roots.contains(path) )
			return true;

		auto direct = path.parent_path();
		auto parent = direct;

		for(;;)
		{
			if( auto it = roots.find(parent);
				it != roots.end() and (it->second == watch_mode::recursive or
				(not recursive_only and it->second == watch_mode::directory and parent == direct)) )
				return true;

			if( parent == parent.root_path() )
				return false;

			parent = parent.parent_path();
		}
	}

	[[nodiscard]] watcher_native::paths_t subscriptions() const
	{
		watcher_native::paths_t wanted {};
		for(auto &[path, mode] : roots)
		{
			wanted.insert(path.parent_path());
			if( mode != watch_mode::file )
				wanted.insert(path);
		}
		for(auto &[path, entry] : snapshot)
		{
			if constexpr( watcher_native::watches_files_v )
				wanted.insert(path);
			else
			{
				if( entry.is_directory() and covers(path, true) )
					wanted.insert(path);
			}
		}
		return wanted;
	}
};

std::shared_ptr<watch_set> make_watch_set(const asio::any_io_executor &exec)
{
	return std::make_shared<watch_set>(exec);
}

sys_expected<> configure_watch(watch_set &set, const fs::path &input, watch_mode mode)
{
	if( input.empty() or input.native().find(fs::path::value_type{}) != fs::path::string_type::npos )
		return sys_unexpected(make_system_error_code(std::errc::invalid_argument));

	std::error_code error {};
	auto path = fs::absolute(input, error).lexically_normal();

	if( error )
		return sys_unexpected(error_code(error));

	if( path != path.root_path() and not path.has_filename() )
		path = path.parent_path();

	if( mode == watch_mode::remove )
	{
		auto root = set.roots.extract(path);
		if( root.empty() )
			return sys_unexpected(make_system_error_code(std::errc::no_such_file_or_directory));

		if( root.mapped() == watch_mode::file )
		{
			if( not set.covers(path) )
				set.snapshot.erase(path);
		}
		else
		{
			std::erase_if(set.snapshot, [&](auto &entry) {
				return not set.covers(entry.first);
			});
		}
		return {};
	}
	if( auto it = set.roots.find(path); it != set.roots.end() )
	{
		if( it->second == mode )
			return {};
		return sys_unexpected(make_system_error_code(std::errc::file_exists));
	}
	snapshot_t baseline {};
	if( auto result = scan(baseline, path, mode, true); not result )
		return result;

	// Adding an overlapping root must not consume a pending change.
	for( auto it = baseline.begin(); it != baseline.end(); )
	{
		if( auto node = baseline.extract(it++); not set.covers(node.key()) )
			set.snapshot.insert(std::move(node));
	}
	set.roots.emplace(path, mode);
	return {};
}

sys_expected<std::vector<filesystem_change>> collect_changes(watch_set &set)
{
	set.native.reconcile(set.subscriptions());
	snapshot_t current {};

	for(auto &[path, mode] : set.roots)
	{
		if( auto result = scan(current, path, mode, false); not result )
			return sys_unexpected(result.error());
	}
	auto changes = compare(set.snapshot, current);
	set.snapshot = std::move(current);
	return changes;
}

bool watch_ready(watch_set &set) noexcept
{
	return set.native.ready();
}

void arm_watch(watch_set &set, std::function<void()> notify)
{
	set.native.arm(std::move(notify));
}

void disarm_watch(watch_set &set) noexcept
{
	set.native.disarm();
}

} //namespace riwo::system::detail
