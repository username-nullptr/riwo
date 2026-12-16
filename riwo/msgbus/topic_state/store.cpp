// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/msgbus/topic_state/store.h>
#include <riwo/msgbus/options.h>

#ifdef _WIN32
# ifndef NOMINMAX
#  define NOMINMAX
# endif //NOMINMAX
# include <Windows.h>
#else //_WIN32
# include <cerrno>
# include <sys/file.h>
# include <unistd.h>
# include <fcntl.h>
#endif //_WIN32

namespace riwo::msgbus::topic_state
{

store::~store() = default;

sys_expected<store::lease> store::lease::acquire(store_ptr record_store) noexcept
{
	if( not record_store )
		return sys_unexpected(make_error_code(errc::invalid_configuration));

	if( record_store->m_in_use.exchange(true) )
		return sys_unexpected(make_system_error_code(std::errc::device_or_resource_busy));

	return lease(std::move(record_store));
}

store::lease::lease(store_ptr record_store) noexcept :
	m_store(std::move(record_store))
{

}


store::lease::~lease()
{
	if( m_store )
		m_store->m_in_use = false;
}

[[nodiscard]] const store_ptr &store::lease::get() const noexcept
{
	return m_store;
}

namespace
{

class RIWO_DECL_HIDDEN memory_store final : public store
{
	RIWO_DISABLE_COPY_MOVE(memory_store)

public:
	memory_store() = default;
	~memory_store() override = default;

	[[nodiscard]] sys_expected<optional<record_type>> load() override {
		return m_record;
	}
	[[nodiscard]] sys_expected<void> replace(std::span<const std::byte> record) override
	{
		m_record.emplace(record.begin(), record.end());
		return {};
	}

private:
	optional<record_type> m_record {};
};

#ifdef _WIN32

using native_file_t = HANDLE;

const auto invalid_file_v = INVALID_HANDLE_VALUE;

[[nodiscard]] error_code file_error()
{
	return {std::error_code (
		static_cast<int>(GetLastError()), std::system_category()
	)};
}

void close_file(native_file_t file)
{
	CloseHandle(file);
}

[[nodiscard]] native_file_t lock_store(const std::filesystem::path &path)
{
	return CreateFileW(path.c_str(), GENERIC_READ | GENERIC_WRITE,
		0, nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr
	);
}

[[nodiscard]] error_code replace_file(const std::filesystem::path &destination,
	const std::filesystem::path &temporary, std::span<const std::byte> record)
{
	const auto file = CreateFileW(temporary.c_str(),
		GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr
	);
	if( file == invalid_file_v )
		return file_error();

	error_code error {};
	while( not record.empty() )
	{
		DWORD written = 0;
		const auto amount = static_cast<DWORD>(
			(std::min)(record.size(), size_t{1024 * 1024}
		));
		if( not WriteFile(file, record.data(), amount, &written, nullptr) )
		{
			error = file_error();
			break;
		}
		if( not written )
		{
			error = make_system_error_code(std::errc::io_error);
			break;
		}
		record = record.subspan(written);
	}
	if( not error and not FlushFileBuffers(file) )
		error = file_error();

	if( not CloseHandle(file) and not error )
		error = file_error();

	if( not error and not MoveFileExW(temporary.c_str(), destination.c_str(),
		MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) )
		error = file_error();
	return error;
}

#else //_WIN32

using native_file_t = int;

constexpr native_file_t invalid_file_v = -1;

[[nodiscard]] error_code file_error() {
	return { std::error_code(errno, std::generic_category()) };
}

void close_file(native_file_t file) {
	close(file);
}

[[nodiscard]] native_file_t lock_store(const std::filesystem::path &path)
{
	const auto file = open(path.c_str(),
		O_RDWR | O_CREAT | O_CLOEXEC, 0600
	);
	if( file == invalid_file_v )
		return invalid_file_v;

	if( flock(file, LOCK_EX | LOCK_NB) == 0 )
		return file;

	const auto error = errno;
	close_file(file);

	errno = error;
	return invalid_file_v;
}

[[nodiscard]] error_code replace_file(const std::filesystem::path &destination,
	const std::filesystem::path &temporary, std::span<const std::byte> record)
{
	const auto file = open(temporary.c_str(),
		O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0600
	);
	if( file == invalid_file_v )
		return file_error();

	error_code error {};
	while( not record.empty() )
	{
		const auto written = write(file,
			record.data(), (std::min)(record.size(), {1024 * 1024})
		);
		if( written < 0 and errno == EINTR )
			continue;

		if( written <= 0 )
		{
			error = written == 0 ?
				make_system_error_code(std::errc::io_error) : file_error();
			break;
		}
		record = record.subspan(static_cast<size_t>(written));
	}
	if( not error and fsync(file) < 0 )
		error = file_error();

	if( close(file) < 0 and not error )
		error = file_error();

	if( error )
		return error;

	if( rename(temporary.c_str(), destination.c_str()) < 0 )
		return file_error();

	const auto directory = open(destination.parent_path().c_str(),
		O_RDONLY | O_DIRECTORY | O_CLOEXEC
	);
	if( directory == invalid_file_v )
		return file_error();

	if( fsync(directory) < 0 )
		error = file_error();

	close_file(directory);
	return error;
}
#endif //_WIN32

class RIWO_DECL_HIDDEN file_store final : public store
{
public:
	file_store(std::filesystem::path path, size_t limit) :
		m_path(std::move(path)), m_temporary(m_path), m_limit(limit)
	{
		m_temporary += ".tmp";
	}

