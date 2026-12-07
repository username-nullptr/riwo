// SPDX-FileCopyrightText: 2025-2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "modules.h"
#include "logger.h"
#include <algorithm>

namespace riwo::toolkit { namespace
{

using detail_modules_t = detail::modules;
using unexpected_t = modules::unexpected;

class RIWO_DECL_HIDDEN initializer
{
	RIWO_DISABLE_COPY_MOVE(initializer)
	initializer() = default;

	enum class phase {
		idle, starting, running, stopping, stopped
	};
	enum class outcome {
		started, failed, missing, blocked
	};

	struct node
	{
		detail_modules_t::func_obj_t init =
			detail_modules_t::state::not_register;

		std::function<void()> stop {};
		std::set<std::string> children {};

		size_t parents = 0;
		bool has_init = false;
		bool has_deinit = false;

		std::atomic_size_t remaining_parents {0};
		std::atomic_bool blocked {false};

		outcome result = outcome::missing;
		std::exception_ptr startup_exception;

		[[nodiscard]] bool deinit_only() const noexcept {
			return has_deinit and not has_init;
		}
	};

	using graph_t = std::map<std::string, node>;
	using entry_t = graph_t::value_type;

public:
	static initializer &instance()
	{
		static initializer obj;
		return obj;
	}

	void reg_init
	(std::string name, const modules::dependency &dependencies, detail_modules_t::func_obj_t func)
	{
		std::lock_guard lock(m_mutex);
		check_registration(name);

		auto &current = m_graph[name];
		if( current.has_init )
			runtime_error::loc_throw(std::format("Module '{}' already registered.", name));

		const bool valid = std::visit([]<typename Func>(const Func &callback)
		{
			if constexpr( std::same_as<std::remove_cvref_t<Func>, detail_modules_t::state> )
				return false;
			else
				return static_cast<bool>(callback);
		},
		func);

		if( not valid )
			runtime_error::loc_throw("Invalid module initializer.");

		current.init = std::move(func);
		current.has_init = true;

		for(const auto &child : dependencies.children)
			add_edge(current, child);

		for(const auto &parent : dependencies.parents)
			add_edge(m_graph[parent], name);
	}

	void reg_deinit(std::string name, std::function<void()> stop)
	{
		std::lock_guard lock(m_mutex);
		check_registration(name);

		if( not stop )
			runtime_error::loc_throw("Invalid module stop callback.");

		auto &current = m_graph[name];
		if( current.has_deinit )
			runtime_error::loc_throw(std::format("Module '{}' already has a stop callback.", name));

		current.stop = std::move(stop);
		current.has_deinit = true;
	}

	void start(string_vector args, std::function<void(unexpected_t)> completion)
	{
		std::unique_lock lock(m_mutex);
		if( m_graph.empty() )
		{
			lock.unlock();
			if( completion )
				completion({});
			return;
		}
		if( m_phase != phase::idle )
			runtime_error::loc_throw("Module startup can only run once.");

		m_order = startup_order();
		m_remaining = m_graph.size();

		for(auto *item : m_order)
			item->second.remaining_parents = item->second.parents;

		m_phase = phase::starting;
		try {
			std::thread([this, args = std::move(args), completion = std::move(completion)] {
				run(args, completion);
			}).detach();
		}
		catch(...)
		{
			m_phase = phase::idle;
			throw;
		}
	}

	[[nodiscard]] modules::stop_result stop()
	{
		{
			std::lock_guard lock(m_mutex);
			if( m_phase == phase::starting or m_phase == phase::stopping )
				return {.failures = {}, .busy = true};

			if( m_phase == phase::idle )
			{
				if( not std::ranges::any_of(m_graph, [](const auto &item) { return item.second.deinit_only(); }) )
					return {};

				m_order = startup_order();
				for(auto *item : m_order)
				{
					if( item->second.deinit_only() )
						item->second.result = outcome::started;
				}
			}
			else if( m_phase != phase::running )
				return {};

			m_phase = phase::stopping;
		}
		auto failures = run_deinit(false);
		{
			std::lock_guard lock(m_mutex);
			m_phase = phase::stopped;
		}
		return {std::move(failures), false};
	}

