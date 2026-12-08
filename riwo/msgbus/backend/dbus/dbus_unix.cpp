// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifdef RIWO_MSGBUS_HAS_DBUS

#include <riwo/msgbus/backend/dbus.h>
#include <riwo/msgbus/backend/detail/poll_timer.h>
#include <riwo/msgbus/detail/address.h>

#include <dbus/dbus.h>
#include <algorithm>
#include <cstring>
#include <poll.h>

namespace riwo::msgbus::dbus { namespace
{

constexpr char path_v[] = "/org/riwo/Msgbus";
constexpr char interface_v[] = "org.riwo.Msgbus1";

constexpr char member_v[] = "Message";
constexpr char signature_v[] = "ssayay";

constexpr size_t max_payload_v = 4 * 1024 * 1024;
constexpr size_t max_pending_bytes_v = 8 * 1024 * 1024;

constexpr size_t envelope_bytes_v = 2048;
constexpr size_t receive_batch_v = 32;
constexpr size_t io_batch_v = 16;

constexpr auto confirmed_v = acknowledgement::backend_accepted;

using signal_ptr = std::unique_ptr<DBusMessage, decltype(&dbus_message_unref)>;

void close_connection(DBusConnection *connection)
{
	dbus_connection_close(connection);
	dbus_connection_unref(connection);
}

[[nodiscard]] bool valid(const config &value)
{
	return (value.bus == bus_type::session or value.bus == bus_type::system) and
		   value.max_payload_bytes and
		   value.max_payload_bytes <= max_payload_v and
		   value.poll_interval.count() > 0 and
		   value.poll_interval <= std::chrono::seconds(1);
}

class RIWO_DECL_HIDDEN dbus_backend final : public backend
{
public:
	explicit dbus_backend(const config &options) :
		m_options(options) {}

	void async_start(backend_context context, start_handler_t done) override
	{
		m_context = std::move(context);
		if( auto error = open() )
		{
			m_connection.reset();
			std::move(done)(error, capabilities{});
			return ;
		}
		m_timer.emplace(m_context.exec);
		schedule(m_options.poll_interval);

		std::move(done)(error_code{}, capabilities {
			.max_payload_bytes = m_options.max_payload_bytes,
			.wildcard_subscriptions = true
		});
	}

	void async_close(status_handler_t done) override
	{
		if( not m_timer )
		{
			std::move(done)(error_code{});
			return ;
		}
		m_timer->close([this, done = std::move(done)](error_code error) mutable
		{
			m_connection.reset();
			std::move(done)(error);
		});
	}

	void async_publish
	(message value, reliability delivery, publish_options options, send_handler_t done) override
	{
		const auto error = publish(value, delivery, options);
		if( not error )
			(void)m_context.deliver(std::move(value), reliability::best_effort, {});
		std::move(done)(error, confirmed_v);
	}

	void async_subscribe(const std::string &, status_handler_t done) override {
		std::move(done)(subscribe());
	}

private:
	[[nodiscard]] error_code open()
	{
		if( not valid(m_options) or not detail::valid_domain(m_context.domain) )
			return make_error_code(errc::invalid_configuration);

		static const bool threads_ready = dbus_threads_init_default();
		if( not threads_ready )
			return make_error_code(errc::backend_unavailable);

		const auto type = m_options.bus == bus_type::session ? DBUS_BUS_SESSION : DBUS_BUS_SYSTEM;
		m_connection.reset(dbus_bus_get_private(type, nullptr));

		if( not m_connection )
			return make_error_code(errc::backend_unavailable);

		dbus_connection_set_exit_on_disconnect(m_connection.get(), false);
		dbus_connection_set_max_message_size(m_connection.get(), max_payload_v + envelope_bytes_v);

		dbus_connection_set_max_received_size(m_connection.get(), 2 * max_pending_bytes_v);
		dbus_connection_set_max_message_unix_fds(m_connection.get(), 0);

		if( not dbus_connection_set_watch_functions(m_connection.get(),
			add_watch, remove_watch, nullptr, &m_watches, nullptr) )
			return make_system_error_code(std::errc::not_enough_memory);
		return {};
	}

	[[nodiscard]] error_code subscribe()
	{
		if( not connected() )
			return make_error_code(errc::backend_unavailable);

		// Publish-only connections need no copy of signals from other publishers.
		if( m_matched )
			return {};

		const auto match = std::string("type='signal',interface='") + interface_v +
			"',path='" + path_v + "',member='" + member_v + "',arg0='" + m_context.domain + "'";

		DBusError failure = DBUS_ERROR_INIT;
		dbus_bus_add_match(m_connection.get(), match.c_str(), &failure);

		const bool failed = dbus_error_is_set(&failure);
		dbus_error_free(&failure);

		m_matched = not failed;
		return failed ? make_error_code(errc::backend_unavailable) : error_code{};
	}
	using watch_list_t = std::vector<DBusWatch*>;

	[[nodiscard]] static dbus_bool_t add_watch(DBusWatch *watch, void *data) noexcept
	try
	{
		static_cast<watch_list_t*>(data)->push_back(watch);
		return true;
	}
	catch(...) {
		return false;
	}

	static void remove_watch(DBusWatch *watch, void *data) noexcept {
		std::erase(*static_cast<watch_list_t*>(data), watch);
	}

	[[nodiscard]] bool io_ready() const
	{
		for(auto *watch : m_watches)
		{
			if( not dbus_watch_get_enabled(watch) )
				continue;

			const auto flags = dbus_watch_get_flags(watch);
			pollfd descriptor {dbus_watch_get_unix_fd(watch), 0, 0};

			if( flags & DBUS_WATCH_READABLE )
				descriptor.events |= POLLIN;

			if( flags & DBUS_WATCH_WRITABLE )
				descriptor.events |= POLLOUT;

			if( ::poll(&descriptor, 1, 0) > 0 )
				return true;
		}
		return false;
	}

