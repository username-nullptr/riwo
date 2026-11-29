// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/bus/backend/local.h>

namespace riwo::bus::local
{
namespace
{

class local_backend final : public backend
{
public:
	void async_start(backend_context context, start_handler done) override
	{
		m_context = std::move(context);
		std::move(done)(error_code{}, capabilities{
			.reliable_delivery = true, .max_payload_bytes = {}, .wildcard_subscriptions = true});
	}

	void async_publish(message value, reliability delivery, publish_options options, send_handler done) override
	{
		auto accepted = m_context.deliver(std::move(value), delivery, options);
		const auto confirmed = delivery == reliability::reliable
			? acknowledgement::subscribers_enqueued : acknowledgement::backend_accepted;
		std::move(done)(accepted ? error_code{} : accepted.error(), confirmed);
	}

	void async_close(status_handler done) override
	{
		std::move(done)(error_code{});
	}

private:
	backend_context m_context;
};

} //namespace

std::unique_ptr<backend> make_backend()
{
	return std::make_unique<local_backend>();
}

} //namespace riwo::bus::local
