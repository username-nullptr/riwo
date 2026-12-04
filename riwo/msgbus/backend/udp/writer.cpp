// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "endpoint.h"
#include "wire.h"

namespace riwo::msgbus::udp::detail
{

using asio::ip::udp;
using clock_t = std::chrono::steady_clock;

struct send_operation
{
	send_operation(asio::any_io_executor executor, message outgoing, const config &config_value,
		publish_options options, send_handler_t callback);

	void cancel(error_code error);

	asio::steady_timer timer;
	message value;
	const size_t stride;
	std::vector<std::byte> header;
	optional<clock_t::time_point> deadline;
	send_handler_t done;
	asio::cancellation_signal signal;
	error_code cancel_error;
	size_t offset = 0;
	uint32_t index = 0;
};

send_operation::send_operation(asio::any_io_executor executor, message outgoing, const config &config_value,
	publish_options options, send_handler_t callback) :
	timer(std::move(executor)), value(std::move(outgoing)),
	stride(config_value.datagram_bytes - metadata_size(value.address)),
	header(make_header(value, stride, config_value.multicast_group)),
	deadline(options.deadline), done(std::move(callback))
{
}

void send_operation::cancel(error_code error)
{
	if( not cancel_error )
	{
		cancel_error = error;
		signal.emit(asio::cancellation_type::terminal);
	}
}

writer::writer(asio::any_io_executor executor, const config &options, backend_diagnostic_t report) :
	m_socket(std::move(executor)), m_destination(options.multicast_group, options.port),
	m_options(options), m_report(std::move(report))
{
}

error_code writer::open()
{
	error_code error;
	m_socket.open(udp::v4(), error);
	if( not error and m_options.interface )
		m_socket.set_option(asio::ip::multicast::outbound_interface(*m_options.interface), error);
	if( not error )
		m_socket.set_option(asio::ip::multicast::enable_loopback(m_options.multicast_loopback), error);
	if( not error )
		m_socket.set_option(asio::ip::multicast::hops(static_cast<int>(m_options.multicast_hops)), error);
	return error;
}

void writer::async_publish(message value, publish_options options, send_handler_t done)
{
	if( m_active.size() >= m_options.max_pending_publishes )
	{
		done(make_error_code(errc::queue_full), acknowledgement::backend_accepted);
		return ;
	}
	auto operation = std::make_shared<send_operation>(m_socket.get_executor(), std::move(value),
		m_options, options, std::move(done));
	m_active.insert(operation);
	auto slot = asio::get_associated_cancellation_slot(operation->done);
	if( slot.is_connected() )
		slot.assign([weak = std::weak_ptr(operation)](asio::cancellation_type type) {
			if( type != asio::cancellation_type::none )
			{
				if( auto pending = weak.lock() )
					pending->cancel(asio::error::operation_aborted);
			}
		});
	if( operation->deadline )
	{
		operation->timer.expires_at(*operation->deadline);
		operation->timer.async_wait([this, weak = std::weak_ptr(operation)](error_code error) {
			if( not error )
			{
				if( auto pending = weak.lock() )
					pending->cancel(asio::error::timed_out);
			}
			--m_pending_timers;
			finish_close();
		});
		++m_pending_timers;
	}
	send(operation);
}

void writer::async_close(status_handler_t done)
{
	m_closed = std::move(done);
	m_socket.close(m_close_error);
	finish_close();
}

void writer::send(const std::shared_ptr<send_operation> &operation)
{
	if( operation->deadline and clock_t::now() >= *operation->deadline )
	{
		finish(operation, asio::error::timed_out);
		return ;
	}
	const auto payload = operation->value.bytes();
	const auto chunk = payload.subspan(operation->offset, std::min(operation->stride, payload.size() - operation->offset));
	write_fragment_index(operation->header, operation->index);
	const std::array buffers{asio::const_buffer(operation->header.data(), operation->header.size()),
		asio::const_buffer(chunk.data(), chunk.size())};
	m_socket.async_send_to(buffers, m_destination, asio::bind_cancellation_slot(operation->signal.slot(),
		[this, operation, expected = operation->header.size() + chunk.size(), size = chunk.size()]
		(error_code error, size_t sent) {
			if( operation->cancel_error )
				error = operation->cancel_error;
			if( not error and sent != expected )
				error = asio::error::message_size;
			operation->offset += size;
			if( error or operation->offset == operation->value.bytes().size() )
			{
				finish(operation, error);
			}
			else
			{
				++operation->index;
				send(operation);
			}
		}));
}

void writer::finish(const std::shared_ptr<send_operation> &operation, error_code error)
{
	if( operation->deadline )
		operation->timer.cancel();
	if( error and error != asio::error::operation_aborted and error != asio::error::timed_out and m_report )
		m_report(error, operation->value.address, operation->value.id);
	m_active.erase(operation);
	std::move(operation->done)(error, acknowledgement::backend_accepted);
	finish_close();
}

void writer::finish_close()
{
	if( m_active.empty() and not m_pending_timers and m_closed )
		std::exchange(m_closed, {})(m_close_error);
}

sys_expected<std::unique_ptr<writer>> open_writer(asio::any_io_executor exec, const config &options,
	backend_diagnostic_t report)
{
	auto port = std::make_unique<writer>(std::move(exec), options, std::move(report));
	if( auto error = port->open() )
		return sys_unexpected(error);
	return port;
}

} //namespace riwo::msgbus::udp::detail
