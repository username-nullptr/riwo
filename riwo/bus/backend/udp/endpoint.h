// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_BACKEND_UDP_ENDPOINT_H
#define RIWO_BUS_BACKEND_UDP_ENDPOINT_H

#include <riwo/bus/backend/udp.h>
#include <set>

namespace riwo::bus::udp::detail
{

struct send_operation;

class writer
{
public:
	writer(asio::any_io_executor executor, const config &options, backend_diagnostic report);
	error_code open();
	void async_publish(message value, publish_options options, send_handler done);
	void async_close(status_handler done);

private:
	void send(const std::shared_ptr<send_operation> &operation);
	void finish(const std::shared_ptr<send_operation> &operation, error_code error);
	void finish_close();

	asio::ip::udp::socket m_socket;
	const asio::ip::udp::endpoint m_destination;
	const config m_options;
	const backend_diagnostic m_report;
	std::set<std::shared_ptr<send_operation>> m_active;
	status_handler m_closed;
	error_code m_close_error;
};

sys_expected<std::unique_ptr<writer>> open_writer(asio::any_io_executor executor, const config &options,
	backend_diagnostic report);

class receiver;
error_code subscribe(std::shared_ptr<receiver> &state, const config &options,
	const backend_context &context, std::string topic);
void unsubscribe(receiver &state, const std::string &topic);
void close(receiver &state, status_handler done);

} //namespace riwo::bus::udp::detail

#endif //RIWO_BUS_BACKEND_UDP_ENDPOINT_H
