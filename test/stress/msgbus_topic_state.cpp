// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "test.h"

#include <riwo/msgbus.h>
#include "msgbus_udp.h"
#include <riwo/msgbus/topic_state/detail/protocol.h>

#include <array>
#include <future>
#include <mutex>

namespace
{

namespace rb = riwo::msgbus;
namespace ts = rb::topic_state;
using riwo::error_code;
using namespace std::chrono_literals;

ts::value_t value_of(size_t topic, size_t round, size_t writer, size_t bytes = 128)
{
	riwo::test::random_sequence random((uint64_t{topic} << 48) | (uint64_t{round} << 16) | writer);
	std::vector<std::byte> data(bytes);
	for(auto &byte : data)
		byte = static_cast<std::byte>(random.bounded(256));
	return ts::value_t(std::move(data));
}

ts::replica_options replica_options(std::string id)
{
	return {.replica_id = std::move(id), .poll_interval = 100ms,
		.verification_window = 5s, .request_timeout = 4s, .retry_initial = 20ms, .retry_max = 100ms};
}

void wait_until(auto condition)
{
	const auto deadline = ts::clock_t::now() + 10s;
	while( not condition() )
	{
		riwo::test::check(ts::clock_t::now() < deadline, "replicas did not converge before deadline");
		std::this_thread::sleep_for(2ms);
	}
}

void apply(ts::authority &owner, ts::version version, const ts::value_t &value)
{
	owner.report(version, {ts::apply_status::applied, value, {}});
}

void check_applied(const ts::view &view, const ts::binding &binding, ts::version version,
	uint64_t state_seq, const ts::value_t &value)
{
	RIWO_TEST_CHECK(view.confirmed);
	RIWO_TEST_CHECK(view.confirmed->binding == binding and view.confirmed->version() == version);
	RIWO_TEST_CHECK_EQ(view.confirmed->state_seq, state_seq);
	RIWO_TEST_CHECK(view.confirmed->desired == value and view.confirmed->actual == value);
	RIWO_TEST_CHECK(view.confirmed->apply_status == ts::apply_status::applied);
	RIWO_TEST_CHECK(view.confirmed->applied_revision == version.revision);
	RIWO_TEST_CHECK(view.value == value and not view.has_draft and not view.pending_operation);
}

struct snapshot_log
{
	std::mutex mutex;
	riwo::optional<ts::snapshot> last {};
	bool invalid = false;

	void record(const ts::view &view)
	{
		if( not view.confirmed )
			return;

		std::lock_guard lock(mutex);
		const auto &next = *view.confirmed;
		if( last )
		{
			invalid |= last->binding != next.binding or last->state_seq > next.state_seq or
				last->config_revision > next.config_revision or (last->state_seq == next.state_seq and *last != next);
		}
		last = next;
	}

