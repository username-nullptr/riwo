// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "shm.h"
#include <riwo/msgbus/detail/address.h>

#if defined(_WIN32) || defined(__unix__) || defined(__APPLE__)

#include "detail/poll_timer.h"
#include "shm/mapping.h"

#include <atomic>
#include <set>

namespace riwo::msgbus::shm { namespace
{

namespace bus = msgbus::detail;

constexpr uint32_t layout_magic_v = 0x52534831;

constexpr size_t max_topic_bytes_v = 1024;
constexpr size_t max_mapping_bytes_v = 64 * 1024 * 1024;

#ifdef _WIN32

constexpr size_t receive_batch_v = 128;
constexpr size_t receive_bytes_v = 1024 * 1024;
constexpr bool wait_for_read_lock_v = true;

#else //_WIN32

constexpr size_t receive_batch_v = 8;
constexpr size_t receive_bytes_v = max_mapping_bytes_v;
constexpr bool wait_for_read_lock_v = false;

#endif //_WIN32

constexpr auto confirmed_v = acknowledgement::backend_accepted;

#if !defined(__cpp_lib_atomic_ref) && (defined(__GNUC__) || defined(__clang__))
// Keep the mapped representation identical when the standard library lacks atomic_ref.
class RIWO_DECL_HIDDEN shared_counter_t
{
public:
	static constexpr size_t required_alignment_v = alignof(uint32_t);
	static constexpr bool is_always_lock_free_v = __atomic_always_lock_free(sizeof(uint32_t), nullptr);

	explicit shared_counter_t(uint32_t &value) noexcept :
		m_value(value) {}

	[[nodiscard]] uint32_t load() const noexcept {
		return __atomic_load_n(&m_value, __ATOMIC_SEQ_CST);
	}
	void store(uint32_t value) const noexcept {
		__atomic_store_n(&m_value, value, __ATOMIC_SEQ_CST);
	}
	uint32_t exchange(uint32_t value) const noexcept {
		return __atomic_exchange_n(&m_value, value, __ATOMIC_SEQ_CST);
	}

private:
	uint32_t &m_value;
};
#else //
using shared_counter_t = std::atomic_ref<uint32_t>;
#endif //

static_assert(shared_counter_t::is_always_lock_free);

struct header
{
	alignas(shared_counter_t::required_alignment)
	uint32_t magic {};

	uint32_t slots = 0;
	uint32_t payload_bytes = 0;

	alignas(shared_counter_t::required_alignment)
	uint32_t latest {};
};

struct record
{
	uint32_t sequence = 0;
	uint32_t topic_bytes{};
	uint32_t payload_bytes{};
	message_id id {};
};

constexpr size_t alignment_v = shared_counter_t::required_alignment;
constexpr size_t record_overhead_v = alignment_v + sizeof(record) + max_topic_bytes_v;

[[nodiscard]] size_t slot_bytes(size_t payload_bytes) {
	return (record_overhead_v + payload_bytes + alignment_v - 1) / alignment_v * alignment_v;
}

[[nodiscard]] bool valid(const config &value)
{
	return value.max_payload_bytes and
		   value.max_payload_bytes <= max_mapping_bytes_v and
		   std::has_single_bit(value.queue_messages) and
		   value.queue_messages <= (max_mapping_bytes_v - sizeof(header)) / slot_bytes(value.max_payload_bytes) and
		   value.poll_interval.count() > 0 and
		   value.poll_interval <= std::chrono::seconds(1);
}

class RIWO_DECL_HIDDEN shm_backend final : public backend
{
public:
	explicit shm_backend(const config &options) :
		m_options(options) {}

	void async_start(backend_context context, start_handler_t done) override
	{
		m_context = std::move(context);
		if( auto error = open() )
		{
			m_region.close();
			std::move(done)(error, capabilities{});
			return ;
		}
		m_timer.emplace(m_context.exec);

#ifdef RIWO_MSGBUS_SHM_WINDOWS_EVENT
		m_notification.emplace(m_context.exec);
		if( not m_region.attach_notification(*m_notification) )
			m_notification.reset();
#endif //RIWO_MSGBUS_SHM_WINDOWS_EVENT

		std::move(done)(error_code{}, capabilities {
			.max_payload_bytes = m_options.max_payload_bytes,
			.wildcard_subscriptions = true
		});
	}

	void async_close(status_handler_t done) override
	{
		m_topics.clear();
		if( not m_timer )
		{
			std::move(done)(error_code{});
			return ;
		}
		m_closed = std::move(done);

#ifdef RIWO_MSGBUS_SHM_WINDOWS_EVENT
		cancel_notification();
#endif //RIWO_MSGBUS_SHM_WINDOWS_EVENT

		m_timer->close([this](error_code error)
		{
			if( error and not m_close_error )
				m_close_error = error;

			m_timer_drained = true;
			finish_close();
		});
	}

