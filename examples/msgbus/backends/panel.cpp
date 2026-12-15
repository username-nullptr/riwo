// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "modules.h"
#include <riwo/core/cxx/exception.h>
#include <iostream>

namespace telemetry_example { namespace
{

constexpr std::array<std::string_view, 2> expected_alarms {
	"raised", "cleared"
};

} //namespace

panel::panel(asio::io_context &io) :
	m_arrival(io)
{

}

riwo::awaitable<rb::subscription> panel::subscribe(rb::participant &control)
{
	co_return co_await control.subscribe(alarm_topic, [this](const rb::message &event)
	{
		std::cout << "[panel] " << event.source.domain << '/' << event.source.topic
			<< " = " << event.text() << '\n';

		m_displayed.emplace_back(event.text());
		if( m_displayed.size() == expected_alarms.size() )
			m_arrival.cancel();
	},
	riwo::use_awaitable);
}

riwo::awaitable<void> panel::wait()
{
	if( m_displayed.size() < expected_alarms.size() )
	{
		m_arrival.expires_after(std::chrono::seconds(3));
		(void)co_await m_arrival.async_wait(riwo::as_expected(riwo::use_awaitable));
	}
	if( not std::ranges::equal(m_displayed, expected_alarms) )
		riwo::runtime_error::loc_throw("Expected raised and cleared alarms at the panel");
}

} //namespace telemetry_example
