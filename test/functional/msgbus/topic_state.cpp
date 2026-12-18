// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "fixture.h"
#include <riwo/msgbus/backend/local.h>
#include <riwo/msgbus/backend/udp.h>
#include <algorithm>
#include <atomic>
#include <thread>

namespace riwo::test::msgbus
{
namespace
{

namespace ts = rb::topic_state;

ts::value_t value_of(unsigned char value) {
	const std::array bytes {static_cast<std::byte>(value)};
	return ts::value_t(bytes);
}

ts::replica_options make_replica_options(std::string id, std::shared_ptr<ts::store> store)
{
	return {.store = std::move(store), .replica_id = std::move(id), .transport = {},
		.poll_interval = 20ms, .verification_window = 120ms, .request_timeout = 180ms,
		.retry_initial = 5ms, .retry_max = 20ms};
}

std::shared_ptr<ts::store> file_record(const std::filesystem::path &path)
{
	auto store = ts::make_file_store(path);
	if( not store )
		throw std::runtime_error("open topic state record " + path.filename().string() + " | " + store.error().message());
	return std::move(*store);
}

asio::awaitable<void> eventually(asio::io_context &io, auto predicate)
{
	asio::steady_timer timer(io);
	const auto deadline = ts::clock_t::now() + 2s;
	while( not predicate() and ts::clock_t::now() < deadline )
	{
		timer.expires_after(2ms);
		co_await timer.async_wait(use_awaitable);
	}
	RIWO_TEST_CHECK(predicate());
}

class gated_store final : public ts::store
{
public:
	explicit gated_store(std::shared_ptr<ts::store> storage) : m_storage(std::move(storage)) {}

	sys_expected<optional<record_t>> load() override { return m_storage->load(); }

	sys_expected<void> replace(std::span<const std::byte> record) override
	{
		if( block_next.exchange(false) )
		{
			writing = true;
			if( m_gate.wait_for(5s) != std::future_status::ready )
				return sys_unexpected(error_code(asio::error::timed_out));
		}
		return m_storage->replace(record);
	}

	void release() { m_release.set_value(); }

