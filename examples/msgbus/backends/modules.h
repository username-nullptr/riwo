// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_EXAMPLE_MSGBUS_BACKENDS_MODULES_H
#define RIWO_EXAMPLE_MSGBUS_BACKENDS_MODULES_H

#include <riwo/msgbus.h>

namespace telemetry_example
{

namespace rb = riwo::msgbus;

constexpr auto temperature_topic = "sensor/temperature";
constexpr auto alarm_topic = "alarm/state";

constexpr std::array temperatures {24, 32, 34, 26};

[[nodiscard]] riwo::awaitable<void> send_readings(rb::participant &telemetry);

class gateway
{
public:
	[[nodiscard]] riwo::awaitable<rb::subscription> subscribe (
		rb::participant &telemetry, rb::participant &control
	);
	void verify() const;

private:
	std::shared_ptr<std::vector<int>> m_received =
		std::make_shared<std::vector<int>>();
};

class panel
{
public:
	explicit panel(asio::io_context &io);

	[[nodiscard]] riwo::awaitable<rb::subscription> subscribe(rb::participant &control);
	[[nodiscard]] riwo::awaitable<void> wait();

private:
	asio::steady_timer m_arrival;
	std::vector<std::string> m_displayed {};
};

} //namespace telemetry_example

#endif //RIWO_EXAMPLE_MSGBUS_BACKENDS_MODULES_H
