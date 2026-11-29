// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "endpoint.h"
#include "reassembly.h"
#include <riwo/bus/detail/address.h>

namespace riwo::bus::udp::detail
{

using asio::ip::udp;
using asio::ip::multicast::join_group;
using clock = std::chrono::steady_clock;

namespace
{

// Refill by elapsed time as in the Utilities UDP transport.
class token_bucket
{
public:
	token_bucket(std::size_t rate, std::size_t capacity);
	void refill(clock::time_point now);
	bool available(std::size_t amount) const;
	void consume(std::size_t amount);

private:
	double m_rate;
	double m_capacity;
	double m_tokens;
	clock::time_point m_updated = clock::now();
};

token_bucket::token_bucket(std::size_t rate, std::size_t capacity) :
	m_rate(static_cast<double>(rate)), m_capacity(static_cast<double>(capacity)), m_tokens(m_capacity)
{
}

void token_bucket::refill(clock::time_point now)
{
	m_tokens = std::min(m_capacity, m_tokens + std::chrono::duration<double>(now - m_updated).count() * m_rate);
	m_updated = now;
}

bool token_bucket::available(std::size_t amount) const
{
	return m_tokens >= static_cast<double>(amount);
}

void token_bucket::consume(std::size_t amount)
{
	m_tokens -= static_cast<double>(amount);
}

} //namespace

class receiver : public std::enable_shared_from_this<receiver>
{
public:
	receiver(const config &, backend_context);
	error_code open();
	error_code add(std::string);
	void remove(const std::string &);
	void close(status_handler);

private:
	void read();
	void finish_close();

	void report(error_code error, std::optional<topic_address> address = {}, std::optional<message_id> id = {});

	bool accept(std::size_t size, clock::time_point now);

	void schedule_expiry();

	void receive(std::span<const std::byte> bytes);