	~file_store() override
	{
		if( m_lock != invalid_file_v )
			close_file(m_lock);
	}

	[[nodiscard]] error_code lock()
	{
		auto lock_path = m_path;
		lock_path += ".lock";

		m_lock = lock_store(lock_path);
		return m_lock == invalid_file_v ? file_error() : error_code{};
	}

	sys_expected<optional<record_type>> load() override
	{
		std::error_code error {};
		const auto size = std::filesystem::file_size(m_path, error);

		if( error == std::errc::no_such_file_or_directory )
			return optional<record_type>{};

		if( error )
			return sys_unexpected(error_code(error));

		if( size > m_limit )
			return sys_unexpected(make_error_code(errc::message_too_large));

		record_type record(static_cast<size_t>(size));

		if( std::ifstream input(m_path, std::ios::binary);
			not input or (
				not record.empty() and not input.read (
					reinterpret_cast<char*>(record.data()), static_cast<std::streamsize>(record.size())
				)
			) )
			return sys_unexpected(make_system_error_code(std::errc::io_error));

		return optional(std::move(record));
	}

	sys_expected<void> replace(std::span<const std::byte> record) override
	{
		if( record.size() > m_limit )
			return sys_unexpected(make_error_code(errc::message_too_large));

		if( auto error = replace_file(m_path, m_temporary, record) )
			return sys_unexpected(error);
		return {};
	}

private:
	std::filesystem::path m_path {};
	std::filesystem::path m_temporary {};

	size_t m_limit = 0;
	native_file_t m_lock = invalid_file_v;
};

} //namespace

store_ptr make_memory_store()
{
	return std::make_shared<memory_store>();
}

sys_expected<store_ptr> make_file_store(const std::filesystem::path &path, size_t max_record_bytes)
{
	if( path.filename().empty() or not max_record_bytes or
		max_record_bytes > static_cast<size_t>((std::numeric_limits<std::streamsize>::max)()) )
		return sys_unexpected(make_error_code(errc::invalid_configuration));

	std::error_code error {};
	auto resolved = std::filesystem::absolute(path, error).lexically_normal();

	if( error )
		return sys_unexpected(error_code(error));

	auto record_store = std::make_shared<file_store>(std::move(resolved), max_record_bytes);
	if( auto lock_error = record_store->lock() )
		return sys_unexpected(lock_error);

	return store_ptr(std::move(record_store));
}

} //namespace riwo::msgbus::topic_state
