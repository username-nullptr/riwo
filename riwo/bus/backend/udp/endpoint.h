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
	writer(asio::any_io_executor, const config &, backend_diagnostic);
	error_code open();
	void async_publish(message, publish_options, send_handler);
	void async_close(status_handler);

private:
	void send(const std::shared_ptr<send_operation> &);
	void finish(const std::shared_ptr<send_operation> &, error_code);
	void finish_close();

	asio::ip::udp::socket m_socket;
	const asio::ip::udp::endpoint m_destination;
	const config m_options;
	const backend_diagnostic m_report;
	std::set<std::shared_ptr<send_operation>> m_active;
	status_handler m_closed;
	error_code m_close_error;
};

sys_expected<std::unique_ptr<writer>> open_writer(asio::any_io_executor, const config &, backend_diagnostic);

class receiver;
error_code subscribe(std::shared_ptr<receiver> &, const config &, const backend_context &, std::string);
void unsubscribe(receiver &, const std::string &);
void close(receiver &, status_handler);

} //namespace riwo::bus::udp::detail

#endif //RIWO_BUS_BACKEND_UDP_ENDPOINT_H
