// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_SYSTEM_DETAIL_TEMPORARY_H
#define RIWO_SYSTEM_DETAIL_TEMPORARY_H

namespace riwo::system { namespace detail
{

[[nodiscard]] RIWO_SYSTEM_API sys_expected<std::filesystem::path>
create_temporary_path(const std::filesystem::path &parent, bool directory);

} //namespace detail

template <bool Directory>
class RIWO_SYSTEM_TAPI basic_temp_path<Directory>::impl
{
	RIWO_DISABLE_COPY_MOVE(impl)

public:
	impl() = default;
	~impl()
	{
		try {
			RIWO_UNUSED(remove());
		}
		catch(...) {}
	}

	[[nodiscard]] sys_expected<> remove()
	{
		if( path.empty() )
			return {};

		std::error_code error {};
		if constexpr( Directory )
			std::filesystem::remove_all(path, error);
		else
			std::filesystem::remove(path, error);

		if( error )
			return sys_unexpected(error);

		path.clear();
		return {};
	}

	std::filesystem::path path {};
};

template <bool Directory>
basic_temp_path<Directory>::~basic_temp_path() = default;

template <bool Directory>
basic_temp_path<Directory>::basic_temp_path(basic_temp_path &&other) noexcept = default;

template <bool Directory>
basic_temp_path<Directory> &basic_temp_path<Directory>::operator=(basic_temp_path &&other) noexcept = default;

template <bool Directory>
auto basic_temp_path<Directory>::create(const std::filesystem::path &parent)
	-> expected<basic_temp_path,error_code>
{
	basic_temp_path result;
	result.m_impl = std::make_unique<impl>();

	auto path = detail::create_temporary_path(parent, Directory);
	if( not path )
		return sys_unexpected(path.error());

	result.m_impl->path = std::move(*path);
	return result;
}

template <bool Directory>
std::filesystem::path basic_temp_path<Directory>::release() noexcept
{
	if( not m_impl )
		return {};
	return std::exchange(m_impl->path, {});
}

template <bool Directory>
sys_expected<> basic_temp_path<Directory>::remove()
{
	if( not m_impl )
		return {};
	return m_impl->remove();
}

template <bool Directory>
const std::filesystem::path &basic_temp_path<Directory>::path() const noexcept
{
	static const std::filesystem::path empty {};
	return m_impl ? m_impl->path : empty;
}

} //namespace riwo::system


#endif //RIWO_SYSTEM_DETAIL_TEMPORARY_H
