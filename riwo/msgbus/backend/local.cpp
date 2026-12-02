// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/msgbus/backend/local.h>

namespace riwo::msgbus::local { namespace
{

class RIWO_DECL_HIDDEN local_backend final : public backend
{
	RIWO_DISABLE_COPY_MOVE(local_backend)

public:
	local_backend() = default;
	~local_backend() override = default;

	void async_start(backend_context context, start_handler_t done) override
	{
		m_context = std::move(context);
		std::move(done)(error_code{}, capabilities {
			.reliable_delivery = true, .max_payload_bytes = {},
			.wildcard_subscriptions = true
		});
	}

	void async_close(status_handler_t done) override {
		std::move(done)(error_code{});
	}

	void async_publish
	(message value, reliability delivery, publish_options options, send_handler_t done) override
	{
		auto accepted = m_context.deliver(std::move(value), delivery, options);

		const auto confirmed = delivery == reliability::reliable ?
			acknowledgement::subscribers_enqueued : acknowledgement::backend_accepted;

		std::move(done)(accepted ? error_code{} : accepted.error(), confirmed);
	}

private:
	backend_context m_context {};
};

} //namespace

backend_ptr make_backend()
{
	return std::make_unique<local_backend>();
}

} //namespace riwo::msgbus::local
