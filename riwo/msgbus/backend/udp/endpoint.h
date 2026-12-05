// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_BACKEND_UDP_ENDPOINT_H
#define RIWO_MSGBUS_BACKEND_UDP_ENDPOINT_H

#include <riwo/msgbus/backend/udp.h>
#include <set>

namespace riwo::msgbus::udp::detail
{

struct send_operation;
using send_operation_ptr = std::shared_ptr<send_operation>;

class RIWO_DECL_HIDDEN writer
{
public:
	writer(const asio::any_io_executor &exec, const config &options, backend_diagnostic_t report);
	[[nodiscard]] error_code open();

	void async_publish(message value, publish_options options, send_handler_t done);
	void async_close(status_handler_t done);

private:
	void send(const send_operation_ptr &operation);
	void finish(const send_operation_ptr &operation, error_code error);
	void finish_close();

private:
	asio::ip::udp::socket m_socket;
	const asio::ip::udp::endpoint m_destination {};

	const config m_options {};
	const backend_diagnostic_t m_report {};

	std::set<send_operation_ptr> m_active {};
	size_t m_pending_timers = 0;

	status_handler_t m_closed {};
	error_code m_close_error {};
};

using writer_ptr = std::unique_ptr<writer>;

[[nodiscard]] RIWO_DECL_HIDDEN sys_expected<writer_ptr> open_writer (
	const asio::any_io_executor &exec, const config &options, backend_diagnostic_t report
);

class receiver;
using receiver_ptr = std::shared_ptr<receiver>;

[[nodiscard]] RIWO_DECL_HIDDEN error_code subscribe (
	receiver_ptr &state, const config &options, const backend_context &context, std::string topic
);

RIWO_DECL_HIDDEN void unsubscribe(receiver &state, const std::string &topic);
RIWO_DECL_HIDDEN void close(receiver &state, status_handler_t done);

} //namespace riwo::msgbus::udp::detail


#endif //RIWO_MSGBUS_BACKEND_UDP_ENDPOINT_H
