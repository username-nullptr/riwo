// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_MSGBUS_DETAIL_DOMAIN_STATE_H
#define RIWO_MSGBUS_DETAIL_DOMAIN_STATE_H

#include <riwo/msgbus/backend/interface.h>
#include <riwo/msgbus/detail/completion.h>
#include <riwo/msgbus/domain.h>
#include <map>
#include <set>

namespace riwo::msgbus::detail
{

struct queue_group;
class queue_state;

struct publisher_state;
struct subscription_state;

template <typename...Values> struct request;

class RIWO_DECL_HIDDEN domain_state final : public std::enable_shared_from_this<domain_state>
{
	using queue_group_ptr = std::shared_ptr<queue_group>;
	using queue_state_ptr = std::shared_ptr<queue_state>;

	using publisher_state_ptr = std::shared_ptr<publisher_state>;
	using subscription_state_ptr = std::shared_ptr<subscription_state>;

	using topic_operation_t = asio::any_completion_handler<void()>;

	struct topic_state
	{
		std::set<queue_state_ptr> subscribers {};
		std::deque<topic_operation_t> waiting {};
		bool registered = false;
		bool busy = false;
	};

public:
	using ptr_t = std::shared_ptr<domain_state>;

	domain_state(strand_t exec, std::string_view dom,
		domain_options options, backend_factory create
	);
	const strand_t serial {};
	domain_reference simple_reference {};
	[[nodiscard]] const std::string &name() const noexcept { return m_name; }

public:
	void open(asio::cancellation_slot slot, completion_t<> done);
	void request_close(completion_t<> done);

	static void request_close(ptr_t owner,
		const publisher_state_ptr &publisher, completion_t<> done
	);
	static void request_close(ptr_t owner,
		const subscription_state_ptr &subscriber, completion_t<> done
	);

public:
	void publish(const publisher_state_ptr &publisher, message value,
		publish_options options, asio::cancellation_slot slot, completion_t<publish_receipt> done
	);
	[[nodiscard]] error_code make_publisher (
		std::string topic, publisher_options options, publisher_state_ptr &result
	);
	[[nodiscard]] subscription_state_ptr subscribe (
		std::string topic, subscribe_options options, message_handler_t handler
	);
	[[nodiscard]] sys_expected<void> set_backend(std::unique_ptr<backend> value);

private:
	[[nodiscard]] error_code open_status() const;
	void open_on_strand(completion_t<> done);

	void begin_close(completion_t<> done);
	void remember_error(error_code error);

	template <typename State>
	static void request_endpoint_close(ptr_t owner,
		const std::shared_ptr<State> &state, completion_t<> done
	);
	void close_endpoint(const publisher_state_ptr &publisher);
	void close_endpoint(const subscription_state_ptr &subscriber);

	void finish_publisher_close(const publisher_state_ptr &publisher);
	void finish_close();

private:
	void send(const publisher_state_ptr &publisher, message value,
		publish_options options, const std::shared_ptr<request<publish_receipt>> &op
	);
	[[nodiscard]] error_code prepare_publish(message &value,
		const std::string &topic, const publish_options &options
	);

	void register_subscription(const subscription_state_ptr &subscriber);
	void remove_registration(const std::string &topic, completion_t<> done);

	void subscribe_on_strand(const subscription_state_ptr &subscriber);
	void queue_topic(const std::string &topic, topic_operation_t action);

private:
	void finish_start(error_code error, const capabilities &value = {});
	void finish_topic(const std::string &topic);
	void finish_registration(const subscription_state_ptr &subscriber, error_code error);

private:
	[[nodiscard]] sys_expected<void> deliver(message value,
		reliability delivery, publish_options options
	);
	[[nodiscard]] backend_diagnostic_t reporter();
	[[nodiscard]] message_id next_id();

private:
	const std::string m_name {};
	const queue_group_ptr m_queues {};

	const std::function<void(diagnostic_event)> m_diagnostic {};
	backend_factory m_factory;

	std::unique_ptr<backend> m_backend {};
	capabilities m_supported;

	std::set<publisher_state_ptr> m_publishers {};
	std::set<subscription_state_ptr> m_subscriptions {};

	// Guards configuration, the published startup result, and synchronous publisher binding.
	std::mutex m_config_mutex;
	error_code m_close_error {};

	bool m_frozen = false;
	bool m_starting = false;

	optional<error_code> m_start_error {};
	std::vector<completion_t<>> m_start_waiters {};

	std::map<std::string, topic_state, std::less<>> m_topics {};
	std::array<std::byte,8> m_id_prefix {};

	uint64_t m_sequence = 0;
	std::vector<completion_t<>> m_close_waiters {};

	bool m_closing = false;
	bool m_backend_closed = true;
	bool m_closed = false;
};

using domain_state_ptr = domain_state::ptr_t;

} //namespace riwo::msgbus::detail


#endif //RIWO_MSGBUS_DETAIL_DOMAIN_STATE_H