	[[nodiscard]] std::string sprint() const
	{
		std::lock_guard lock(m_mutex);
		if( m_graph.empty() )
			return "empty dsd";

		std::string output {};
		std::set<std::string_view> expanded {};

		std::set<std::string_view> path {};
		std::vector<const entry_t*> roots {};

		for(auto &item : m_graph)
		{
			if( item.second.parents == 0 )
				roots.push_back(&item);
		}
		for(size_t i=0; i<roots.size(); ++i)
		{
			sprint_node(roots[i]->first, roots[i]->second,
				expanded, path, "", i + 1 == roots.size(), output
			);
		}
		for(auto &[name, item] : m_graph)
		{
			if( not expanded.contains(name) )
				sprint_node(name, item, expanded, path, "", true, output);
		}
		output.pop_back();
		return output;
	}

private:
	void check_registration(const std::string &name) const
	{
		if( name.empty() )
			runtime_error::loc_throw("Empty module name.");

		if( m_phase != phase::idle )
			runtime_error::loc_throw("Module registration is closed after startup begins.");
	}

	void add_edge(node &parent_node, const std::string &child)
	{
		if( parent_node.children.emplace(child).second )
			++m_graph[child].parents;
	}

	[[nodiscard]] std::vector<entry_t*> startup_order()
	{
		std::vector<entry_t*> order {};
		order.reserve(m_graph.size());

		for(auto &item : m_graph)
		{
			item.second.remaining_parents = item.second.parents;
			if( item.second.parents == 0 )
				order.push_back(&item);
		}
		for(size_t i=0; i<order.size(); ++i)
		{
			for(auto &child_name : order[i]->second.children)
			{
				if( auto child = m_graph.find(child_name);
					--child->second.remaining_parents == 0 )
					order.push_back(&*child);
			}
		}
		if( order.size() != m_graph.size() )
		{
			std::string blocked {};
			for(auto &[name, item] : m_graph)
			{
				if( item.remaining_parents != 0 )
				{
					if( not blocked.empty() )
						blocked += ", ";
					blocked += name;
				}
			}
			runtime_error::loc_throw (
				std::format("Circular module dependency; blocked modules: {}.", blocked)
			);
		}
		return order;
	}

	void run(const string_vector &args, const std::function<void(unexpected_t)> &completion)
	{
		for(auto *item : m_order)
		{
			if( item->second.parents == 0 )
				schedule(*item, args);
		}
		for(auto remaining = m_remaining.load(); remaining != 0; remaining = m_remaining.load())
			m_remaining.wait(remaining);

		unexpected_t result {};
		for(const auto *item : m_order)
		{
			const auto &[name, module] = *item;
			switch(module.result)
			{
				case outcome::started:                                         break;
				case outcome::failed : result.failures    .emplace_back(name); break;
				case outcome::missing: result.unregistered.emplace_back(name); break;
				case outcome::blocked: result.children    .emplace_back(name); break;
			}
			if( module.startup_exception )
				result.startup_exceptions.emplace(name, module.startup_exception);
		}
		const bool success = result.failures.empty() and
			result.unregistered.empty() and result.children.empty();

		if( not success )
			result.rollback_failures = run_deinit(true);
		{
			std::lock_guard lock(m_mutex);
			m_phase = success ? phase::running : phase::stopped;
		}
		if( completion )
			completion(std::move(result));
	}

	void schedule(entry_t &item, const string_vector &args)
	{
		auto work = [this, &item, &args]
		{
			auto &[name, current] = item;
			current.result = start_module(name, current, args);

			for(auto &child_name : current.children)
			{
				auto &child = *m_graph.find(child_name);
				if( current.result != outcome::started )
					child.second.blocked = true;

				if( --child.second.remaining_parents == 0 )
					schedule(child, args);
			}
			if( m_remaining.fetch_sub(1) == 1 )
				m_remaining.notify_all();
		};
		try {
			std::thread(work).detach();
		}
		catch(const std::system_error&) {
			work();
		}
	}

