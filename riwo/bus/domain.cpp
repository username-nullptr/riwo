// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/bus/domain.h>
#include <riwo/bus/message_handler.h>
#include <riwo/bus/backend/local.h>
#include <riwo/core/cxx/exception.h>

#include "detail/address.h"
#include "detail/domain_state.h"

namespace riwo::bus
{
namespace
{

struct default_configuration
{
	std::mutex mutex;
	std::string domain_name = "default";
	std::shared_ptr<const backend_factory> factory = std::make_shared<const backend_factory>(local::make_backend);
};

default_configuration &defaults()
{
	static default_configuration configuration;
	return configuration;
}

} //namespace

sys_expected<void> set_default_backend(backend_factory factory)
{
	if( not factory )
		return sys_unexpected(make_error_code(errc::invalid_configuration));
	auto value = std::make_shared<const backend_factory>(std::move(factory));
	auto &configuration = defaults();
	std::lock_guard lock(configuration.mutex);
	configuration.factory.swap(value);
	return {};
}

void set_default_domain(std::string_view name)
{
	if( not detail::valid_domain(name) )
		invalid_argument::loc_throw("Invalid default bus domain name");

	auto &configuration = defaults();
	std::lock_guard lock(configuration.mutex);
	configuration.domain_name.assign(name);
}

std::string default_domain()
{
	auto &configuration = defaults();
	std::lock_guard lock(configuration.mutex);
	return configuration.domain_name;
}

namespace detail
{

sys_expected<std::shared_ptr<domain_state>> make_domain_state(strand executor, std::string_view name, domain_options options)
{
	if( not executor.get_inner_executor() or not valid_domain(name) )
		return sys_unexpected(make_error_code(errc::invalid_configuration));
	std::shared_ptr<const backend_factory> factory;
	{
		auto &configuration = defaults();
		std::lock_guard lock(configuration.mutex);
		factory = configuration.factory;
	}
	return std::make_shared<domain_state>(std::move(executor), name, std::move(options), *factory);
}

const strand &get_strand(const domain_state &state) noexcept
{
	return state.serial;
}

sys_expected<void> set_domain_backend(domain_state &state, std::unique_ptr<backend> value)
{
	return state.set_backend(std::move(value));
}

void open_domain(domain_state &state, asio::cancellation_slot slot, completion<> done)
{
	state.open(slot, std::move(done));
}

void request_close(domain_state &state, completion<> done)
{
	state.request_close(std::move(done));
}

sys_expected<publisher_ptr> make_domain_publisher(domain_state &state, std::string topic, publisher_options options)
{
	return state.make_publisher(std::move(topic), options);
}

subscription_ptr subscribe_domain(domain_state &state, std::string topic, subscribe_options options, message_handler handler)
{
	return state.subscribe(std::move(topic), std::move(options), std::move(handler));
}

} //namespace detail
} //namespace riwo::bus