	void async_publish
	(message value, reliability delivery, publish_options options, send_handler_t done) override
	{
		const auto error = publish(value, delivery, options);

#ifdef RIWO_MSGBUS_SHM_WINDOWS_EVENT
		if( not error )
			m_region.notify();
#endif //RIWO_MSGBUS_SHM_WINDOWS_EVENT

		std::move(done)(error, confirmed_v);
	}

	void async_subscribe(const std::string &topic, status_handler_t done) override
	{
		if( m_topics.empty() )
		{
			if( auto error = m_region.lock(true) )
			{
				std::move(done)(error);
				return ;
			}
			detail::mapping_lock lock(m_region);
			m_cursor = latest();
		}
		m_topics.insert(topic);

		if( not m_timer->pending() )
			schedule(m_options.poll_interval);

#ifdef RIWO_MSGBUS_SHM_WINDOWS_EVENT
		else
			arm_notification();
#endif //RIWO_MSGBUS_SHM_WINDOWS_EVENT

		std::move(done)(error_code{});
	}

	void async_unsubscribe(const std::string &topic, status_handler_t done) override
	{
		m_topics.erase(topic);

#ifdef RIWO_MSGBUS_SHM_WINDOWS_EVENT
		if( m_topics.empty() )
			cancel_notification();
#endif //RIWO_MSGBUS_SHM_WINDOWS_EVENT

		std::move(done)(error_code{});
	}

private:
	error_code open()
	{
		if( not valid(m_options) or not bus::valid_domain(m_context.domain) )
			return make_error_code(errc::invalid_configuration);

		m_stride = slot_bytes(m_options.max_payload_bytes);
		auto bytes = sizeof(header) + m_stride * m_options.queue_messages;

		if( auto error = m_region.open(m_context.domain, bytes) )
		{
			report(error);
			return error == errc::invalid_configuration ?
				error : make_error_code(errc::backend_unavailable);
		}
		detail::mapping_lock lock(m_region);

		m_header = reinterpret_cast<header*>(m_region.data());
		shared_counter_t magic(m_header->magic);

		if( magic.load() == 0 )
		{
			m_header->slots = static_cast<uint32_t>(m_options.queue_messages);
			m_header->payload_bytes = static_cast<uint32_t>(m_options.max_payload_bytes);

			shared_counter_t(m_header->latest).store(0);
			magic.store(layout_magic_v);
		}
		if( magic.load() != layout_magic_v or m_header->slots != m_options.queue_messages or
			m_header->payload_bytes != m_options.max_payload_bytes )
			return make_error_code(errc::invalid_configuration);
		return {};
	}

	[[nodiscard]] uint32_t latest() const {
		return shared_counter_t(m_header->latest).load();
	}

	[[nodiscard]] std::byte *slot(uint32_t sequence) const
	{
		const auto index = sequence & (m_options.queue_messages - 1);
		return m_region.data() + sizeof(header) + m_stride * index;
	}

	[[nodiscard]] error_code publish(const message &value, reliability delivery, publish_options options)
	{
		if( delivery != reliability::best_effort )
			return make_error_code(errc::qos_not_supported);

		if( value.bytes().size() > m_options.max_payload_bytes )
			return make_error_code(errc::message_too_large);

		if( value.source.domain != m_context.domain or not bus::valid_topic(value.source.topic) )
			return make_error_code(errc::invalid_message);

		if( auto error = m_region.lock(true) )
			return error;

		detail::mapping_lock lock(m_region);
		if( options.deadline and std::chrono::steady_clock::now() >= *options.deadline )
			return asio::error::timed_out;

		const auto sequence = latest() + uint32_t{1};
		auto *storage = slot(sequence);

		shared_counter_t valid_record (
			*reinterpret_cast<uint32_t*>(storage)
		);
		// An interrupted writer can invalidate an overwritten slot without advancing latest.
		auto u0 = valid_record.exchange(0); RIWO_UNUSED(u0);

		const record prefix {
			.sequence = sequence,
			.topic_bytes = static_cast<uint32_t>(value.source.topic.size()),
			.payload_bytes = static_cast<uint32_t>(value.bytes().size()),
			.id = value.id
		};
		auto *data = storage + alignment_v;
		std::memcpy(data, &prefix, sizeof(prefix));

		data += sizeof(prefix);
		std::memcpy(data, value.source.topic.data(), prefix.topic_bytes);

		if( prefix.payload_bytes )
			std::memcpy(data + prefix.topic_bytes, value.bytes().data(), prefix.payload_bytes);

		valid_record.store(1);
		shared_counter_t(m_header->latest).store(sequence);
		return {};
	}

