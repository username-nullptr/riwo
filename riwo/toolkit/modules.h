// SPDX-FileCopyrightText: 2025-2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_TOOLKIT_MODULES_H
#define RIWO_TOOLKIT_MODULES_H

#include <riwo/toolkit/global.h>
#include <riwo/core/static_registration.h>
#include <riwo/core/string_vector.h>
#include <riwo/core/string_set.h>
#include <riwo/core/operation.h>
#include <map>

namespace riwo::toolkit
{

class RIWO_TOOLKIT_API modules
{
	RIWO_DISABLE_COPY_MOVE(modules)

public:
	struct dependency
	{
		string_set children {};
		string_set parents {};
	};
	template <typename Func>
	static constexpr bool init_func_v =
		concepts::callable_ret<Func,bool> or concepts::callable_ret<Func,bool,string_vector> or
		concepts::callable_void<Func> or concepts::callable_void<Func,string_vector>;

	template <typename Func>
	static void reg_init(std::string name, const dependency &depy, Func &&func)
		requires init_func_v<Func>;

	template <typename Func>
	static void reg_init(std::string name, Func &&func)
		requires init_func_v<Func>;

public:
	struct unexpected
	{
		std::vector<std::string> failures {};
		std::vector<std::string> unregistered {};

		std::vector<std::string> children {};
		std::vector<std::string> rollback_failures {};

		std::map<std::string, std::exception_ptr> startup_exceptions {};
	};

	template <typename Func>
	static constexpr bool init_callable_v =
		concepts::callable<Func,unexpected> or concepts::callable<Func>;

	template <typename Token>
	static constexpr bool init_token_v =
		std::is_same_v<std::remove_cvref_t<Token>, use_sync_t> or
		std::is_same_v<std::remove_cvref_t<Token>, use_future_t> or
		std::is_same_v<std::remove_cvref_t<Token>, detached_t> or
		init_callable_v<Token>;

public:
	template <typename Token = use_sync_t>
	static auto do_init(int argc, const char **argv, Token &&token = {})
		requires init_token_v<Token>;

	template <typename Token = use_sync_t>
	static auto do_init(const string_vector &args, Token &&token = {})
		requires init_token_v<Token>;

	template <typename Token = use_sync_t>
	static auto do_init(Token &&token = {})
		requires init_token_v<Token>;

	template <typename Func>
	static auto do_init(int argc, const char **argv,
		concepts::sched auto &&exec, Func &&callback
	) requires init_callable_v<Func>;

	template <typename Func>
	static auto do_init(const string_vector &args,
		concepts::sched auto &&exec, Func &&callback
	) requires init_callable_v<Func>;

	template <typename Func>
	static auto do_init (
		concepts::sched auto &&exec, Func &&callback
	) requires init_callable_v<Func>;

public:
	struct stop_result
	{
		std::vector<std::string> failures {};
		bool busy = false;
	};
	// Cleanup is optional and may be registered for a name without an initializer.
	static void reg_deinit (
		std::string name, std::function<void()> callback
	);
	[[nodiscard]] static stop_result do_stop();

public:
	[[nodiscard]] static std::string sprint() noexcept;
};

#define RIWO_TOOLKIT_MODULE_INIT(_name, ...) \
	RIWO_REGISTRATION { \
		riwo::toolkit::modules::reg_init(_name, __VA_ARGS__); \
	}

#define RIWO_TOOLKIT_MODULE_DEINIT(_name, ...) \
	RIWO_REGISTRATION { \
		riwo::toolkit::modules::reg_deinit(_name, __VA_ARGS__); \
	}

} //namespace riwo::toolkit
#include <riwo/toolkit/detail/modules.h>


#endif //RIWO_TOOLKIT_MODULES_H