	void check(const ts::snapshot &expected)
	{
		std::lock_guard lock(mutex);
		RIWO_TEST_CHECK(not invalid and last == expected);
	}
};

template <size_t Size>
void converge(const std::array<ts::replica,Size> &replicas, const ts::binding &binding,
	ts::version version, uint64_t state_seq, const ts::value_t &value)
{
	wait_until([&] {
		for(const auto &replica : replicas)
		{
			const auto view = replica.snapshot();
			if( view.sync != ts::sync_status::verified or not view.confirmed or view.confirmed->state_seq < state_seq )
				return false;
		}
		return true;
	});
	for(const auto &replica : replicas)
		check_applied(replica.snapshot(), binding, version, state_seq, value);
}

void concurrent_conflicts()
{
	constexpr size_t topic_count = 4;
	constexpr size_t writers = 16;
	constexpr size_t readers = 16;
	constexpr size_t rounds = RIWO_TOPIC_STATE_CONFLICT_ROUNDS * RIWO_STRESS_SCALE;
	struct topic
	{
		ts::binding binding {};
		ts::authority owner;
		std::array<ts::replica,writers> clients;
		std::array<ts::replica,readers> observers;
		std::array<std::shared_ptr<snapshot_log>,readers> logs;
		ts::value_t expected {};
	};

	asio::thread_pool io(6);
	rb::participant bus(io, "state-stress");
	bus.open();
	const auto open_replica = [&bus](ts::replica &client, const ts::binding &binding, std::string id) {
		auto options = replica_options(std::move(id));
		options.poll_interval = 2s;
		options.retry_initial = 250ms;
		options.retry_max = 750ms;
		client.open(bus.domain(), binding, std::move(options));
	};
	std::array<topic,topic_count> topics;
	for(size_t index = 0; index < topics.size(); ++index)
	{
		auto &entry = topics[index];
		const auto id = std::to_string(index);
		entry.binding = {"device/" + id, "authority-" + id, 100 + index};
		entry.owner.open(bus.domain(), entry.binding);
		for(size_t writer = 0; writer < writers; ++writer)
		{
			auto &client = entry.clients[writer];
			open_replica(client, entry.binding, id + "-writer-" + std::to_string(writer));
			RIWO_TEST_CHECK_EQ(client.refresh().confirmed.value().config_revision, 1);
		}
		for(size_t reader = 0; reader < readers; ++reader)
		{
			auto &observer = entry.observers[reader];
			auto &log = entry.logs[reader];
			log = std::make_shared<snapshot_log>();
			open_replica(observer, entry.binding, id + "-reader-" + std::to_string(reader));
			observer.on_snapshot([log](const ts::view &view) { log->record(view); });
		}
	}

	riwo::test::random_sequence schedule;
	const auto completion = asio::bind_executor(io.get_executor(), riwo::use_future);
	for(size_t round = 1; round <= rounds; ++round)
	{
		std::array<std::array<std::future<ts::commit_result>,writers>,topic_count> requests;
		for(size_t index = 0; index < topics.size(); ++index)
		{
			auto &entry = topics[index];
			const ts::version base {entry.binding.generation, round};
			for(size_t writer = 0; writer < writers; ++writer)
			{
				auto &client = entry.clients[writer];
				RIWO_TEST_CHECK(client.snapshot().confirmed.value().version() == base);
				client.set(value_of(index, round, writer).bytes()).value();
			}
		}
		const auto first_writer = schedule.bounded(writers);
		for(size_t offset = 0; offset < writers; ++offset)
		{
			const auto writer = (first_writer + offset) % writers;
			for(size_t index = 0; index < topics.size(); ++index)
				requests[index][writer] = topics[index].clients[writer].commit(completion);
		}

		std::array<std::future<void>,topic_count> reports;
		for(size_t index = 0; index < topics.size(); ++index)
		{
			auto &entry = topics[index];
			const ts::version next {entry.binding.generation, round + 1};
			size_t winners = 0;
			for(size_t writer = 0; writer < writers; ++writer)
			{
				auto &client = entry.clients[writer];
				const auto result = requests[index][writer].get();
				RIWO_TEST_CHECK_EQ(result.operation, round);
				RIWO_TEST_CHECK(result.snapshot and result.snapshot->version() == next);
				if( result.status == ts::commit_status::committed )
				{
					++winners;
					entry.expected = value_of(index, round, writer);
					RIWO_TEST_CHECK(result.version == next and result.snapshot->desired == entry.expected);
				}
				else
				{
					RIWO_TEST_CHECK(result.status == ts::commit_status::conflict);
					const auto draft = client.snapshot();
					RIWO_TEST_CHECK(draft.has_draft and draft.needs_review and not draft.pending_operation);
					RIWO_TEST_CHECK(draft.value == value_of(index, round, writer));
					client.rollback().value();
				}
			}
			RIWO_TEST_CHECK_EQ(winners, 1);
			reports[index] = entry.owner.report(next, {ts::apply_status::applied, entry.expected, {}}, completion);
		}
		for(auto &report : reports)
			report.get();
	}

	for(auto &entry : topics)
	{
		const ts::version final {entry.binding.generation, rounds + 1};
		converge(entry.clients, entry.binding, final, 1 + 2 * rounds, entry.expected);
		converge(entry.observers, entry.binding, final, 1 + 2 * rounds, entry.expected);
		entry.owner.execute(final, [] { return error_code{}; });
		for(size_t index = 0; index < readers; ++index)
		{
			auto &reader = entry.observers[index];
			const auto expected = reader.snapshot().confirmed.value();
			// A refresh round on this executor drains the earlier snapshot notifications.
			(void)reader.refresh();
			entry.logs[index]->check(expected);
			reader.close();
		}
		for(auto &client : entry.clients)
			client.close();
		entry.owner.close();
	}
	bus.close();
}

class fault_backend final : public rb::backend
{
public:
	enum class mode {normal, reorder, drop_updates, partition};
	std::atomic<mode> link {mode::normal};
	std::atomic_bool drop_next_result {false};
	std::atomic_size_t lost_results {0}, lost_updates {0}, reordered {0};