	[[nodiscard]] error_code read(uint32_t sequence, std::vector<message> &batch)
	{
		auto *storage = slot(sequence);
		if( shared_counter_t(*reinterpret_cast<uint32_t*>(storage)).load() != 1 )
			return make_error_code(errc::queue_full);

		record prefix {};
		std::memcpy(&prefix, storage + alignment_v, sizeof(prefix));

		if( prefix.sequence != sequence )
			return make_error_code(errc::queue_full);

		if( prefix.topic_bytes == 0 or prefix.topic_bytes > max_topic_bytes_v or
			prefix.payload_bytes > m_options.max_payload_bytes )
			return make_error_code(errc::invalid_message);

		const auto *data = storage + alignment_v + sizeof(prefix);
		const std::string_view topic(reinterpret_cast<const char*>(data), prefix.topic_bytes);

		if( not bus::valid_topic(topic) )
			return make_error_code(errc::invalid_message);

		if( m_topics.contains(topic) or m_topics.contains(bus::all_topics_star) or
			m_topics.contains(bus::all_topics_sharp) )
		{
			batch.emplace_back (
				address {
					.domain = m_context.domain,
					.topic = std::string(topic)
				},
				prefix.id,
				std::span(data + prefix.topic_bytes, prefix.payload_bytes)
			);
		}
		return {};
	}

	void schedule(std::chrono::milliseconds delay)
	{
		m_timer->wait(delay, [this]
		{
			if( m_topics.empty() )
				return ;
			schedule(receive() ? std::chrono::milliseconds(0) : m_options.poll_interval);
		});
#ifdef RIWO_MSGBUS_SHM_WINDOWS_EVENT
		if( delay.count() )
			arm_notification();
#endif //RIWO_MSGBUS_SHM_WINDOWS_EVENT
	}

#ifdef RIWO_MSGBUS_SHM_WINDOWS_EVENT
	void arm_notification()
	{
		if( not m_notification or m_waiting or m_topics.empty() )
			return ;

		m_waiting = true;
		m_notification->async_wait([this](error_code error)
		{
			m_waiting = false;
			if( m_closed )
			{
				finish_close();
				return ;
			}
			if( not error )
			{
				// The sequence is authoritative. Polling covers coalesced notifications and older publishers.
				m_region.reset_notification();
				m_timer->wake();
			}
			else if( error == asio::error::operation_aborted )
				arm_notification();
			else
			{
				m_notification.reset();
				report(error);
			}
		});
	}

	void cancel_notification()
	{
		if( not m_waiting )
			return ;

		error_code error;
		if( m_closed )
			error = m_notification->close(error);
		else
			error = m_notification->cancel(error);

		if( error and m_closed )
			m_close_error = error;

		else if( error )
			report(error);
	}
#endif

	void finish_close()
	{
		if( not m_timer_drained )
			return ;

#ifdef RIWO_MSGBUS_SHM_WINDOWS_EVENT
		if( m_waiting )
			return ;

		m_notification.reset();
#endif //RIWO_MSGBUS_SHM_WINDOWS_EVENT

		m_region.close();
		std::exchange(m_closed, {})(m_close_error);
	}

	[[nodiscard]] bool receive()
	{
		if( m_cursor == latest() )
			return false;

		std::vector<message> batch {};
		batch.reserve(receive_batch_v);

		if( auto error = m_region.lock(wait_for_read_lock_v) )
		{
			if( error != errc::queue_full )
				report(error);
			return false;
		}
		bool missed = false;
		bool invalid = false;
		uint32_t end;
		{
			detail::mapping_lock lock(m_region);
			end = latest();

			if( end - m_cursor > m_options.queue_messages )
			{
				m_cursor = end - static_cast<uint32_t>(m_options.queue_messages);
				missed = true;
			}
			size_t bytes = 0;

			for(size_t count=0; m_cursor!=end and count<receive_batch_v and bytes<receive_bytes_v; ++count)
			{
				const auto previous_size = batch.size();
				auto error = read(++m_cursor, batch);

				missed |= error == errc::queue_full;
				invalid |= error == errc::invalid_message;

				if( batch.size() != previous_size )
					bytes += batch.back().bytes().size();
			}
		}
		if( missed )
			report(make_error_code(errc::queue_full));

		if( invalid )
			report(make_error_code(errc::invalid_message));

		for(auto &value : batch)
			(void)m_context.deliver(std::move(value), reliability::best_effort, {});

		return m_cursor != end;
	}

	void report(error_code error) const
	{
		if( m_context.report )
			m_context.report(error, {}, {});
	}

private:
	const config m_options {};
	backend_context m_context {};

	detail::mapping m_region {};
	optional<bus::poll_timer> m_timer {};

#ifdef RIWO_MSGBUS_SHM_WINDOWS_EVENT
	optional<asio::windows::object_handle> m_notification {};
	bool m_waiting = false;
#endif //RIWO_MSGBUS_SHM_WINDOWS_EVENT

	std::set<std::string, std::less<>> m_topics {};
	status_handler_t m_closed {};

	error_code m_close_error {};
	bool m_timer_drained = false;

	header *m_header = nullptr;
	size_t m_stride = 0;
	uint32_t m_cursor = 0;
};

} //namespace

bool available() noexcept
{
	return true;
}

backend_ptr make_backend(config options)
{
	return std::make_unique<shm_backend>(options);
}

} //namespace riwo::msgbus::shm

#else //platforms

namespace riwo::msgbus::shm
{

bool available() noexcept
{
	return false;
}

backend_ptr make_backend(config)
{
	return {};
}

} //namespace riwo::msgbus::shm

#endif //platforms
