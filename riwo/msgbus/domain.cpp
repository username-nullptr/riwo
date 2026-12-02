// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/msgbus/domain.h>
#include <riwo/msgbus/backend/local.h>
//
#include "detail/domain_state.h"
#include "detail/address.h"

namespace riwo::msgbus { namespace
{

struct default_configuration
{
	std::mutex mutex;
	std::string domain_name = "default";

	std::shared_ptr<const backend_factory> factory =
		std::make_shared<const backend_factory>(local::make_backend);
};

default_configuration &defaults()
{
	static default_configuration configuration;
	return configuration;
}

} //namespace

namespace detail
{

sys_expected<domain_state_ptr> make_domain_state(strand_t exec, std::string_view dom, domain_options options)
{
	if( not exec.get_inner_executor() or not valid_domain(dom) )
		return sys_unexpected(make_error_code(errc::invalid_configuration));

	std::shared_ptr<const backend_factory> factory;
	{
		auto &configuration = defaults();
		std::lock_guard lock(configuration.mutex);
		factory = configuration.factory;
	}
	return std::make_shared<domain_state>(std::move(exec), dom, std::move(options), *factory);
}

} //namespace detail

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

void set_default_domain(std::string_view dom)
{
	if( not detail::valid_domain(dom) )
		invalid_argument::loc_throw("Invalid default msgbus domain name");

	auto &configuration = defaults();
	std::lock_guard lock(configuration.mutex);
	configuration.domain_name.assign(dom);
}

void set_default_domain(char dom)
{
	set_default_domain(std::string_view(&dom,1));
}

std::string default_domain()
{
	auto &configuration = defaults();
	std::lock_guard lock(configuration.mutex);
	return configuration.domain_name;
}

} //namespace riwo::msgbus