	udp::socket m_socket;
	asio::steady_timer m_expiry;
	const config m_options;
	const backend_context m_context;
	std::set<std::string, std::less<>> m_topics;
	token_bucket m_datagrams;
	token_bucket m_bytes;
	std::vector<std::byte> m_buffer;
	udp::endpoint m_sender;
	reassembly_table m_reassembly;
	clock::time_point m_next_rate_report{};
	error_code m_close_error;
	status_handler m_closed;
	std::uint64_t m_generation = 0;
	bool m_closing = false;
	bool m_failed = false;
	bool m_reading = false;
	bool m_expiring = false;
};

receiver::receiver(const config &options, backend_context context) :
	m_socket(context.executor), m_expiry(context.executor), m_options(options), m_context(std::move(context)),
	m_datagrams(options.receive_datagrams_per_second, options.receive_datagram_burst),
	m_bytes(options.receive_bytes_per_second, options.receive_byte_burst), m_buffer(options.datagram_bytes + 1),
	m_reassembly(options)
{
}

error_code receiver::open()
{
	error_code error;
	m_socket.open(udp::v4(), error);
	if( not error )
		m_socket.set_option(udp::socket::reuse_address(true), error);
	if( not error )
		m_socket.bind(udp::endpoint(udp::v4(), m_options.port), error);
	if( not error )
		m_socket.set_option(asio::ip::multicast::enable_loopback(m_options.multicast_loopback), error);
	if( not error )
		m_socket.set_option(join_group(m_options.multicast_group, m_options.interface.value_or(asio::ip::address_v4{})), error);
	return error;
}

void receiver::read()
{
	m_reading = true;
	m_socket.async_receive_from(asio::buffer(m_buffer), m_sender,
		[self = shared_from_this(), generation = m_generation](error_code error, std::size_t size) {
			self->m_reading = false;
			if( self->m_closing )
			{
				self->finish_close();
				return;
			}
			if( generation == self->m_generation )
			{
				if( error and error != asio::error::message_size and error != asio::error::operation_aborted )
				{
					self->m_failed = true;
					self->report(error);
					return;
				}
				if( error != asio::error::operation_aborted )
					self->receive(std::span<const std::byte>(self->m_buffer.data(),
						error ? self->m_buffer.size() : size));
			}
			if( not self->m_topics.empty() )
				self->read();
		});
}

error_code receiver::add(std::string topic)
{
	if( not m_socket.is_open() )
	{
		if( auto error = open() )
		{
			error_code ignored;
			m_socket.close(ignored);
			return error;
		}
		m_failed = false;
	}
	if( m_failed )
		return make_error_code(errc::backend_unavailable);
	m_topics.insert(std::move(topic));
	if( not m_reading )
		read();
	return {};
}

void receiver::remove(const std::string &topic)
{
	m_topics.erase(topic);
	if( m_topics.empty() )
	{
		++m_generation;
		error_code error;
		m_socket.close(error);
		if( error )
			report(error);
		if( m_expiring )
			m_expiry.cancel();
		m_reassembly.clear();
	}
}

void receiver::close(status_handler done)
{
	m_closing = true;
	m_closed = std::move(done);
	if( m_socket.is_open() )
		m_socket.close(m_close_error);
	if( m_expiring )
		m_expiry.cancel();
	m_reassembly.clear();
	finish_close();
}

void receiver::finish_close()
{
	if( not m_reading and not m_expiring and m_closed )
		std::exchange(m_closed, {})(m_close_error);
}

void receiver::report(error_code error, std::optional<topic_address> address, std::optional<message_id> id)
{
	if( m_context.report )
		m_context.report(error, std::move(address), id);
}

bool receiver::accept(std::size_t size, clock::time_point now)
{
	m_datagrams.refill(now);
	m_bytes.refill(now);
	if( m_datagrams.available(1) and m_bytes.available(size) )
	{
		m_datagrams.consume(1);
		m_bytes.consume(size);
		return true;
	}
	if( now >= m_next_rate_report )
	{
		report(make_error_code(errc::rate_limited));
		m_next_rate_report = now + std::chrono::seconds(1);
	}
	return false;
}

void receiver::schedule_expiry()
{
	if( m_expiring or m_reassembly.empty() )
		return;
	m_expiring = true;
	m_expiry.expires_after((std::min)(m_options.reassembly_timeout, std::chrono::milliseconds(1000)));
	m_expiry.async_wait([self = shared_from_this()](error_code error) {
		self->m_expiring = false;
		if( self->m_closing )
		{
			self->finish_close();
		}
		else
		{
			if( not error )
				self->m_reassembly.expire(clock::now());
			self->schedule_expiry();
		}
	});
}

void receiver::receive(std::span<const std::byte> bytes)
{
	const auto now = clock::now();
	if( not accept(bytes.size(), now) )
		return;
	// Wildcard sockets can also receive traffic for other locally joined groups.
	if( belongs_to_another_group(bytes, m_options.multicast_group) )
		return;
	auto part = parse(bytes, m_options);
	if( not part )
	{
		report(make_error_code(errc::invalid_message));
		return;
	}

	if( part->domain != m_context.domain_name )
		return;
	if( not m_topics.contains(part->topic) and
		not m_topics.contains(riwo::bus::detail::all_topics_star) and
		not m_topics.contains(riwo::bus::detail::all_topics_sharp) )
		return;

	topic_address address{std::string(part->domain), std::string(part->topic)};
	auto joined = m_reassembly.accept(m_sender, address, *part, now);
	schedule_expiry();
	if( not joined )
		report(joined.error(), std::move(address), part->id);
	else if( *joined )
		(void)m_context.deliver(std::move(**joined), reliability::best_effort, {});
}

error_code subscribe(std::shared_ptr<receiver> &state, const config &options,
	const backend_context &context, std::string topic)
{
	if( not state )
		state = std::make_shared<receiver>(options, context);
	return state->add(std::move(topic));
}

void unsubscribe(receiver &state, const std::string &topic)
{
	state.remove(topic);
}

void close(receiver &state, status_handler done)
{
	state.close(std::move(done));
}

} //namespace riwo::bus::udp::detail
