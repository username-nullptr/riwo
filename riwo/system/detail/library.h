// SPDX-FileCopyrightText: 2024-2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_SYSTEM_DETAIL_LIBRARY_H
#define RIWO_SYSTEM_DETAIL_LIBRARY_H

namespace riwo::system
{

class library::impl
{
	class module;

public:
	RIWO_DECL_HIDDEN explicit impl(path_t file_name = {}, bool bind_now = false,
		lib_dependency_search search = lib_dependency_search::platform_default
	);
	RIWO_DECL_HIDDEN ~impl();
	RIWO_DECL_HIDDEN impl &operator=(impl &&other) noexcept;

	[[nodiscard]] RIWO_DECL_HIDDEN error_code load(std::string *message = nullptr);
	[[nodiscard]] RIWO_DECL_HIDDEN error_code unload() noexcept;

	// The header-defined bind and create templates call these across the library boundary.
	[[nodiscard]] static RIWO_SYSTEM_API std::shared_ptr<module> current_module(const impl *state) noexcept;
	[[nodiscard]] static RIWO_SYSTEM_API void *find_symbol(const module &owner, std::string_view name);

	path_t m_file_name {};
	std::shared_ptr<module> m_module {};

private:
	size_t m_load_count = 0;
	bool m_bind_now = false;
	lib_dependency_search m_dep_search {};
};

template <concepts::function Func>
auto library::interface(std::string_view itf_name) const
{
	using function_t = std::function<typename function_traits<Func>::call_type>;
	using pointer_t = function_traits<Func>::pointer_type;

	return interface(itf_name).transform([](void *ptr) {
		return function_t(reinterpret_cast<pointer_t>(ptr));
	});
}

template <concepts::function Func, typename Arg0, typename...Args>
auto library::interface(std::format_string<Arg0,Args...> fmt_value, Arg0 &&arg0, Args&&...args) const
{
	return interface<Func>(std::format (
		fmt_value, std::forward<Arg0>(arg0), std::forward<Args>(args)...
	));
}

template <concepts::function Func>
auto library::bind(std::string_view if_name) const
{
	using function_t = std::function<typename function_traits<Func>::call_type>;
	using pointer_t = function_traits<Func>::pointer_type;

	auto owner = impl::current_module(m_impl.get());
	if( not owner )
		return optional<function_t>();

	auto function = reinterpret_cast<pointer_t>(impl::find_symbol(*owner, if_name));
	if( not function )
		return optional<function_t>();

	auto bound = [owner = std::shared_ptr<void>(std::move(owner)), function]
	<typename...Args>(Args&&...args) -> decltype(auto)
	{
		// Keep an active call alive even if it releases the last bound function.
		[[maybe_unused]] auto active = owner;
		ignore_unused(active);
		return function(std::forward<Args>(args)...);
	};
	return optional(function_t(std::move(bound)));
}

template <concepts::function Factory, typename... Args>
auto library::create(std::string_view factory_name, std::string_view destroy_name, Args&&...args) const
{
	using factory_t = function_traits<Factory>::pointer_type;
	using pointer_t = std::invoke_result_t<factory_t,Args...>;
	static_assert(std::is_pointer_v<pointer_t>);

	using object_t = std::remove_pointer_t<pointer_t>;
	using destroy_t = void (*)(pointer_t);

	auto owner = impl::current_module(m_impl.get());
	if( not owner )
		return std::shared_ptr<object_t>();

	auto factory = reinterpret_cast<factory_t>(impl::find_symbol(*owner, factory_name));
	auto destroy = reinterpret_cast<destroy_t>(impl::find_symbol(*owner, destroy_name));

	if( not factory or not destroy )
		return std::shared_ptr<object_t>();

	auto object = factory(std::forward<Args>(args)...);
	if( not object )
		return std::shared_ptr<object_t>();

	auto deleter = [owner = std::shared_ptr<void>(std::move(owner)), destroy](pointer_t ptr) mutable
	{
		// Release the module after destruction, including when weak owners remain.
		[[maybe_unused]] auto active = std::move(owner);
		ignore_unused(active);
		destroy(ptr);
	};
	return std::shared_ptr<object_t>(object, std::move(deleter));
}

} //namespace riwo::system


#endif //RIWO_SYSTEM_DETAIL_LIBRARY_H
