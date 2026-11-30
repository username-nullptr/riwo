// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_BUS_DETAIL_DOMAIN_STATE_H
#define RIWO_BUS_DETAIL_DOMAIN_STATE_H

#include <riwo/bus/backend/interface.h>
#include <riwo/bus/detail/completion.h>

#include <deque>
#include <map>
#include <mutex>
#include <set>

namespace riwo::bus::detail
{

class subscription_handler;
struct queue_group;
struct queue_state;
struct publisher_state;
struct subscription_state;
template<typename... Values> struct request;

class RIWO_DECL_HIDDEN domain_state final : public std::enable_shared_from_this<domain_state>
{
public:
	domain_state(strand, std::string_view, domain_options, backend_factory);

	result<void> set_backend(std::unique_ptr<backend>);
	void open(asio::cancellation_slot, completion<>);
	result<std::shared_ptr<publisher_state>> make_publisher(std::string, publisher_options);
	std::shared_ptr<subscription_state> subscribe(std::string, subscribe_options, subscription_handler);
	void request_close(completion<>);

	void publish(const std::shared_ptr<publisher_state> &, message, publish_options,
		asio::cancellation_slot, completion<publish_receipt>);
	static void request_close(std::shared_ptr<domain_state>, const std::shared_ptr<publisher_state> &, completion<>);
	static void request_close(std::shared_ptr<domain_state>, const std::shared_ptr<subscription_state> &, completion<>);

	const strand serial;

private:
	using topic_operation = asio::any_completion_handler<void()>;

	struct topic_state
	{
		std::set<std::shared_ptr<queue_state>> subscribers;
		std::deque<topic_operation> waiting;
		bool busy = false;
		bool registered = false;
	};

	error_code open_status() const;
	void send(const std::shared_ptr<publisher_state> &, message, publish_options,
		const std::shared_ptr<request<publish_receipt>> &);
	error_code prepare_publish(message &, const std::string &, const publish_options &);
	void open_on_strand(completion<>);
	void finish_start(error_code, capabilities = {});
	void subscribe_on_strand(const std::shared_ptr<subscription_state> &);
	void queue_topic(const std::string &, topic_operation);
	void finish_topic(const std::string &);
	void register_subscription(const std::shared_ptr<subscription_state> &);
	void finish_registration(const std::shared_ptr<subscription_state> &, error_code);
	void remove_registration(const std::string &, completion<>);
	result<void> deliver(message, reliability, publish_options);
	backend_diagnostic reporter();
	message_id next_id();
	template<typename State>
	static void request_endpoint_close(std::shared_ptr<domain_state>, const std::shared_ptr<State> &, completion<>);
	void close_endpoint(const std::shared_ptr<publisher_state> &);
	void close_endpoint(const std::shared_ptr<subscription_state> &);
	void finish_publisher_close(const std::shared_ptr<publisher_state> &);
	void begin_close(completion<>);
	void remember_error(error_code);
	void finish_close();

	const std::string name;
	const std::shared_ptr<queue_group> queues;
	const std::function<void(diagnostic_event)> diagnostic;
	backend_factory factory;
	std::unique_ptr<backend> implementation;
	capabilities supported;
	std::set<std::shared_ptr<publisher_state>> publishers;
	std::set<std::shared_ptr<subscription_state>> subscriptions;
	error_code close_error;
	// Guards configuration, the published startup result, and synchronous publisher binding.
	std::mutex config_mutex;
	bool frozen = false;
	bool starting = false;
	std::optional<error_code> start_error;
	std::vector<completion<>> start_waiters;
	std::map<std::string, topic_state, std::less<>> topics;
	std::array<std::byte, 8> id_prefix{};
	std::uint64_t sequence = 0;
	std::vector<completion<>> close_waiters;
	bool closing = false;
	bool backend_closed = true;
	bool closed = false;
};

} //namespace riwo::bus::detail

#endif //RIWO_BUS_DETAIL_DOMAIN_STATE_H
