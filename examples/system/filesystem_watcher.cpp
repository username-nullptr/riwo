// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/system/filesystem_watcher.h>
#include <riwo/system/temporary.h>
#include <iostream>

int main()
try
{
	using namespace std::chrono_literals;
	using namespace riwo::system;

	// docs:begin system.filesystem-watcher.waits
	auto scratch = temp_directory::create();
	riwo::sys_expected_loc_throw(scratch, "Create watched directory");

	asio::io_context context;
	auto watcher = filesystem_watcher::open(context);

	riwo::sys_expected_loc_throw(watcher, "Open filesystem watcher");
	riwo::sys_expected_loc_throw(watcher->add_directory(scratch->path()), "Watch directory");

	auto file = temp_file::create(scratch->path());
	riwo::sys_expected_loc_throw(file, "Create watched file");

	// Synchronous waits scan without running the I/O context.
	for(auto &change : watcher->wait(2s))
	{
		if( change.kind == filesystem_change_kind::created )
			std::cout << "Created: " << change.path << '\n';
	}
	// The asynchronous wait completes on the watcher's context.
	auto pending = watcher->wait(riwo::redirect_time(riwo::use_future, 2s));
	riwo::sys_expected_loc_throw(file->remove(), "Remove watched file");

	context.run();
	for(auto &change : pending.get())
	{
		if( change.kind == filesystem_change_kind::removed )
			std::cout << "Removed: " << change.path << '\n';
	}
	// docs:end system.filesystem-watcher.waits
	return 0;
}
catch(const std::exception &ex)
{
	std::cerr << ex.what() << '\n';
	return 1;
}
