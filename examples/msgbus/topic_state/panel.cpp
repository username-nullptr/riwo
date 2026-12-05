// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "modules.h"
#include <syncstream>
#include <iostream>

namespace topic_state_example { namespace
{

unsigned percent(const ts::value_t &value) {
	if( value.empty() )
		throw std::out_of_range("Fan speed is missing");
	return std::to_integer<unsigned>(value.bytes().front());
}

void print_commit(const ts::commit_result &result)
{
	std::osyncstream out(std::cout);
	if( result.status == ts::commit_status::committed )
		out << "Committed revision " << result.version.revision;

	else if( result.status == ts::commit_status::conflict )
		out << "Conflict. Review the confirmed speed, then use rebase to keep your draft.";

	else if( result.status == ts::commit_status::unknown )
		out << "Result unknown. Use resolve to check the pending commit.";
	else
		out << "Commit failed. " << result.reason;

	out << std::endl;
}

} //namespace

ts::replica open_panel(rb::participant &bus, std::string id)
{
	ts::replica panel;
	panel.open(bus.domain(), fan, {.
		replica_id = std::move(id), .store = ts::make_memory_store()
	});
	return panel;
}

void print_snapshot(std::string_view id, const ts::snapshot &state)
{
	std::osyncstream out(std::cout);
	out << '[' << id << "] revision " << state.config_revision
		<< ", desired " << percent(state.desired) << '%';

	if( state.actual )
		out << ", actual " << percent(*state.actual) << '%';

	if( state.apply_status == ts::apply_status::pending )
		out << " (applying)";
	out << std::endl;
}

void run_panel(rb::participant &bus, const std::string &id)
{
	auto panel = open_panel(bus, id);
	(void)panel.refresh();

	panel.on_snapshot(
	[id, sequence = uint64_t{0}](const ts::view &view) mutable
	{
		if( view.confirmed and view.confirmed->state_seq != sequence )
		{
			sequence = view.confirmed->state_seq;
			print_snapshot(id, *view.confirmed);
		}
	});
	constexpr auto commands = "Commands: set <0-100>, commit, rebase, resolve, quit";
	std::osyncstream(std::cout) << commands << std::endl;

	for(std::string line; std::getline(std::cin, line) and line != "quit"; )
	{
		try {
			if( line.starts_with("set ") )
			{
				const auto input = std::string_view(line).substr(4);
				unsigned value = 0;

				const auto end = input.data() + input.size();
				if( const auto [next, error] = std::from_chars(input.data(), end, value);
					error != std::errc{} or next != end or value > max_speed )
					throw std::runtime_error("Enter a speed between 0 and 100");

				panel.set(encode_speed(value).bytes()).value();
				std::osyncstream(std::cout) << "Local draft " << value << '%' << std::endl;
			}
			else if( line == "commit" )
				print_commit(panel.commit());

			else if( line == "rebase" )
			{
				const auto view = panel.snapshot();
				if( not view.has_draft or not view.confirmed )
					throw std::runtime_error("A draft and a confirmed revision are required");

				panel.rebase(view.value.value().bytes(), view.confirmed->version()).value();
				std::osyncstream(std::cout) << "Draft rebased. Use commit to submit it." << std::endl;
			}
			else if( line == "resolve" )
				print_commit(panel.resolve_commit());
			else
				std::osyncstream(std::cout) << commands << std::endl;
		}
		catch (const std::exception &error) {
			std::osyncstream(std::cout) << error.what() << std::endl;
		}
	}
	panel.unbind_snapshot();
	panel.close();
}

} //namespace topic_state_example
