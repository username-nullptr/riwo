// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "modules.h"
#include <riwo/core/cxx/exception.h>
#include <syncstream>
#include <iostream>

namespace topic_state_example { namespace
{

using namespace std::chrono_literals;

ts::view wait_for_speed(ts::replica &panel, ts::version revision, std::uint32_t expected)
{
	auto applied = panel.wait_applied(revision, riwo::use_future);
	if( applied.wait_for(5s) != std::future_status::ready )
		riwo::runtime_error::loc_throw("Timed out waiting for an applied fan speed");

	auto view = applied.get();
	if( not view.confirmed or view.confirmed->actual != encode_speed(expected) )
		riwo::runtime_error::loc_throw("Unexpected applied fan speed");
	return view;
}

} //namespace

void run_local_demo(rb::participant &bus)
{
	auto owner = open_fan(bus);
	auto a = open_panel(bus, "panel-a");
	auto b = open_panel(bus, "panel-b");

	print_snapshot("panel-a", a.refresh().confirmed.value());
	print_snapshot("panel-b", b.refresh().confirmed.value());

	// Both panels edit the same confirmed revision before either commits.
	a.set(encode_speed(45).bytes()).value();
	b.set(encode_speed(60).bytes()).value();

	const auto first = a.commit();
	if( first.status != ts::commit_status::committed )
		riwo::runtime_error::loc_throw("Panel A could not commit");

	// Panel B receives the applied revision remotely while its draft stays local.
	const auto incoming = wait_for_speed(b, first.version, 45);
	print_snapshot("panel-b", incoming.confirmed.value());

	const auto conflict = b.commit();
	if( conflict.status != ts::commit_status::conflict or b.get() != encode_speed(60) )
		riwo::runtime_error::loc_throw("Expected a conflict with the 60% draft retained");

	std::osyncstream(std::cout) << "[panel-b] conflict, kept 60% draft\n";

	// This scripted operator chooses to keep 60% after reviewing the new revision.
	b.rebase(encode_speed(60).bytes(), conflict.snapshot.value().version()).value();

	const auto second = b.commit();
	if( second.status != ts::commit_status::committed )
		riwo::runtime_error::loc_throw("Panel B could not commit its rebased draft");

	print_snapshot("panel-a", wait_for_speed(a, second.version, 60).confirmed.value());

	auto late = open_panel(bus, "late-panel");
	const auto latest = late.refresh();

	if( latest.confirmed.value().version() != second.version or latest.value != encode_speed(60) )
		riwo::runtime_error::loc_throw("Late panel did not receive the current configuration");

	print_snapshot("late-panel", latest.confirmed.value());
	late.close();

	b.close();
	a.close();
	owner.close();
}

} //namespace topic_state_example
