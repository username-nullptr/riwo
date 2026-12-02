// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "udp.h"
#include "udp/endpoint.h"
#include "udp/wire.h"

namespace riwo::msgbus::udp { namespace
{

bool valid(const config &value)
{
	return value.multicast_group.is_multicast() and
		   value.port and
		   value.multicast_hops <= 255 and
		   value.datagram_bytes > detail::header_bytes + 2 and
		   value.datagram_bytes <= detail::max_datagram_bytes and
		   value.max_payload_bytes <= (std::numeric_limits<uint32_t>::max)() and
		   value.max_pending_publishes and
		   value.max_reassemblies and
		   value.max_reassembly_bytes and
		   value.reassembly_timeout.count() > 0 and
		   value.receive_datagrams_per_second and
		   value.receive_datagram_burst and
		   value.receive_bytes_per_second and
		   value.receive_byte_burst >= value.datagram_bytes;
}

class RIWO_DECL_HIDDEN udp_backend final : public backend
{
public:
	explicit udp_backend(config options) :
		m_options(std::move(options)) {}

	~udp_backend() override = default;

public:
	void async_start(backend_context context, start_handler_t done) override
	{
		if( not valid(m_options) )
		{
			std::move(done)(make_error_code(errc::invalid_configuration), capabilities{});
			return ;
		}
		m_context = std::move(context);

		std::move(done)(error_code{}, capabilities {
			.max_payload_bytes = m_options.max_payload_bytes,
			.wildcard_subscriptions = true
		});
	}

	void async_close(status_handler_t done) override
	{
		m_closing = static_cast<int>(not not m_writer) + static_cast<int>(not not m_receiver);
		if( not m_closing )
		{
			std::move(done)(error_code{});
			return ;
		}
		m_closed = std::move(done);

		auto completed = [this](error_code error)
		{
			if( error and not m_close_error )
				m_close_error = error;

			if( not --m_closing )
				std::exchange(m_closed, {})(m_close_error);
		};
		if( m_writer )
			m_writer->async_close(completed);

		if( m_receiver )
			detail::close(*m_receiver, completed);
	}

	void async_publish
	(message value, reliability delivery, publish_options options, send_handler_t done) override
	{
		constexpr auto confirmed = acknowledgement::backend_accepted;
		if( delivery != reliability::best_effort )
		{
			std::move(done)(make_error_code(errc::qos_not_supported), confirmed);
			return ;
		}
		if( detail::metadata_size(value.address) >= m_options.datagram_bytes or
			value.bytes().size() > m_options.max_payload_bytes )
		{
			std::move(done)(make_error_code(errc::message_too_large), confirmed);
			return ;
		}
		if( not m_writer )
		{
			auto writer = detail::open_writer(m_context.exec, m_options, m_context.report);
			if( not writer  )
			{
				m_context.report(writer.error(), value.address, value.id);
				std::move(done)(make_error_code(errc::backend_unavailable), confirmed);
				return ;
			}
			m_writer = std::move(*writer);
		}
		m_writer->async_publish(std::move(value), options, std::move(done));
	}

	void async_subscribe(const std::string &topic, status_handler_t done) override
	{
		const address address {
			.domain = m_context.domain,
			.topic = topic
		};
		if( detail::metadata_size(address) >= m_options.datagram_bytes )
		{
			std::move(done)(make_error_code(errc::message_too_large));
			return ;
		}
		if( auto error = detail::subscribe(m_receiver, m_options, m_context, topic) )
		{
			m_context.report(error, address, {});
			error = make_error_code(errc::backend_unavailable);
			std::move(done)(error);
			return ;
		}
		std::move(done)(error_code{});
	}

	void async_unsubscribe(const std::string &topic, status_handler_t done) override
	{
		if( m_receiver )
			detail::unsubscribe(*m_receiver, topic);
		std::move(done)(error_code{});
	}

private:
	const config m_options {};
	backend_context m_context {};

	detail::writer_ptr m_writer {};
	detail::receiver_ptr m_receiver {};

	status_handler_t m_closed {};
	error_code m_close_error {};
	int m_closing = 0;
};

} //namespace

backend_ptr make_backend(config options)
{
	return std::make_unique<udp_backend>(std::move(options));
}

} //namespace riwo::msgbus::udp
