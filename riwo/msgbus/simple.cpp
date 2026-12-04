// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "simple.h"
#include "detail/domain_state.h"

namespace riwo::msgbus { namespace
{

struct registered_domain
{
	std::weak_ptr<detail::domain_state> state {};
	std::weak_ptr<const domain::executor_t> exec {};
};

using domain_registry = std::map<std::string, registered_domain, std::less<>>;

struct domain_registrations
{
	std::mutex mutex;
	domain_registry domains {};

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

simple_domain_binding_t find_simple_domain(std::string_view name)
{
	registered_domain selected;
	{
		auto &registry = registrations();
		std::lock_guard lock(registry.mutex);

		if( const auto pos = registry.find(name); pos != registry.domains.end() )
			selected = pos->second;
	}
	auto executor = selected.exec.lock();
	return {executor, executor ? selected.state.lock() : nullptr};
}

void remove_simple_domain(std::string_view name)
{
	auto &registry = registrations();
	std::lock_guard lock(registry.mutex);

	if( const auto pos = registry.find(name); pos != registry.domains.end() )
		registry.domains.erase(pos);
}

void start_simple_publish(const simple_domain_binding_t &binding, std::string topic, message value,
	publish_options options, asio::cancellation_slot slot, completion_t<publish_receipt> done)
{
	auto result = binding.make_publisher(std::move(topic), {});
	if( not result )
		return std::move(done)(result.error(), publish_receipt{});

	const auto owner = binding.owner();
	const auto &publisher = *result;
	auto allocator = asio::get_associated_allocator(done);

	start_publish(owner, publisher, std::move(value), options, slot,
		asio::bind_allocator(allocator, [owner, publisher, done = std::move(done)]
		(error_code error, publish_receipt receipt) mutable
		{
			request_close(owner, publisher, {});
			std::move(done)(error, receipt);
		})
	);
}

} //namespace detail

void set_domain(const domain &dom)
{
	auto binding = dom.endpoint_binding();
	if( auto state = binding.owner().lock() )
	{
		auto &[mutex, domains] = registrations();
		std::lock_guard lock(mutex);

		std::erase_if(domains, [](const auto &entry) { return entry.second.state.expired(); });
		domains.insert_or_assign(state->name(), registered_domain{state, binding.executor()});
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
			not pos->second.state.owner_before(state) and not state.owner_before(pos->second.state) )
			domains.erase(pos);
	}
}

} //namespace riwo::msgbus