	std::atomic_bool block_next {false};
	std::atomic_bool writing {false};

private:
	std::shared_ptr<ts::store> m_storage;
	std::promise<void> m_release;
	std::future<void> m_gate = m_release.get_future();
};

asio::awaitable<void> memory_store_case(asio::io_context &io)
{
	rb::participant bus(io, "plant");
	co_await bus.open(use_awaitable);

	// Occupy every storage worker with a custom store. Even a wrapper around
	// an in-memory store can block, so it must stay off the domain strand.
	const auto workers = std::clamp(std::thread::hardware_concurrency(), 2u, 4u);
	std::vector<ts::authority> slow(workers);
	std::vector<std::shared_ptr<gated_store>> gates;
	std::vector<std::future<void>> opening;
	for(size_t i = 0; i < slow.size(); ++i)
	{
		auto gate = std::make_shared<gated_store>(ts::make_memory_store());
		gate->block_next = true;
		gates.push_back(gate);
		opening.push_back(slow[i].open(bus.domain(), {"slow/" + std::to_string(i)},
			{.store = gate}, riwo::use_future));
		co_await eventually(io, [&] { return gate->writing.load(); });
	}

	const ts::binding binding {"memory"};
	auto store = ts::make_memory_store();
	auto owner = co_await bus.authority_state(binding, {.store = store}, use_awaitable);
	auto writer = co_await bus.replica_state(binding, make_replica_options("writer", {}), use_awaitable);
	(void)co_await writer.refresh(use_awaitable);
	writer.set(value_of(42).bytes()).value();
	const auto result = co_await writer.commit(use_awaitable);
	RIWO_TEST_CHECK(result.status == ts::commit_status::committed);
	RIWO_TEST_CHECK(not ts::store::lease::acquire(store));
	co_await writer.close(use_awaitable);
	co_await owner.close(use_awaitable);

	for(auto &gate : gates)
		gate->release();
	for(auto &ready : opening)
	{
		co_await eventually(io, [&] { return ready.wait_for(0ms) == std::future_status::ready; });
		ready.get();
	}
	for(auto &other : slow)
		co_await other.close(use_awaitable);

	co_await owner.open(bus.domain(), binding, {.store = store}, use_awaitable);
	co_await writer.open(bus.domain(), binding, make_replica_options("reader", {}), use_awaitable);
	const auto restored = co_await writer.refresh(use_awaitable);
	RIWO_TEST_CHECK(restored.confirmed);
	RIWO_TEST_CHECK(restored.confirmed->version() == result.version);
	RIWO_TEST_CHECK(restored.confirmed->desired == value_of(42));
	co_await writer.close(use_awaitable);
	co_await owner.close(use_awaitable);

	// A zero-length record is present but invalid. Never silently initialize over it.
	store->replace({}).value();
	auto invalid = co_await bus.authority_state(binding, {.store = store}, as_expected(use_awaitable));
	RIWO_TEST_CHECK(not invalid and invalid.error() == rb::errc::state_protocol_error);
	co_await bus.close(use_awaitable);
}

asio::awaitable<void> storage_io_case(asio::io_context &io, const std::filesystem::path &directory)
{
	const ts::binding binding {"pump/config"};
	const ts::binding replica_binding {binding.topic, ""};
	const ts::binding resolved_binding {binding.topic, "default", 1};
	rb::participant bus(io, "plant");
	bus.set_backend(rb::local::make_backend()).value();
	co_await bus.open(use_awaitable);
	auto replica_store = std::make_shared<gated_store>(file_record(directory / "replica.bin"));
	auto authority_store = std::make_shared<gated_store>(file_record(directory / "authority.bin"));
	auto commit_started = std::make_shared<bool>(false);
	ts::authority_options options {.store = authority_store, .initial_value = value_of(10)};
	options.can_write = [commit_started]([[maybe_unused]] std::string_view replica_id) {
		*commit_started = true;
		return true;
	};
	ts::authority owner;
	co_await owner.open(bus.domain(), binding, std::move(options), use_awaitable);
	ts::replica panel;
	auto replica_options = make_replica_options("panel", replica_store);
	replica_options.request_timeout = 2s;
	co_await panel.open(bus.domain(), replica_binding, std::move(replica_options), use_awaitable);
	const auto initial = (co_await panel.refresh(use_awaitable)).confirmed;
	RIWO_TEST_CHECK(initial and initial->binding == resolved_binding);

	ts::authority successor;
	error_code busy;
	co_await successor.open(bus.domain(), binding, {.store = authority_store}, redirect_error(use_awaitable, busy));
	RIWO_TEST_CHECK(busy == make_system_error_code(std::errc::device_or_resource_busy));

	auto received = std::make_shared<size_t>(0);
	auto reader = co_await bus.subscribe("heartbeat", [received]([[maybe_unused]] const rb::message &message) {
		++*received;
	}, use_awaitable);
	auto writer = bus.publisher("heartbeat").value();

	replica_store->block_next = true;
	panel.set(value_of(20).bytes()).value();
	auto commit = panel.commit(riwo::use_future);
	co_await eventually(io, [&] { return replica_store->writing.load(); });
	(void)co_await writer.publish("writing replica", use_awaitable);
	co_await eventually(io, [&] { return *received == 1; });
	RIWO_TEST_CHECK(not *commit_started);
	RIWO_TEST_CHECK(commit.wait_for(0ms) == std::future_status::timeout);
	replica_store->release();
	co_await eventually(io, [&] { return commit.wait_for(0ms) == std::future_status::ready; });
	const auto result = commit.get();
	RIWO_TEST_CHECK(result.status == ts::commit_status::committed);

	authority_store->block_next = true;
	auto report = owner.report(result.version, {ts::apply_status::applied, value_of(20), {}}, riwo::use_future);
	co_await eventually(io, [&] { return authority_store->writing.load(); });
	auto close_result = std::make_shared<optional<error_code>>();
	owner.close(asio::bind_executor(bus.get_executor(), [close_result](error_code error) { *close_result = error; }));
	(void)co_await writer.publish("writing authority", use_awaitable);
	co_await eventually(io, [&] { return *received == 2; });

	// Another store must be able to load and persist its initial state while
	// the first store is still blocked, even on the very same domain.
	ts::authority independent;
	auto opened = independent.open(bus.domain(), {"other/config"},
		{.store = file_record(directory / "other.bin")}, riwo::use_future);
	co_await eventually(io, [&] { return opened.wait_for(0ms) == std::future_status::ready; });
	opened.get();
	co_await independent.close(use_awaitable);
	RIWO_TEST_CHECK(not *close_result);
	RIWO_TEST_CHECK(report.wait_for(0ms) == std::future_status::timeout);
	authority_store->release();
	co_await eventually(io, [&] { return close_result->has_value(); });
	RIWO_TEST_CHECK(not **close_result);
	co_await eventually(io, [&] { return report.wait_for(0ms) == std::future_status::ready; });
	report.get();

	co_await successor.open(bus.domain(), resolved_binding, {.store = authority_store}, use_awaitable);
	co_await successor.close(use_awaitable);
	co_await panel.close(use_awaitable);
	co_await bus.close(use_awaitable);
}

asio::awaitable<void> coroutine_apply_case(asio::io_context &io)
{
	const ts::binding binding {"pump/config", "pump", 1};
	auto serial = asio::make_strand(asio::any_io_executor(io.get_executor()));
	using executor_t = decltype(serial);
	rb::basic_participant<executor_t> bus(serial, "plant");
	bus.set_backend(rb::local::make_backend()).value();
	co_await bus.open(use_awaitable);

	using callback_t = std::function<riwo::awaitable<ts::apply_report>(ts::version, std::span<const std::byte>)>;
	RIWO_TEST_CHECK(not ts::apply_handler_t(callback_t{}));
	struct apply_progress
	{
		asio::steady_timer gate;
		uint64_t started = 0;
		uint64_t finished = 0;
	};
	auto progress = std::make_shared<apply_progress>(asio::steady_timer(serial));
	ts::authority_options options {.initial_value = value_of(10)};
	options.apply = [progress, serial](const ts::version &version, const std::span<const std::byte> &bytes)
		-> riwo::awaitable<ts::apply_report>
	{
		progress->gate.expires_after(2s);
		progress->started = version.revision;
		error_code error;
		co_await progress->gate.async_wait(redirect_error(use_awaitable, error));
		RIWO_TEST_CHECK(serial.running_in_this_thread());
		RIWO_TEST_CHECK(error == asio::error::operation_aborted);

		progress->finished = version.revision;
		if( version.revision == 2 )
			throw std::runtime_error("device write failed");

		co_return ts::apply_report {ts::apply_status::applied, ts::value_t(bytes), {}};
	};
	ts::basic_authority<executor_t> owner;
	co_await owner.open(bus.domain(), binding, std::move(options), use_awaitable);
	co_await eventually(io, [&] { return progress->started == 1; });

	const ts::version initial {binding.generation, 1};
	auto command = owner.execute(initial, [progress] {
		RIWO_TEST_CHECK(progress->finished == 1);
		return error_code{};
	}, riwo::use_future);
	co_await asio::post(serial, use_awaitable);
	RIWO_TEST_CHECK(command.wait_for(0ms) == std::future_status::timeout);
	progress->gate.cancel();
	co_await eventually(io, [&] { return command.wait_for(0ms) == std::future_status::ready; });
	command.get();

	ts::basic_replica<executor_t> panel;
	co_await panel.open(bus.domain(), binding, make_replica_options("panel", ts::make_memory_store()), use_awaitable);
	const auto applied = co_await panel.wait_applied(initial, riwo::redirect_time(use_awaitable, 1s));
	RIWO_TEST_CHECK(applied.confirmed and applied.confirmed->actual == value_of(10));

	panel.set(value_of(20).bytes()).value();
	const auto rejected_apply = co_await panel.commit(use_awaitable);
	RIWO_TEST_CHECK(rejected_apply.status == ts::commit_status::committed);
	co_await eventually(io, [&] { return progress->started == rejected_apply.version.revision; });
	progress->gate.cancel();
	error_code apply_error;
	const auto failed = co_await panel.wait_applied(rejected_apply.version,
		riwo::redirect_time(redirect_error(use_awaitable, apply_error), 1s));
	RIWO_TEST_CHECK(apply_error == rb::errc::state_apply_failed);
	RIWO_TEST_CHECK(failed.confirmed and failed.confirmed->reason == "Device callback failed");

	panel.set(value_of(30).bytes()).value();
	const auto last = co_await panel.commit(use_awaitable);
	RIWO_TEST_CHECK(last.status == ts::commit_status::committed);
	co_await eventually(io, [&] { return progress->started == last.version.revision; });
	auto closing = owner.close(riwo::use_future);
	co_await asio::post(serial, use_awaitable);
	RIWO_TEST_CHECK(closing.wait_for(0ms) == std::future_status::timeout);
	progress->gate.cancel();
	co_await eventually(io, [&] { return closing.wait_for(0ms) == std::future_status::ready; });
	closing.get();
	RIWO_TEST_CHECK(progress->finished == last.version.revision);
	co_await panel.close(use_awaitable);
	co_await bus.close(use_awaitable);
}

asio::awaitable<void> edit_case(asio::io_context &io)
{
	const ts::binding pump {"pump/config", "pump", 11};
	const ts::binding fan {"fan/config", "fan", 21};
	auto strand = asio::make_strand(io);
	using executor_t = decltype(strand);
	using authority_t = ts::basic_authority<executor_t>;
	using replica_t = ts::basic_replica<executor_t>;
	static_assert(std::same_as<authority_t::executor_type, executor_t>);
	static_assert(std::same_as<replica_t::executor_type, executor_t>);
	static_assert(std::same_as<authority_t::domain_t, rb::basic_domain<executor_t>>);
	static_assert(std::same_as<replica_t::domain_t, rb::basic_domain<executor_t>>);
	static_assert(std::same_as<ts::authority, ts::basic_authority<>>);
	static_assert(std::same_as<ts::replica, ts::basic_replica<>>);
	rb::basic_participant<executor_t> participant(strand, "plant");
	participant.set_backend(rb::local::make_backend()).value();
	co_await participant.open(use_awaitable);
	authority_t pump_owner;
	ts::authority_options pump_options;
	pump_options.initial_value = value_of(10);
	pump_options.can_write = [](std::string_view replica) { return replica != "viewer"; };
	auto opening = pump_owner.open(participant.domain(), pump, pump_options, use_awaitable);
	auto bus = std::move(participant);
	co_await std::move(opening);
	RIWO_TEST_CHECK(pump_owner.get_executor() == strand);
	ts::authority_options fan_options;
	fan_options.apply = [](ts::version, std::span<const std::byte> value)
	{
		return ts::apply_report {ts::apply_status::applied, ts::value_t(value), {}};
	};
	auto open_fan = bus.authority_state(fan, std::move(fan_options), deferred);
	auto fan_owner = co_await std::move(open_fan)(use_awaitable);
	static_assert(std::same_as<decltype(fan_owner), authority_t>);
	RIWO_TEST_CHECK(fan_owner.get_executor() == strand);

	replica_t b, independent, viewer;
	RIWO_TEST_CHECK(not b.get());
	// Four replicas share a strand here. Keep normal request deadlines for
	// this conflict test, reserving short timeouts for lost-reply scenarios.
	auto edit_options = [](std::string id, ts::store_ptr store) {
		ts::replica_options options;
		options.replica_id = std::move(id);
		options.store = std::move(store);
		options.poll_interval = 20ms;
		return options;
	};
	auto ao = edit_options("a", {});
	auto bo = edit_options("b", {});
	auto invalid = co_await bus.replica_state(pump, {}, as_expected(use_awaitable));
	RIWO_TEST_CHECK(not invalid and invalid.error() == rb::errc::invalid_configuration);
	auto a = co_await bus.replica_state(pump, std::move(ao), use_awaitable);
	static_assert(std::same_as<decltype(a), replica_t>);
	RIWO_TEST_CHECK(a.get_executor() == strand);
	co_await b.open(bus.domain(), pump, bo, use_awaitable);
	co_await independent.open(bus.domain(), fan, edit_options("a", ts::make_memory_store()), use_awaitable);
	co_await viewer.open(bus.domain(), pump, edit_options("viewer", ts::make_memory_store()), use_awaitable);
	const auto start = (co_await a.refresh(use_awaitable)).confirmed->version();
	const auto from_b = (co_await b.refresh(use_awaitable)).confirmed->version();
	RIWO_TEST_CHECK(start == from_b);
	const auto fan_head = (co_await independent.refresh(use_awaitable)).confirmed;
	RIWO_TEST_CHECK(fan_head and fan_head->desired.empty());
	const auto empty = independent.get();
	RIWO_TEST_CHECK(empty and empty->bytes().empty() and empty->text().empty());
	(void)co_await independent.wait_applied(fan_head->version(), riwo::redirect_time(use_awaitable, 1s));
	(void)co_await viewer.refresh(use_awaitable);

	std::vector<ts::view> views;
	std::vector<optional<ts::value_t>> values;
	size_t replaced_snapshots = 0;
	size_t replaced_changes = 0;
	a.on_snapshot([&](ts::view) { ++replaced_snapshots; });
	a.on_changed([&](auto, auto) { ++replaced_changes; });
	const auto change = a.wait_changed(riwo::use_future);
	std::array draft_bytes {std::byte{'x'}, std::byte{0}, std::byte{'y'}};
	a.set(draft_bytes).value();
	const auto initial_view = a.snapshot();
	a.on_snapshot([&](ts::view view) { views.push_back(std::move(view)); });
	a.on_changed([&](auto, auto current) { values.push_back(std::move(current)); });
	const auto draft = a.get();
	RIWO_TEST_CHECK(draft == rb::payload(std::string("x\0y", 3)));
	const rb::message message({}, {}, *draft);
	RIWO_TEST_CHECK(message.payload().bytes().data() == draft->bytes().data());
	co_await eventually(io, [&] { return change.wait_for(0ms) == std::future_status::ready and not views.empty(); });
	RIWO_TEST_CHECK(views.front() == initial_view);
	RIWO_TEST_CHECK(replaced_snapshots == 0 and replaced_changes == 0);
	RIWO_TEST_CHECK(values.empty());
	a.rollback().value();
	RIWO_TEST_CHECK(a.get() == value_of(10));
	draft_bytes.front() = std::byte{'z'};
	RIWO_TEST_CHECK_EQ(draft->text(), (std::string_view{"x\0y", 3}));
	RIWO_TEST_CHECK_EQ(message.text(), draft->text());

	co_await eventually(io, [&] { return not values.empty() and views.back().value == value_of(10); });
	RIWO_TEST_CHECK(values.front() == value_of(10));
	const auto snapshot_count = views.size();
	a.set(value_of(11).bytes()).value();
	a.unbind_snapshot();
	co_await eventually(io, [&] { return values.size() == 2; });
	RIWO_TEST_CHECK(values.back() == value_of(11));
	RIWO_TEST_CHECK_EQ(views.size(), snapshot_count);
	a.unbind_changed();
	b.set(value_of(12).bytes()).value();
	independent.set(value_of(5).bytes()).value();
	const auto accepted = co_await a.commit(use_awaitable);
	RIWO_TEST_CHECK(accepted.status == ts::commit_status::committed);
	RIWO_TEST_CHECK_EQ(accepted.version.revision, start.revision + 1);
	const auto independent_write = co_await independent.commit(use_awaitable);
	RIWO_TEST_CHECK(independent_write.status == ts::commit_status::committed);
	RIWO_TEST_CHECK_EQ(independent_write.version.revision, fan_head->config_revision + 1);
	(void)co_await b.refresh(use_awaitable);
	RIWO_TEST_CHECK(b.snapshot().draft_base == start);
	RIWO_TEST_CHECK(b.snapshot().needs_review);
	const auto conflict = co_await b.commit(use_awaitable);
	RIWO_TEST_CHECK(conflict.status == ts::commit_status::conflict);
	RIWO_TEST_CHECK(b.get() == value_of(12));
	const auto base = conflict.snapshot->version();
	b.rebase(value_of(12).bytes(), base).value();
	const auto applied_target = co_await b.commit(use_awaitable);
	RIWO_TEST_CHECK(applied_target.status == ts::commit_status::committed);
	RIWO_TEST_CHECK_EQ(applied_target.version.revision, accepted.version.revision + 1);

	(void)co_await viewer.refresh(use_awaitable);
	viewer.set(value_of(13).bytes()).value();
	const auto rejected = co_await viewer.commit(use_awaitable);
	RIWO_TEST_CHECK(rejected.status == ts::commit_status::rejected);
	RIWO_TEST_CHECK(viewer.snapshot().has_draft);

	error_code version_error;
	int commands = 0;
	bool ran_on_strand = false;
	const auto command = [&] {
		++commands;
		ran_on_strand = strand.running_in_this_thread();
		return error_code{};
	};
	co_await pump_owner.execute(accepted.version, command, redirect_error(use_awaitable, version_error));
	RIWO_TEST_CHECK(version_error == rb::errc::state_version_unavailable);
	co_await pump_owner.execute(applied_target.version, command, redirect_error(use_awaitable, version_error));
	RIWO_TEST_CHECK(version_error == rb::errc::state_version_unavailable);
	co_await pump_owner.report(applied_target.version,
		{ts::apply_status::failed, {}, "cannot apply"}, use_awaitable);
	(void)co_await b.wait_applied(applied_target.version,
		riwo::redirect_time(redirect_error(use_awaitable, version_error), 1s));
	RIWO_TEST_CHECK(version_error == rb::errc::state_apply_failed);
	co_await pump_owner.report(applied_target.version,
		{ts::apply_status::applied, value_of(12), {}}, use_awaitable);
	(void)co_await b.refresh(use_awaitable);
	const auto actual = co_await b.wait_applied(applied_target.version, riwo::redirect_time(use_awaitable, 1s));
	RIWO_TEST_CHECK(actual.confirmed->actual == value_of(12));
	co_await pump_owner.execute(applied_target.version, command, use_awaitable);
	RIWO_TEST_CHECK_EQ(commands, 1);
	RIWO_TEST_CHECK(ran_on_strand);
	co_await viewer.close(use_awaitable);
	co_await independent.close(use_awaitable);
	co_await b.close(use_awaitable);
	co_await a.close(use_awaitable);
	co_await fan_owner.close(use_awaitable);
	co_await pump_owner.close(use_awaitable);
	co_await bus.close(use_awaitable);
}

asio::awaitable<void> move_case(asio::io_context &io)
{
	static_assert(std::movable<ts::authority> and not std::copyable<ts::authority>);
	static_assert(std::movable<ts::replica> and not std::copyable<ts::replica>);

	const ts::binding pump {"pump/config", "pump", 11};
	const ts::binding fan {"fan/config", "fan", 21};
	rb::domain bus(io, "plant");
	bus.set_backend(rb::local::make_backend()).value();
	co_await bus.open(use_awaitable);

	ts::authority authority_target;
	auto open_authority = authority_target.open(bus, pump,
		{.store = ts::make_memory_store(), .initial_value = value_of(10)}, use_awaitable);
	ts::authority authority(std::move(authority_target));
	RIWO_TEST_CHECK(not authority_target.get_executor());
	co_await std::move(open_authority);
	RIWO_TEST_CHECK(authority.get_executor() == bus.get_executor());

	auto old_authority_store = ts::make_memory_store();
	std::weak_ptr<ts::store> old_authority_record = old_authority_store;
	co_await authority_target.open(bus, fan, {.store = std::move(old_authority_store)}, use_awaitable);

	ts::replica replica_target;
	auto open_replica = replica_target.open(bus, pump, make_replica_options("pump-panel", ts::make_memory_store()),
		use_awaitable);
	ts::replica replica(std::move(replica_target));
	RIWO_TEST_CHECK(replica_target.snapshot() == ts::view{});
	co_await std::move(open_replica);
	RIWO_TEST_CHECK(replica.get_executor() == bus.get_executor());
	const auto before = co_await replica.refresh(use_awaitable);
	RIWO_TEST_CHECK(before.value == value_of(10));
	replica.set(value_of(11).bytes()).value();

	auto last_value = std::make_shared<optional<ts::value_t>>();
	replica.on_changed([last_value](auto, auto current) { *last_value = std::move(current); });
	auto changed = replica.wait_changed(riwo::use_future);

	auto old_replica_store = ts::make_memory_store();
	std::weak_ptr<ts::store> old_replica_record = old_replica_store;
	co_await replica_target.open(bus, fan, make_replica_options("fan-panel", std::move(old_replica_store)),
		use_awaitable);

	error_code authority_error, replica_error;
	auto discarded_authority_open = authority_target.open(bus, fan, {.store = ts::make_memory_store()},
		redirect_error(use_awaitable, authority_error));
	auto discarded_replica_open = replica_target.open(bus, fan, make_replica_options("other-panel", ts::make_memory_store()),
		redirect_error(use_awaitable, replica_error));
	authority_target = std::move(authority);
	replica_target = std::move(replica);

	RIWO_TEST_CHECK(not authority.get_executor());
	RIWO_TEST_CHECK(not replica.get_executor());
	RIWO_TEST_CHECK(replica.snapshot() == ts::view{});
	RIWO_TEST_CHECK(replica_target.get() == value_of(11));
	RIWO_TEST_CHECK(replica_target.snapshot().draft_base == before.confirmed->version());
	co_await authority.close(use_awaitable);
	co_await replica.close(use_awaitable);

	co_await std::move(discarded_authority_open);
	co_await std::move(discarded_replica_open);
	RIWO_TEST_CHECK(authority_error == asio::error::operation_aborted);
	RIWO_TEST_CHECK(replica_error == asio::error::operation_aborted);
	co_await eventually(io, [&] { return old_authority_record.expired() and old_replica_record.expired(); });

	replica_target.set(value_of(12).bytes()).value();
	co_await eventually(io, [&] { return changed.wait_for(0ms) == std::future_status::ready; });
	RIWO_TEST_CHECK(changed.get().value == value_of(12));
	RIWO_TEST_CHECK(*last_value == value_of(12));
	const auto write = co_await replica_target.commit(use_awaitable);
	RIWO_TEST_CHECK(write.status == ts::commit_status::committed);
	RIWO_TEST_CHECK(write.snapshot->desired == value_of(12));
	auto unbound_change = replica_target.wait_changed(riwo::use_future);
	replica_target.set(value_of(13).bytes()).value();
	replica_target.unbind_changed();
	co_await eventually(io, [&] { return unbound_change.wait_for(0ms) == std::future_status::ready; });
	RIWO_TEST_CHECK(unbound_change.get().value == value_of(13));
	RIWO_TEST_CHECK(*last_value == value_of(12));

	co_await replica_target.close(use_awaitable);
	co_await authority_target.close(use_awaitable);
	co_await bus.close(use_awaitable);
}

asio::awaitable<void> callback_case(asio::io_context &io)
{
	struct observations
	{
		explicit observations(asio::io_context &io) : changed_gate(io), snapshot_gate(io) {}

		asio::steady_timer changed_gate;
		asio::steady_timer snapshot_gate;
		std::vector<ts::value_t> changes;
		std::vector<ts::value_t> snapshots;
		std::vector<ts::value_t> replacement_snapshots;
		std::vector<error_code> diagnostics;
		optional<std::pair<ts::value_t, ts::value_t>> suspended_change;
		bool snapshot_waiting = false;
		bool replacement_waiting = false;
		bool on_strand = false;
	};
	auto observed = std::make_shared<observations>(io);
	auto strand = asio::make_strand(io);
	rb::basic_participant<decltype(strand)> bus(strand, "plant");
	bus.set_backend(rb::local::make_backend()).value();
	co_await bus.open(use_awaitable);
	const ts::binding pump {"pump/config", "pump", 11};
	ts::basic_authority<decltype(strand)> owner;
	co_await owner.open(bus.domain(), pump,
		{.store = ts::make_memory_store(), .initial_value = value_of(10)}, use_awaitable);
	ts::basic_replica<decltype(strand)> replica;
	auto options = make_replica_options("panel", ts::make_memory_store());
	options.poll_interval = options.verification_window = 10s;
	options.transport.on_diagnostic = [observed](error_code error) { observed->diagnostics.push_back(error); };
	co_await replica.open(bus.domain(), pump, std::move(options), use_awaitable);
	(void)co_await replica.refresh(use_awaitable);

	replica.on_changed([observed, strand](const auto &previous, const auto &current) -> riwo::awaitable<int>
	{
		observed->changes.push_back(current.value());
		if( current == value_of(11) )
		{
			observed->changed_gate.expires_after(3s);
			error_code error;
			co_await observed->changed_gate.async_wait(redirect_error(use_awaitable, error));
			observed->on_strand = strand.running_in_this_thread();
			observed->suspended_change.emplace(previous.value(), current.value());
			throw std::runtime_error("value callback failed after suspension");
		}
		co_return 0;
	});
	replica.on_snapshot([observed](const ts::view &view) -> riwo::awaitable<void>
	{
		if( view.value == value_of(13) )
		{
			observed->snapshot_waiting = true;
			observed->snapshot_gate.expires_after(3s);
			error_code error;
			co_await observed->snapshot_gate.async_wait(redirect_error(use_awaitable, error));
		}
		observed->snapshots.push_back(view.value.value());
	});
	replica.set(value_of(11).bytes()).value();
	replica.set(value_of(12).bytes()).value();
	co_await eventually(io, [&] { return observed->snapshots.size() >= 3; });
	RIWO_TEST_CHECK(observed->snapshots == (std::vector{value_of(10), value_of(11), value_of(12)}));
	RIWO_TEST_CHECK(observed->changes == (std::vector{value_of(11)}));
	observed->changed_gate.cancel();
	co_await eventually(io, [&] { return observed->changes.size() >= 2; });
	RIWO_TEST_CHECK(observed->changes == (std::vector{value_of(11), value_of(12)}));
	RIWO_TEST_CHECK(observed->on_strand and observed->suspended_change == (std::pair{value_of(10), value_of(11)}));
	RIWO_TEST_CHECK(observed->diagnostics == (std::vector<error_code>{rb::errc::callback_failed}));

	replica.set(value_of(13).bytes()).value();
	co_await eventually(io, [&] { return observed->snapshot_waiting; });
	replica.set(value_of(14).bytes()).value();
	co_await eventually(io, [&] { return observed->changes.back() == value_of(14); });
	replica.on_snapshot([observed](ts::view view) -> riwo::awaitable<void>
	{
		observed->replacement_waiting = true;
		observed->snapshot_gate.expires_after(3s);
		error_code error;
		co_await observed->snapshot_gate.async_wait(redirect_error(use_awaitable, error));
		observed->replacement_snapshots.push_back(view.value.value());
	});
	observed->snapshot_gate.cancel();
	co_await eventually(io, [&] { return observed->replacement_waiting; });
	RIWO_TEST_CHECK(observed->snapshots == (std::vector{value_of(10), value_of(11), value_of(12), value_of(13)}));

	replica.set(value_of(15).bytes()).value();
	co_await eventually(io, [&] { return observed->changes.back() == value_of(15); });
	auto closing = replica.close(riwo::use_future);
	co_await eventually(io, [&] { return not replica.set(value_of(15).bytes()); });
	RIWO_TEST_CHECK(closing.wait_for(0ms) == std::future_status::timeout);
	observed->snapshot_gate.cancel();
	co_await eventually(io, [&] { return closing.wait_for(0ms) == std::future_status::ready; });
	closing.get();
	RIWO_TEST_CHECK(observed->replacement_snapshots == (std::vector{value_of(14)}));
	co_await owner.close(use_awaitable);
	co_await bus.close(use_awaitable);
}

struct faults
{
	bool drop_commit_result = false;
	bool drop_update = false;
	bool hold_update = false;
	bool drop_snapshots = false;
	optional<rb::message> delayed_snapshot;
	optional<rb::message> held;
	size_t commits = 0;
};

class state_fault_backend final : public rb::backend
{
public:
	explicit state_fault_backend(faults &fault) : m_fault(fault) {}

