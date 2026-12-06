// SPDX-FileCopyrightText: 2024-2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "detail/library_module.h"
#include <riwo/core/executable.h>

namespace fs = std::filesystem;

namespace riwo::system { namespace
{

[[nodiscard]] bool has_embedded_nul(const fs::path &path) {
	return path.native().find(fs::path::value_type()) != fs::path::string_type::npos;
}

std::vector<fs::path> candidate_names(const fs::path &file_name, const library_options &options)
{
	std::vector names {file_name};
	if( options.exact_path )
		return names;

	const auto append_suffixes = [&](const fs::path &name)
	{
#if defined(_WIN32)
		names.emplace_back(fs::path(name).concat(".dll"));

#elif defined(__APPLE__)
		names.emplace_back(fs::path(name).concat(".bundle"));
		names.emplace_back()(fs::path(name).concat(".dylib"));

		if( not options.version.empty() )
		{
			names.emplace_back(fs::path(name).concat("." + options.version + ".bundle"));
			names.emplace_back(fs::path(name).concat("." + options.version + ".dylib"));
		}
#else //_WIN32
		names.emplace_back(fs::path(name).concat(".so"));
		if( not options.version.empty() )
			names.emplace_back(fs::path(name).concat(".so." + options.version));
#endif //_WIN32
	};
	append_suffixes(file_name);

#ifndef __APPLE__
	if( not file_name.has_parent_path() and not file_name.has_root_path() )
	{
		auto prefixed = fs::path("lib").concat(file_name.native());
		names.emplace_back(prefixed);
		append_suffixes(prefixed);
	}
#endif //__APPLE__
	return names;
}

// On success the last attempted path is the first existing regular file.
[[nodiscard]] expected<std::vector<fs::path>,library::error>
resolve_paths(const fs::path &file_name, const library_options &options)
{
	auto error = make_system_error_code(std::errc::no_such_file_or_directory);
	std::vector<fs::path> attempted {};

	if( file_name.empty() or has_embedded_nul(file_name)
		or options.version.find_first_of("/\\") != std::string::npos
		or options.version.find('\0') != std::string::npos )
	{
		error = make_system_error_code(std::errc::invalid_argument);
		return library::error {library::error_stage::resolve, error, {}, error.message()};
	}
	const auto names = candidate_names(file_name, options);

	const bool search = not options.exact_path and not file_name.has_parent_path()
		and not file_name.has_root_path() and not options.search_dirs.empty();

	const auto try_directory = [&](const fs::path &directory)
	{
		if( has_embedded_nul(directory) )
		{
			error = make_system_error_code(std::errc::invalid_argument);
			return false;
		}
		for(const auto &name : names)
		{
			auto resolved = executable::resolve(directory / name);
			if( not resolved )
			{
				error = resolved.error();
				return false;
			}
			if( not resolved->is_absolute() )
			{
				error = make_system_error_code(std::errc::invalid_argument);
				return false;
			}
			auto &path = attempted.emplace_back(std::move(*resolved));
			std::error_code fs_error {};

			if( fs::is_regular_file(path, fs_error) )
				return true;

			if( fs_error and fs_error != std::errc::no_such_file_or_directory
				and fs_error != std::errc::not_a_directory )
				error = fs_error;
		}
		return false;
	};
	if( search )
	{
		for(auto &directory : options.search_dirs)
		{
			if( try_directory(directory) )
				return attempted;
		}
	}
	else if( try_directory({}) )
		return attempted;

	return library::error {
		.stage = library::error_stage::resolve,
		.code = error,
		.attempted_paths = std::move(attempted),
		.message = error.message()
	};
}

} //namespace

library::impl::impl(path_t file_name, bool bind_now, lib_dependency_search search) :
	m_file_name(std::move(file_name)),
	m_bind_now(bind_now),
	m_dep_search(search)
{

}

library::impl::~impl() = default;

library::impl &library::impl::operator=(impl &&other) noexcept
{
	m_file_name = std::exchange(other.m_file_name, {});
	m_load_count = std::exchange(other.m_load_count, 0);

	m_bind_now = std::exchange(other.m_bind_now, false);
	m_dep_search = std::exchange(other.m_dep_search, lib_dependency_search::platform_default);

	// Release the old module after installing the incoming state.
	m_module = std::move(other.m_module);
	return *this;
}

error_code library::impl::load(std::string *message)
{
	if( m_module )
	{
		if( m_load_count == std::numeric_limits<size_t>::max() )
			return make_system_error_code(std::errc::value_too_large);

		++m_load_count;
		return {};
	}
	if( m_file_name.empty() or has_embedded_nul(m_file_name) )
		return make_system_error_code(std::errc::invalid_argument);

	std::error_code fs_error {};
	auto path = fs::absolute(m_file_name, fs_error);

	if( fs_error )
		return fs_error;

	if( not fs::exists(path, fs_error) )
	{
		return fs_error ? error_code(fs_error) :
			make_system_error_code(std::errc::no_such_file_or_directory);
	}
	auto owner = std::make_shared<module>();
	if( auto error = owner->open(path.make_preferred(), m_bind_now, m_dep_search, message) )
		return error;

	m_module = std::move(owner);
	m_load_count = 1;
	return {};
}

error_code library::impl::unload() noexcept
{
	if( not m_module )
		return {};

	if( m_load_count > 1 )
	{
		--m_load_count;
		return {};
	}
	if( m_module.use_count() == 1 )
	{
		if( auto error = m_module->close() )
			return error;
	}
	m_load_count = 0;
	m_module.reset();
	return {};
}

library::library(fs::path file_name, std::string_view version) :
	m_impl(std::make_unique<impl>())
{
	if( file_name.empty() )
		return;

	library_options options;
	options.version = version;

	auto resolved = resolve(file_name, options);
	m_impl->m_file_name = resolved ?
		std::move(*resolved) : std::move(file_name);
}

library::~library() = default;

library::library(library &&other) noexcept :
	m_impl(std::make_unique<impl>())
{
	*m_impl = std::move(*other.m_impl);
}

library &library::operator=(library &&other) noexcept
{
	if( this != &other )
		*m_impl = std::move(*other.m_impl);
	return *this;
}

expected<library::path_t,library::error>
library::resolve(const path_t &file_name, const library_options &opts)
{
	auto paths = resolve_paths(file_name, opts);
	if( not paths )
		return std::move(paths).error();
	return std::move(paths->back());
}

expected<library,library::error>
	library::open(const path_t &file_name, const library_options &opts)
{
	auto paths = resolve_paths(file_name, opts);
	if( not paths )
		return std::move(paths).error();

	library result(path_t{});
	*result.m_impl = impl(paths->back(), opts.bind_now, opts.search);

	std::string message {};
	if( auto load_error = result.m_impl->load(&message) )
	{
		if( message.empty() )
			message = load_error.message();

		return error {
			.stage = error_stage::load,
			.code = load_error,
			.attempted_paths = std::move(*paths),
			.message = std::move(message)
		};
	}
	return result;
}

sys_expected<> library::load() noexcept
try {
	auto load_error = m_impl->load();
	return load_error ? sys_expected<>(load_error) : sys_expected<>();
}
catch(const std::bad_alloc&) {
	return make_system_error_code(std::errc::not_enough_memory);
}

sys_expected<> library::unload() noexcept
{
	auto unload_error = m_impl->unload();
	return unload_error ? sys_expected<>(unload_error) : sys_expected<>();
}

auto library::impl::current_module(const impl *state) noexcept -> std::shared_ptr<module>
{
	return state ? state->m_module : nullptr;
}

void *library::impl::find_symbol(const module &owner, std::string_view name)
{
	if( name.empty() or name.find('\0') != std::string_view::npos )
		return nullptr;
	return owner.find(std::string(name).c_str());
}

optional<void*> library::interface(std::string_view if_name) const
{
	auto owner = impl::current_module(m_impl.get());
	if( not owner )
		runtime_error::loc_throw("riwo::system::library::interface: library is not loaded.");

	auto ptr = impl::find_symbol(*owner, if_name);
	return ptr ? optional(ptr) : optional<void*>();
}

bool library::exists(std::string_view if_name) const
{
	auto owner = impl::current_module(m_impl.get());
	if( not owner )
		runtime_error::loc_throw("riwo::system::library::exists: library is not loaded.");
	return impl::find_symbol(*owner, if_name) != nullptr;
}

bool library::is_loaded() const noexcept
{
	return static_cast<bool>(m_impl->m_module);
}

fs::path library::file_name() const noexcept
{
	return m_impl->m_file_name;
}

sys_expected<library::path_t> library::loaded_path() const
{
	auto owner = impl::current_module(m_impl.get());
	if( not owner )
		return make_system_error_code(std::errc::not_connected);
	return owner->path();
}

} //namespace riwo::system
