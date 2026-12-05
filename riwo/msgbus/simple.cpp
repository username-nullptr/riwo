// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "simple.h"
#include "detail/domain_state.h"

namespace riwo::msgbus { namespace
{

using domain_registry_t = std::map <
	std::string, std::weak_ptr<detail::domain_state>, std::less<>
>;

struct domain_registrations
{
	std::mutex mutex;
	domain_registry_t domains {};

	auto find(std::string_view name)
	{
		if( name.empty() )
			return domains.find(default_domain());
		return domains.find(name);
	}
};

domain_registrations &registrations()
{
	static domain_registrations registry;
	return registry;
}

} //namespace

namespace detail
{

domain_state_ptr find_simple_domain(std::string_view name)
{
	domain_state_ptr state {};
	{
		auto &registry = registrations();
		std::lock_guard lock(registry.mutex);

		if( const auto pos = registry.find(name); pos != registry.domains.end() )
			state = pos->second.lock();
	}
	locked_domain reference(state);
	return reference.get() ? state : nullptr;
}

void remove_simple_domain(std::string_view name)
{
	auto &registry = registrations();
	std::lock_guard lock(registry.mutex);

	if( const auto pos = registry.find(name); pos != registry.domains.end() )
		registry.domains.erase(pos);
}

sys_expected<void> open_simple_publisher(const domain_state_ptr &state, publisher &sender, std::string topic)
{
	locked_domain reference(state);
	if( const auto *owner = reference.get() )
		return sender.open(*owner, std::move(topic));
	return sys_unexpected(error_code(asio::error::operation_aborted));
}

} //namespace detail

void set_domain(const domain &dom)
{
	if( auto state = dom.endpoint_binding().owner().lock() )
	{
		auto &[mutex, domains] = registrations();
		std::lock_guard lock(mutex);

		std::erase_if(domains, [](const auto &entry) { return entry.second.expired(); });
		domains.insert_or_assign(state->name(), state);
	}
}

void set_domain(const participant &par)
{
	set_domain(par.domain());
}

void unset_domain(const domain &dom)
{
	if( auto state = dom.endpoint_binding().owner().lock() )
	{
		auto &[mutex, domains] = registrations();
		std::lock_guard lock(mutex);

		if( const auto pos = domains.find(state->name());
			pos != domains.end() and
			not pos->second.owner_before(state) and not state.owner_before(pos->second) )
			domains.erase(pos);
	}
}

} //namespace riwo::msgbus