	void async_start(rb::backend_context context, rb::start_handler_t done) override
	{
		m_context = std::move(context);
		std::move(done)(error_code{}, rb::capabilities{});
	}

	void async_close(rb::status_handler_t done) override {
		std::move(done)(error_code{});
	}

	void async_publish(rb::message value, rb::reliability qos, rb::publish_options options,
		rb::send_handler_t done) override
	{
		const auto bytes = value.bytes();
		// The V1 envelope uses a four-byte format tag before the kind byte.
		if( bytes.size() > 4 and bytes[4] == std::byte{3} )
			++m_fault.commits;
		const bool update = value.source.topic.starts_with("state/update/");
		const bool snapshot = bytes.size() > 4 and bytes[4] == std::byte{2};
		const bool commit_result = value.source.topic.starts_with("state/reply/") and
			bytes.size() > 4 and bytes[4] == std::byte{4};
		if( snapshot and m_fault.drop_snapshots )
		{
			if( not m_fault.delayed_snapshot )
				m_fault.delayed_snapshot = std::move(value);
		}
		else if( update and std::exchange(m_fault.hold_update, false) )
			m_fault.held = std::move(value);
		else if( not (update and m_fault.drop_update) and not (commit_result and m_fault.drop_commit_result) )
		{
			if( snapshot and m_fault.delayed_snapshot )
			{
				(void)m_context.deliver(std::move(*m_fault.delayed_snapshot), qos, {});
				m_fault.delayed_snapshot.reset();
			}
			(void)m_context.deliver(std::move(value), qos, options);
			if( update and m_fault.held )
			{
				(void)m_context.deliver(std::move(*m_fault.held), qos, {});
				m_fault.held.reset();
			}
		}
		std::move(done)(error_code{}, rb::acknowledgement::backend_accepted);
	}

private:
	faults &m_fault;
	rb::backend_context m_context;
};

asio::awaitable<void> refresh_retry_case(asio::io_context &io)
{
	const ts::binding binding {"pump/config", "default", 31};
	faults fault;
	fault.drop_update = true;
	rb::participant bus(io, "plant");
	bus.set_backend(std::make_unique<state_fault_backend>(fault)).value();
	co_await bus.open(use_awaitable);
	ts::authority owner;
	ts::authority_options options;
	options.store = ts::make_memory_store();
	options.initial_value = value_of(20);
	co_await owner.open(bus.domain(), binding, std::move(options), use_awaitable);
	ts::replica peer;
	auto config = make_replica_options("reader", ts::make_memory_store());
	config.request_timeout = 600ms;
	co_await peer.open(bus.domain(), binding, config, use_awaitable);
	(void)co_await peer.refresh(use_awaitable);
	fault.drop_snapshots = true;
	auto pending = peer.refresh(riwo::use_future);
	co_await eventually(io, [&] { return fault.delayed_snapshot.has_value(); });
	co_await owner.report({binding.generation, 1}, {ts::apply_status::applied, value_of(20), {}}, use_awaitable);
	asio::steady_timer partition(io, config.verification_window + 50ms);
	co_await partition.async_wait(use_awaitable);
	fault.drop_snapshots = false;
	co_await eventually(io, [&] { return pending.wait_for(0ms) == std::future_status::ready; });
	const auto refreshed = pending.get();
	RIWO_TEST_CHECK(refreshed.sync == ts::sync_status::verified);
	RIWO_TEST_CHECK(refreshed.confirmed and refreshed.confirmed->actual == value_of(20));
	fault.drop_snapshots = true;
	error_code error;
	(void)co_await peer.refresh(redirect_error(use_awaitable, error));
	RIWO_TEST_CHECK(error == asio::error::timed_out);
	RIWO_TEST_CHECK(peer.snapshot().sync == ts::sync_status::unverified);
	co_await peer.close(use_awaitable);
	co_await owner.close(use_awaitable);
	co_await bus.close(use_awaitable);
}

asio::awaitable<void> receipt_case(asio::io_context &io)
{
	// A V1 authority with one committed receipt for replica "old". Both
	// the snapshot and the edit store 'x' in full.
	static constexpr char legacy[] =
		"RMA\1\0\0\0\5plant\0\0\0\4pump\0\0\0\7default\0\0\0\0\0\0\0\1"
		"\0\0\0\0\0\0\0\2\0\0\0\0\0\0\0\2\0\0\0\1x"
		"\0\0\0\0\0\0\0\0\0\0\0\0\0\0"
		"\0\0\0\1\0\0\0\3old\0\0\0\0\0\0\0\1\0\0\0\0\0\0\0\1"
		"\0\0\0\1x\1\0\0\0\0\0\0\0\2\0\0\0\0";
	const ts::binding binding {"pump"};
	auto store = ts::make_memory_store();
	store->replace(std::as_bytes(std::span(legacy).first(sizeof(legacy) - 1))).value();
	auto outbox = ts::make_memory_store();
	faults fault;
	rb::participant bus(io, "plant");
	bus.set_backend(std::make_unique<state_fault_backend>(fault)).value();
	co_await bus.open(use_awaitable);
	auto owner = co_await bus.authority_state(binding, {.store = store}, use_awaitable);
	auto a = co_await bus.replica_state(binding, make_replica_options("a", outbox), use_awaitable);
	const auto initial = co_await a.refresh(use_awaitable);
	RIWO_TEST_CHECK(initial.confirmed->desired.text() == "x");
	RIWO_TEST_CHECK_EQ(initial.confirmed->config_revision, 2);

	// Lose A's reply, then change separate blocks, including the short tail.
	std::string data(4099, 'a');
	fault.drop_commit_result = true;
	a.set(std::as_bytes(std::span(data))).value();
	const auto lost = co_await a.commit(use_awaitable);
	RIWO_TEST_CHECK(lost.status == ts::commit_status::unknown);
	co_await a.close(use_awaitable);
	fault.drop_commit_result = false;
	auto b = co_await bus.replica_state(binding, make_replica_options("b", {}), use_awaitable);
	const auto previous = co_await b.refresh(use_awaitable);
	RIWO_TEST_CHECK(previous.confirmed->desired.text() == data);
	data.front() = data[2048] = data.back() = 'b';
	b.set(std::as_bytes(std::span(data))).value();
	const auto updated = co_await b.commit(use_awaitable);
	RIWO_TEST_CHECK(updated.status == ts::commit_status::committed);
	RIWO_TEST_CHECK_EQ(updated.version.revision, 4);
	co_await b.close(use_awaitable);
	co_await owner.close(use_awaitable);

	// The head, the old literal, A's delta and B's reference fit together.
	const auto saved = store->load().value().value();
	RIWO_TEST_CHECK(saved.size() < data.size() + 1024);
	RIWO_TEST_CHECK(saved.at(3) == std::byte{2});
	co_await owner.open(bus.domain(), binding, {.store = store}, use_awaitable);

	// RMC1 pending records end with the edit bytes and a no-result flag.
	// Reusing the operation number with one changed byte must still fail.
	auto pending = outbox->load().value().value();
	pending.at(pending.size() - 2) ^= std::byte{1};
	outbox->replace(pending).value();
	co_await a.open(bus.domain(), binding, make_replica_options("a", outbox), use_awaitable);
	const auto mismatch = co_await a.resolve_commit(use_awaitable);
	RIWO_TEST_CHECK(mismatch.status == ts::commit_status::operation_mismatch);
	co_await a.close(use_awaitable);
	pending.at(pending.size() - 2) ^= std::byte{1};
	outbox->replace(pending).value();
	co_await a.open(bus.domain(), binding, make_replica_options("a", outbox), use_awaitable);
	const auto replay = co_await a.resolve_commit(use_awaitable);
	RIWO_TEST_CHECK(replay.status == ts::commit_status::committed);
	RIWO_TEST_CHECK_EQ(replay.version.revision, 3);
	RIWO_TEST_CHECK_EQ(replay.snapshot->config_revision, 4);
	RIWO_TEST_CHECK(replay.snapshot->desired.text() == data);
	co_await a.close(use_awaitable);
	co_await owner.close(use_awaitable);

	// RMA2 marks A's three replacement blocks with 0x80000003.
	constexpr std::array marker {std::byte{0x80}, std::byte{}, std::byte{}, std::byte{3}};
	const auto delta = std::ranges::search(saved, marker);
	RIWO_TEST_CHECK(not delta.empty());
	const auto first = static_cast<size_t>(delta.end() - saved.begin());
	auto damaged = saved;
	damaged.at(first) = std::byte{0xff}; // Outside the desired value.
	store->replace(damaged).value();
	auto invalid = co_await bus.authority_state(binding, {.store = store}, as_expected(use_awaitable));
	RIWO_TEST_CHECK(not invalid and invalid.error() == rb::errc::state_protocol_error);

	damaged = saved;
	damaged.at(first + 2 + 256 + 1) = std::byte{}; // Repeat index zero.
	store->replace(damaged).value();
	auto duplicate = co_await bus.authority_state(binding, {.store = store}, as_expected(use_awaitable));
	RIWO_TEST_CHECK(not duplicate and duplicate.error() == rb::errc::state_protocol_error);
	co_await bus.close(use_awaitable);
}

asio::awaitable<void> recovery_case(asio::io_context &io, const std::filesystem::path &directory)
{
	auto authority_path = directory / "authority";
	auto client_path = directory / "replica";
	const ts::binding binding {"pump/config", "default", 31};
	faults fault;
	rb::participant bus(io, "plant");
	bus.set_backend(std::make_unique<state_fault_backend>(fault)).value();
	co_await bus.open(use_awaitable);
	ts::authority authority;
	ts::authority_options authority_options;
	authority_options.store = file_record(authority_path);
	RIWO_TEST_CHECK(not ts::make_file_store(authority_path));
	authority_options.initial_value = value_of(20);
	co_await authority.open(bus.domain(), binding, std::move(authority_options), use_awaitable);
	ts::replica sender, peer;
	co_await sender.open(bus.domain(), binding,
		make_replica_options("sender", file_record(client_path)), use_awaitable);
	co_await peer.open(bus.domain(), binding, make_replica_options("peer", ts::make_memory_store()), use_awaitable);
	const auto initial = (co_await sender.refresh(use_awaitable)).confirmed->version();
	(void)co_await peer.refresh(use_awaitable);
	fault.drop_commit_result = true;
	fault.drop_update = true;
	sender.set(value_of(21).bytes()).value();
	auto pending = sender.commit(riwo::use_future);
	co_await eventually(io, [&] { return fault.commits > 0; });
	sender.set(value_of(22).bytes()).value();
	co_await eventually(io, [&] { return pending.wait_for(0ms) == std::future_status::ready; });
	const auto timed = pending.get();
	RIWO_TEST_CHECK(timed.status == ts::commit_status::unknown);
	RIWO_TEST_CHECK(sender.get() == value_of(22));
	RIWO_TEST_CHECK(sender.snapshot().pending_operation == timed.operation);

	co_await eventually(io, [&] { return peer.get() == value_of(21); });
	const auto first_write = (co_await peer.refresh(use_awaitable)).confirmed->version();
	RIWO_TEST_CHECK_EQ(first_write.revision, initial.revision + 1);
	co_await authority.report(first_write, {ts::apply_status::applied, value_of(21), {}}, use_awaitable);
	co_await sender.close(use_awaitable);
	co_await authority.close(use_awaitable);

	bool allow_sender = false;
	auto restarted_store = std::make_shared<gated_store>(file_record(authority_path));
	ts::authority_options restart_options;
	restart_options.store = restarted_store;
	restart_options.can_write = [&allow_sender](std::string_view) { return allow_sender; };
	co_await authority.open(bus.domain(), binding, std::move(restart_options), use_awaitable);
	fault.drop_commit_result = false;
	auto restarted_options = make_replica_options("sender", file_record(client_path));
	restarted_options.request_timeout = 2s;
	co_await sender.open(bus.domain(), binding, std::move(restarted_options), use_awaitable);
	const auto settled = co_await sender.resolve_commit(use_awaitable);
	RIWO_TEST_CHECK(settled.status == ts::commit_status::committed);
	RIWO_TEST_CHECK_EQ(settled.operation, timed.operation);
	RIWO_TEST_CHECK(settled.version == first_write);
	RIWO_TEST_CHECK(settled.snapshot->apply_status == ts::apply_status::unknown);
	allow_sender = true;
	error_code error;
	co_await authority.execute(first_write, [] { return error_code{}; }, redirect_error(use_awaitable, error));
	RIWO_TEST_CHECK(error == rb::errc::state_version_unavailable);
	(void)co_await sender.refresh(use_awaitable);

	fault.drop_update = false;
	fault.hold_update = true;
	fault.drop_commit_result = true;
	sender.set(value_of(30).bytes()).value();
	auto next = sender.commit(riwo::use_future);
	co_await eventually(io, [&] { return fault.held.has_value(); });
	sender.set(value_of(31).bytes()).value();
	fault.drop_commit_result = false;
	co_await eventually(io, [&] { return next.wait_for(0ms) == std::future_status::ready; });
	const auto after_edit = next.get();
	RIWO_TEST_CHECK(after_edit.status == ts::commit_status::committed);
	RIWO_TEST_CHECK(sender.get() == value_of(31));
	RIWO_TEST_CHECK(sender.snapshot().draft_base == after_edit.version);

	// A durable write can outlast the short timeout used to simulate lost replies.
	restarted_store->block_next = true;
	auto latest = sender.commit(riwo::use_future);
	co_await eventually(io, [&] { return restarted_store->writing.load(); });
	asio::steady_timer storage_delay(io, 250ms);
	co_await storage_delay.async_wait(use_awaitable);
	restarted_store->release();
	co_await eventually(io, [&] { return latest.wait_for(0ms) == std::future_status::ready; });
	RIWO_TEST_CHECK_EQ(static_cast<unsigned>(latest.get().status), static_cast<unsigned>(ts::commit_status::committed));
	co_await eventually(io, [&] { return not fault.held and peer.get() == value_of(31); });
	RIWO_TEST_CHECK_EQ(peer.snapshot().confirmed->config_revision, first_write.revision + 2);

	asio::cancellation_signal cancel_commit;
	fault.drop_commit_result = true;
	const auto previous_sends = fault.commits;
	sender.set(value_of(32).bytes()).value();
	auto interrupted = sender.commit(asio::bind_cancellation_slot(cancel_commit.slot(), riwo::use_future));
	co_await eventually(io, [&] { return fault.commits > previous_sends and peer.get() == value_of(32); });
	cancel_commit.emit(asio::cancellation_type::terminal);
	co_await eventually(io, [&] { return interrupted.wait_for(0ms) == std::future_status::ready; });
	const auto unknown = interrupted.get();
	RIWO_TEST_CHECK(unknown.status == ts::commit_status::unknown);
	co_await authority.close(use_awaitable);
	restarted_store.reset();

	auto migrated_binding = binding;
	++migrated_binding.generation;
	ts::authority_options migrate_options;
	migrate_options.store = file_record(authority_path);
	migrate_options.restore_from = ts::binding {binding.topic, "", binding.generation};
	co_await authority.open(bus.domain(), migrated_binding, std::move(migrate_options), use_awaitable);
	fault.drop_commit_result = false;
	const auto replaced = co_await sender.resolve_commit(use_awaitable);
	RIWO_TEST_CHECK(replaced.status == ts::commit_status::generation_mismatch);
	RIWO_TEST_CHECK(sender.snapshot().pending_operation == unknown.operation);
	ts::replica migrated;
	co_await migrated.open(bus.domain(), migrated_binding, make_replica_options("sender", ts::make_memory_store()),
		use_awaitable);
	const auto recovered = (co_await migrated.refresh(use_awaitable)).confirmed;
	RIWO_TEST_CHECK(recovered->desired == value_of(32));
	RIWO_TEST_CHECK_EQ(recovered->state_seq, 1);
	co_await authority.execute(first_write, [] { return error_code{}; }, redirect_error(use_awaitable, error));
	RIWO_TEST_CHECK(error == rb::errc::state_generation_mismatch);
	co_await migrated.close(use_awaitable);
	co_await sender.close(use_awaitable);
	co_await peer.close(use_awaitable);
	co_await authority.close(use_awaitable);
	co_await bus.close(use_awaitable);
}

asio::awaitable<void> udp_state_case(asio::io_context &io)
{
	asio::ip::udp::socket port(io, asio::ip::udp::v4());
	port.set_option(asio::socket_base::reuse_address(true));
	port.bind({asio::ip::udp::v4(), 0});
	rb::udp::config udp;
	udp.port = port.local_endpoint().port();
	udp.datagram_bytes = 256;
	rb::basic_participant<asio::io_context::executor_type> owner_bus(io, "plant");
	rb::participant client_bus(io, "plant");
	owner_bus.set_backend(rb::udp::make_backend(udp)).value();
	client_bus.set_backend(rb::udp::make_backend(udp)).value();
	co_await owner_bus.open(use_awaitable);
	co_await client_bus.open(use_awaitable);
	const ts::binding binding {"device/config", "device", 51};
	ts::basic_authority<asio::io_context::executor_type> owner;
	ts::authority_options opts;
	opts.store = ts::make_memory_store();
	opts.initial_value = value_of(3);
	co_await owner.open(owner_bus.domain(), binding, opts, use_awaitable);
	ts::replica replica;
	auto config = make_replica_options("panel", ts::make_memory_store());
	config.request_timeout = 2s;
	config.verification_window = 2s;
	co_await replica.open(client_bus.domain(), binding, config, use_awaitable);
	auto snapshot = co_await replica.refresh(use_awaitable);
	RIWO_TEST_CHECK(snapshot.value == value_of(3));
	const ts::value_t payload(std::vector(1024, std::byte{0x77}));
	replica.set(payload.bytes()).value();
	const auto result = co_await replica.commit(use_awaitable);
	RIWO_TEST_CHECK(result.status == ts::commit_status::committed);
	RIWO_TEST_CHECK(result.snapshot->desired == payload);
	co_await owner.report(result.version, {ts::apply_status::applied, payload, {}}, use_awaitable);
	const auto actual = co_await replica.wait_applied(result.version, riwo::redirect_time(use_awaitable, 2s));
	RIWO_TEST_CHECK(actual.confirmed->actual == payload);
	co_await replica.close(use_awaitable);
	co_await owner.close(use_awaitable);
	co_await client_bus.close(use_awaitable);
	co_await owner_bus.close(use_awaitable);
}

} //namespace

void topic_state_edits()
{
	asio::io_context io;
	run(io, edit_case(io));
}

void topic_state_moves()
{
	asio::io_context io;
	run(io, move_case(io));
}

void topic_state_callbacks()
{
	asio::io_context io;
	run(io, callback_case(io));
}

void topic_state_coroutine_apply()
{
	asio::io_context io;
	run(io, coroutine_apply_case(io));
}

void topic_state_refresh_retry()
{
	asio::io_context io;
	run(io, refresh_retry_case(io));
}

void topic_state_recovery()
{
	asio::io_context io;
	temporary_directory directory;
	run(io, recovery_case(io, directory.path()));
}

void topic_state_receipts()
{
	asio::io_context io;
	run(io, receipt_case(io));
}

void topic_state_memory_store()
{
	asio::io_context io;
	run(io, memory_store_case(io));
}

void topic_state_storage_io()
{
	asio::io_context io;
	temporary_directory directory;
	run(io, storage_io_case(io, directory.path()));
}

void topic_state_udp()
{
	asio::io_context io;
	run(io, udp_state_case(io));
}

} //namespace riwo::test::msgbus