	void async_start(rb::backend_context context, rb::start_handler_t done) override
	{
		m_context = std::move(context);
		std::move(done)(error_code{}, rb::capabilities{});
	}

	void async_close(rb::status_handler_t done) override
	{
		std::move(done)(error_code{});
	}

	void async_publish(rb::message value, rb::reliability qos, rb::publish_options options,
		rb::send_handler_t done) override
	{
		using ts::detail::message_kind;
		// The V1 envelope uses a four-byte format tag followed by a message kind.
		if( value.bytes().size() <= 4 )
		{
			std::move(done)(rb::make_error_code(rb::errc::invalid_message), rb::acknowledgement{});
			return;
		}
		const auto kind = static_cast<message_kind>(value.bytes()[4]);
		const auto current = link.load();
		if( kind == message_kind::result and (current == mode::partition or drop_next_result.exchange(false)) )
			++lost_results;
		else if( kind == message_kind::changed and (current == mode::partition or current == mode::drop_updates) )
			++lost_updates;
		else if( kind != message_kind::snapshot or current != mode::partition )
		{
			if( kind == message_kind::changed and current == mode::reorder )
			{
				if( not m_held )
					m_held = std::move(value);
				else
				{
					(void)m_context.deliver(std::move(value), qos, options);
					// Deliver the older update after the new one and overflow subscriber queues.
					for(size_t copy = 0; copy < 16; ++copy)
						(void)m_context.deliver(*m_held, qos, options);
					m_held.reset();
					++reordered;
				}
			}
			else
				(void)m_context.deliver(std::move(value), qos, options);
		}
		std::move(done)(error_code{}, rb::acknowledgement::backend_accepted);
	}

private:
	rb::backend_context m_context;
	riwo::optional<rb::message> m_held;
};

void fault_recovery()
{
	constexpr size_t rounds = 24 * RIWO_STRESS_SCALE;
	constexpr size_t peer_count = 32;
	const ts::binding binding {"device/config", "owner", 71};
	const auto initial = value_of(0, 0, 0);
	std::atomic_size_t overflows {0}, protocol_errors {0};
	asio::thread_pool io(4);
	rb::participant bus(io, "fault-stress");
	auto transport = std::make_unique<fault_backend>();
	auto &faults = *transport;
	bus.set_backend(std::move(transport)).value();
	bus.open();
	ts::authority owner;
	const auto owner_store = ts::make_memory_store();
	owner.open(bus.domain(), binding, {.store = owner_store, .initial_value = initial});
	ts::replica writer;
	auto writer_options = replica_options("writer");
	writer_options.store = ts::make_memory_store();
	writer_options.request_timeout = 750ms;
	writer_options.verification_window = 600ms;
	writer.open(bus.domain(), binding, writer_options);
	std::array<ts::replica,peer_count> peers;
	std::array<std::shared_ptr<snapshot_log>,peer_count> logs;
	apply(owner, {binding.generation, 1}, initial);
	(void)writer.refresh();
	for(size_t index = 0; index < peers.size(); ++index)
	{
		auto options = replica_options("peer-" + std::to_string(index));
		options.verification_window = 600ms;
		options.transport.subscription.queue_messages = 4;
		options.transport.on_diagnostic = [&](error_code error) {
			if( error == rb::errc::queue_full )
				++overflows;
			if( error == rb::errc::state_protocol_error )
				++protocol_errors;
		};
		peers[index].open(bus.domain(), binding, options);
		logs[index] = std::make_shared<snapshot_log>();
		peers[index].on_snapshot([log = logs[index]](const ts::view &view) { log->record(view); });
	}
	converge(peers, binding, {binding.generation, 1}, 2, initial);

	const ts::version first_write {binding.generation, 2};
	auto applied = peers.front().wait_applied(first_write, riwo::redirect_time(riwo::use_future, 10s));
	(void)peers.front().refresh();
	RIWO_TEST_CHECK(applied.wait_for(0ms) == std::future_status::timeout);

	faults.link = fault_backend::mode::reorder;
	for(size_t round = 1; round <= rounds; ++round)
	{
		const auto value = value_of(0, round, 0);
		faults.drop_next_result = true;
		writer.set(value.bytes()).value();
		const auto result = writer.commit();
		const ts::version version {binding.generation, round + 1};
		RIWO_TEST_CHECK(result.status == ts::commit_status::committed and result.version == version);
		RIWO_TEST_CHECK_EQ(result.operation, round);
		apply(owner, version, value);
		wait_until([&] { return faults.reordered == round; });
		if( round == 1 )
			check_applied(applied.get(), binding, version, 4, value);
	}
	RIWO_TEST_CHECK_EQ(faults.lost_results.load(), rounds);
	RIWO_TEST_CHECK(overflows > 0);

	// Drop both updates for the last write. Read-only peers must catch up by polling.
	faults.link = fault_backend::mode::drop_updates;
	const auto before_partition = value_of(0, rounds + 1, 0);
	writer.set(before_partition.bytes()).value();
	const auto last = writer.commit();
	RIWO_TEST_CHECK(last.status == ts::commit_status::committed);
	RIWO_TEST_CHECK_EQ(last.version.revision, rounds + 2);
	apply(owner, last.version, before_partition);
	const uint64_t last_seq = 2 + 2 * (rounds + 1);
	converge(peers, binding, last.version, last_seq, before_partition);
	RIWO_TEST_CHECK_EQ(faults.lost_updates.load(), 2);

	faults.link = fault_backend::mode::partition;
	const auto offline_write = value_of(0, rounds + 2, 0);
	writer.set(offline_write.bytes()).value();
	const auto unknown = writer.commit();
	RIWO_TEST_CHECK(unknown.status == ts::commit_status::unknown);
	RIWO_TEST_CHECK_EQ(unknown.operation, rounds + 2);
	RIWO_TEST_CHECK(writer.snapshot().pending_operation == unknown.operation);
	// The writer's timeout does not synchronize with the authority's broadcast.
	wait_until([&] { return faults.lost_updates.load() >= 3; });
	RIWO_TEST_CHECK_EQ(faults.lost_updates.load(), 3);
	wait_until([&] {
		for(const auto &peer : peers)
			if( peer.snapshot().sync != ts::sync_status::unverified )
				return false;
		return true;
	});
	for(const auto &peer : peers)
		check_applied(peer.snapshot(), binding, last.version, last_seq, before_partition);

	writer.close();
	owner.close();
	owner.open(bus.domain(), binding, {.store = owner_store, .initial_value = initial});
	writer.open(bus.domain(), binding, writer_options);
	faults.link = fault_backend::mode::normal;
	const auto resolved = writer.resolve_commit();
	const ts::version final {binding.generation, rounds + 3};
	RIWO_TEST_CHECK(resolved.status == ts::commit_status::committed and resolved.version == final);
	RIWO_TEST_CHECK_EQ(resolved.operation, unknown.operation);
	RIWO_TEST_CHECK(not writer.snapshot().pending_operation);
	apply(owner, final, offline_write);
	// Restart invalidates the old actual state and advances the sequence once.
	converge(peers, binding, final, last_seq + 3, offline_write);
	for(size_t index = 0; index < peers.size(); ++index)
	{
		const auto view = peers[index].refresh();
		logs[index]->check(view.confirmed.value());
		peers[index].close();
	}
	RIWO_TEST_CHECK_EQ(protocol_errors.load(), 0);
	writer.close();
	owner.close();
	bus.close();
}

void udp_fragmented_updates()
{
	constexpr size_t rounds = 16 * RIWO_STRESS_SCALE;
	constexpr size_t topic_count = 4;
	asio::thread_pool io(6);
	asio::ip::udp::socket port(io, asio::ip::udp::v4());
	port.set_option(asio::socket_base::reuse_address(true));
	port.bind({asio::ip::udp::v4(), 0});
	const auto config = riwo::test::local_udp_config({
		.port = port.local_endpoint().port(), .multicast_hops = 0, .datagram_bytes = 512
	});
	rb::participant owner_bus(io, "udp-state-stress"), writers(io, "udp-state-stress"), readers(io, "udp-state-stress");
	for(auto *bus : {&owner_bus, &writers, &readers})
	{
		bus->set_backend(rb::udp::make_backend(config)).value();
		bus->open();
	}

	struct topic
	{
		ts::binding binding {};
		ts::authority owner;
		ts::replica writer;
		std::array<ts::replica,2> observers;
	};
	std::array<topic,topic_count> topics;
	for(size_t index = 0; index < topics.size(); ++index)
	{
		auto &entry = topics[index];
		const auto id = std::to_string(index);
		entry.binding = {"device/" + id, "udp-" + id, 200 + index};
		entry.owner.open(owner_bus.domain(), entry.binding);
		entry.writer.open(writers.domain(), entry.binding, replica_options("writer-" + id));
		RIWO_TEST_CHECK_EQ(entry.writer.refresh().confirmed.value().config_revision, 1);
		for(size_t reader = 0; reader < entry.observers.size(); ++reader)
			entry.observers[reader].open(readers.domain(), entry.binding,
				replica_options("reader-" + id + "-" + std::to_string(reader)));
	}
	size_t resolved_commits = 0;
	for(size_t round = 1; round <= rounds; ++round)
	{
		std::array<std::future<ts::commit_result>,topic_count> commits;
		for(size_t index = 0; index < topics.size(); ++index)
		{
			auto &writer = topics[index].writer;
			writer.set(value_of(index, round, 0, 4096).bytes()).value();
			commits[index] = writer.commit(riwo::use_future);
		}
		for(size_t index = 0; index < topics.size(); ++index)
		{
			auto &entry = topics[index];
			auto result = commits[index].get();
			const ts::version version {entry.binding.generation, round + 1};
			const auto value = value_of(index, round, 0, 4096);
			if( result.status == ts::commit_status::unknown )
			{
				RIWO_TEST_CHECK_EQ(result.operation, round);
				result = entry.writer.resolve_commit();
				++resolved_commits;
			}
			riwo::test::check_equal(static_cast<unsigned>(result.status), static_cast<unsigned>(ts::commit_status::committed),
				entry.binding.topic + " commit status at round " + std::to_string(round), "committed");
			RIWO_TEST_CHECK_EQ(result.operation, round);
			RIWO_TEST_CHECK(result.version == version);
			RIWO_TEST_CHECK(result.snapshot and result.snapshot->desired == value);
			apply(entry.owner, version, value);
		}
	}
	for(size_t index = 0; index < topics.size(); ++index)
	{
		auto &entry = topics[index];
		converge(entry.observers, entry.binding, {entry.binding.generation, rounds + 1},
			1 + 2 * rounds, value_of(index, rounds, 0, 4096));
		for(auto &reader : entry.observers)
			reader.close();
		entry.writer.close();
		entry.owner.close();
	}
	readers.close();
	writers.close();
	owner_bus.close();
	if( resolved_commits > 0 )
		std::cout << "Recovered " << resolved_commits << " unconfirmed UDP commits\n";
}

} //namespace

int main(int argc, const char *const argv[])
{
	return riwo::test::run(argc, argv, {
		{"topic_state concurrent conflicts and convergence", concurrent_conflicts},
		{"topic_state loss reordering and restart recovery", fault_recovery},
		{"topic_state UDP fragmented updates", udp_fragmented_updates}
	});
}
