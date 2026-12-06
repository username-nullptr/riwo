// SPDX-FileCopyrightText: 2024-2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_SYSTEM_LIBRARY_H
#define RIWO_SYSTEM_LIBRARY_H

#include <riwo/core/sys_expected.h>
#include <riwo/core/optional.h>
#include <riwo/system/global.h>
#include <memory>
#include <vector>

namespace riwo::system
{

enum class lib_dependency_search {
	platform_default, library_and_system
};

struct library_options
{
	// Bare names use these directories in order, or the executable directory by default.
	std::vector<std::filesystem::path> search_dirs {};
	std::string version {};

	lib_dependency_search search = lib_dependency_search::platform_default;
	bool exact_path = false;

	// Resolve imports eagerly on Unix. Windows uses its standard import semantics.
	bool bind_now = false;
};

class RIWO_SYSTEM_API library
{
	RIWO_DISABLE_COPY(library)

public:
	using path_t = std::filesystem::path;

	enum class error_stage {
		resolve, load
	};
	struct error
	{
		error_stage stage = error_stage::resolve;
		error_code code {};

		std::vector<std::filesystem::path> attempted_paths {};
		std::string message {};
	};

public:
	explicit library(path_t file_name, std::string_view version = {});
	~library();

	library(library &&other) noexcept;
	library &operator=(library &&other) noexcept;

public:
	[[nodiscard]] static expected<path_t,error> resolve (
		const path_t &file_name, const library_options &opts = {}
	);
	[[nodiscard]] static expected<library,error> open (
		const path_t &file_name, const library_options &opts = {}
	);

	sys_expected<> load() noexcept;
	sys_expected<> unload() noexcept;

public:
	template <concepts::function Func>
	[[nodiscard]] auto interface(std::string_view itf_name) const;

	template <concepts::function Func, typename Arg0, typename...Args>
	[[nodiscard]] auto interface (
		std::format_string<Arg0,Args...> fmt_value, Arg0 &&arg0, Args&&...args
	) const;

	[[nodiscard]] optional<void*> interface (
		std::string_view if_name
	) const;

	// The returned function keeps the module loaded while any copy exists.
	template <concepts::function Func>
	[[nodiscard]] auto bind(std::string_view if_name) const;

	// Factory is a function type returning a pointer. Destroy must be void(T*).
	template <concepts::function Factory, typename... Args>
	[[nodiscard]] auto create(std::string_view factory_name,
		std::string_view destroy_name, Args&&...args
	) const;

public:
	[[nodiscard]] bool exists(std::string_view if_name) const;
	[[nodiscard]] bool is_loaded() const noexcept;

	[[nodiscard]] path_t file_name() const noexcept;
	[[nodiscard]] sys_expected<path_t> loaded_path() const;

private:
	class impl;
	std::unique_ptr<impl> m_impl;
};

} //namespace riwo::system
#include <riwo/system/detail/library.h>


#endif //RIWO_SYSTEM_LIBRARY_H