	static void report(const std::string &name, outcome result) noexcept
	try
	{
		switch( result )
		{
		case outcome::started:
			riwo_toolkit_clog_info("Riwo.Toolkit", "modules: <{}> ok.", name);
			break;

		case outcome::failed:
			riwo_toolkit_clog_error("Riwo.Toolkit", "modules: <{}> failed.", name);
			break;

		case outcome::missing:
			riwo_toolkit_clog_error("Riwo.Toolkit", "modules: <{}> is not registered.", name);
			break;

		case outcome::blocked:
		default:
			riwo_toolkit_clog_warning("Riwo.Toolkit", "modules: <{}> blocked by a failed dependency.", name);
			break;
		}
	}
	catch(...) {}

	[[nodiscard]] static outcome
	start_module(const std::string &name, node &current, const string_vector &args)
	{
		auto callback = std::exchange(current.init, detail_modules_t::state::finished);
		auto result = outcome::missing;

		if( current.deinit_only() and not current.blocked )
			return outcome::started;

		if( current.has_init or current.has_deinit )
		{
			result = outcome::blocked;
			if( not current.blocked )
			{
				result = outcome::failed;
				try {
					riwo_toolkit_clog_info("Riwo.Toolkit", "modules: <{}> initializing ...", name);
				}
				catch(...) {}
				try {
					const bool started = std::visit([&]<typename Func>(Func &func) -> bool
					{
						using func_t = std::remove_cvref_t<Func>;
						if constexpr( std::same_as<func_t,detail_modules_t::func0_t> )
							return func();

						else if constexpr( std::same_as<func_t,detail_modules_t::func1_t> )
							return func(args);
						else
						{
							if constexpr( std::same_as<func_t,detail_modules_t::func2_t> )
								func();
							else if constexpr( std::same_as<func_t,detail_modules_t::func3_t> )
								func(args);
							return true;
						}
					},
					callback);

					result = started ? outcome::started : outcome::failed;
				}
				catch(...) {
					current.startup_exception = std::current_exception();
				}
			}
		}
		report(name, result);
		return result;
	}

	[[nodiscard]] std::vector<std::string> run_deinit(bool rollback)
	{
		std::vector<std::string> failures {};
		for(auto *item : m_order | std::views::reverse)
		{
			auto &[name, current] = *item;
			auto stop = std::move(current.stop);

			if( current.result != outcome::started or
				not stop or (rollback and current.deinit_only()) )
				continue;
			try {
				stop();
			}
			catch(...) {
				failures.push_back(name);
			}
		}
		return failures;
	}

	void sprint_node(const std::string &name, const node &item, std::set<std::string_view> &expanded,
		std::set<std::string_view> &path, const std::string &prefix, bool last, std::string &output) const
	{
		output += prefix + (last ? "└─" : "├─") + name;
		if( path.contains(name) )
		{
			output += " (Circular)\n";
			return;
		}
		if( item.deinit_only() )
			output += " [Deinit]";

		else if( not item.has_init )
			output += " [NoReg]";

		if( not expanded.emplace(name).second )
		{
			output += " (Expanded)\n";
			return;
		}
		output += '\n';
		path.emplace(name);

		auto child_prefix = prefix + (last ? "  " : "│ ");
		for(auto child = item.children.begin(); child != item.children.end(); ++child)
		{
			sprint_node(*child, m_graph.at(*child), expanded, path,
				child_prefix, std::next(child) == item.children.end(), output
			);
		}
		path.erase(name);
	}

private:
	mutable std::mutex m_mutex;

	phase m_phase = phase::idle;
	graph_t m_graph {};

	std::vector<entry_t*> m_order {};
	std::atomic_size_t m_remaining {0};
};

} //namespace

namespace detail
{

void modules::reg_init(std::string name, const toolkit::modules::dependency &depy, func_obj_t func)
{
	initializer::instance().reg_init(std::move(name), depy, std::move(func));
}

void modules::do_init(const string_vector &args, std::function<void(unexpected_t)> callback)
{
	initializer::instance().start(args, std::move(callback));
}

} //namespace detail

void modules::reg_deinit(std::string name, std::function<void()> callback)
{
	initializer::instance().reg_deinit(std::move(name), std::move(callback));
}

modules::stop_result modules::do_stop()
{
	return initializer::instance().stop();
}

std::string modules::sprint() noexcept
{
	return initializer::instance().sprint();
}

} //namespace riwo::toolkit