	[[nodiscard]] bool connected() const {
		return m_connection and dbus_connection_get_is_connected(m_connection.get());
	}

	[[nodiscard]] error_code publish(const message &value, reliability delivery, publish_options options)
	{
		if( delivery != reliability::best_effort )
			return make_error_code(errc::qos_not_supported);

		if( value.bytes().size() > m_options.max_payload_bytes )
			return make_error_code(errc::message_too_large);

		if( value.source.domain != m_context.domain or not detail::valid_topic(value.source.topic) )
			return make_error_code(errc::invalid_message);

		if( not connected() )
			return make_error_code(errc::backend_unavailable);

		if( options.deadline and std::chrono::steady_clock::now() >= *options.deadline )
			return asio::error::timed_out;

		if( static_cast<size_t>(dbus_connection_get_outgoing_size(m_connection.get())) >
			max_pending_bytes_v - envelope_bytes_v - value.bytes().size() )
			return make_error_code(errc::queue_full);

		signal_ptr signal (
			dbus_message_new_signal(path_v, interface_v, member_v),
			dbus_message_unref
		);
		const char *domain = value.source.domain.c_str();
		const char *topic = value.source.topic.c_str();

		const auto *id = reinterpret_cast<const unsigned char*>(value.id.data());
		constexpr uint8_t empty = 0;

		const auto *data = value.bytes().empty() ?
			&empty : reinterpret_cast<const unsigned char*>(value.bytes().data());

		if( not signal or not dbus_message_append_args(signal.get(),
			DBUS_TYPE_STRING, &domain, DBUS_TYPE_STRING, &topic,
			DBUS_TYPE_ARRAY, DBUS_TYPE_BYTE, &id, static_cast<int>(value.id.size()),
			DBUS_TYPE_ARRAY, DBUS_TYPE_BYTE, &data, static_cast<int>(value.bytes().size()),
			DBUS_TYPE_INVALID) or not dbus_connection_send(m_connection.get(), signal.get(), nullptr) )
			return make_system_error_code(std::errc::not_enough_memory);

		if( not dbus_connection_read_write(m_connection.get(), 0) )
			return make_error_code(errc::backend_unavailable);
		return {};
	}

	void schedule(std::chrono::milliseconds delay)
	{
		m_timer->wait(delay, [this]
		{
			size_t remaining = receive_batch_v;
			for(size_t count = 0; count < io_batch_v; ++count)
			{
				if( not dbus_connection_read_write(m_connection.get(), 0) )
				{
					report(make_error_code(errc::backend_unavailable));
					return ;
				}
				receive(remaining);
				if( not remaining )
					break;

				if( not io_ready() )
				{
					schedule(m_options.poll_interval);
					return ;
				}
			}
			schedule(std::chrono::milliseconds(0));
		});
	}

	void receive(size_t &remaining)
	{
		while( remaining )
		{
			const signal_ptr signal (
				dbus_connection_pop_message(m_connection.get()),
				dbus_message_unref
			);
			if( not signal )
				return ;
			--remaining;

			if( dbus_message_is_signal(signal.get(), interface_v, member_v) and
				dbus_message_has_path(signal.get(), path_v) and
				not dbus_message_has_sender(signal.get(), dbus_bus_get_unique_name(m_connection.get())) )
				deliver(signal.get());
		}
	}

	void deliver(DBusMessage *signal)
	{
		const char *domain = nullptr;
		const char *topic = nullptr;

		const unsigned char *id_bytes = nullptr;
		const unsigned char *data = nullptr;

		int id_size = 0;
		int size = 0;

		message_id id {};
		if( not dbus_message_has_signature(signal, signature_v) or not dbus_message_get_args(signal, nullptr,
			DBUS_TYPE_STRING, &domain, DBUS_TYPE_STRING, &topic,
			DBUS_TYPE_ARRAY, DBUS_TYPE_BYTE, &id_bytes, &id_size,
			DBUS_TYPE_ARRAY, DBUS_TYPE_BYTE, &data, &size,
			DBUS_TYPE_INVALID) or id_size != static_cast<int>(id.size()) or size < 0 )
		{
			report(make_error_code(errc::invalid_message));
			return ;
		}
		if( m_context.domain != domain )
			return ;

		auto valid_topic = detail::valid_topic(topic);
		if( not valid_topic or static_cast<size_t>(size) > m_options.max_payload_bytes )
		{
			report(make_error_code(valid_topic ? errc::message_too_large : errc::invalid_message));
			return ;
		}
		std::memcpy(id.data(), id_bytes, id.size());
		std::span<const std::byte> bytes;

		if( size )
		{
			bytes = {
				reinterpret_cast<const std::byte*>(data),
				static_cast<size_t>(size)
			};
		}
		(void)m_context.deliver (
			message(address{.domain = m_context.domain, .topic = topic}, id, bytes),
			reliability::best_effort, {}
		);
	}

	void report(const error_code &error) const
	{
		if( m_context.report )
			m_context.report(error, {}, {});
	}

private:
	const config m_options {};
	backend_context m_context {};

	watch_list_t m_watches {};
	std::unique_ptr<DBusConnection,decltype(&close_connection)> m_connection {
		nullptr, close_connection
	};
	optional<detail::poll_timer> m_timer {};
	bool m_matched = false;
};

} //namespace

bool available() noexcept
{
	return true;
}

backend_ptr make_backend(config options)
{
	return std::make_unique<dbus_backend>(options);
}

} //namespace riwo::msgbus::dbus

#endif //RIWO_MSGBUS_HAS_DBUS
