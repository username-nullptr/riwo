// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#if defined(__unix__) || defined(__APPLE__)

#include "mapping.h"
#include <unistd.h>
#include <fcntl.h>

#include <sys/file.h>
#include <sys/mman.h>
#include <sys/stat.h>

namespace riwo::msgbus::shm::detail { namespace
{

[[nodiscard]] error_code last_error() {
	return {errno, system_category()};
}

} //namespace

mapping::~mapping()
{
	close();
}

error_code mapping::open(const std::string &domain, size_t bytes)
{
	std::error_code path_error;
	const auto directory = std::filesystem::temp_directory_path(path_error);

	if( path_error )
		return {path_error.value(), system_category()};

	const auto path = directory / ("riwo-msgbus-shm-v1-" + std::to_string(geteuid()) + "-" + domain);
	m_file = ::open(path.c_str(), O_RDWR | O_CREAT | O_CLOEXEC | O_NOFOLLOW | O_NONBLOCK, 0600);

	if( m_file == -1 )
		return last_error();

	if( auto error = lock(true) )
		return error;

	auto map = [&]() -> error_code
	{
		struct stat info {};
		if( fstat(m_file, &info) == -1 )
			return last_error();

		if( not S_ISREG(info.st_mode) or info.st_uid != geteuid() or
			info.st_nlink != 1 or (info.st_mode & (S_IRWXG | S_IRWXO)) )
			return make_system_error_code(std::errc::permission_denied);

		auto size = static_cast<off_t>(bytes);
		if( info.st_size != 0 and info.st_size != size )
			return make_error_code(errc::invalid_configuration);

		if( info.st_size == 0 and ftruncate(m_file, size) == -1 )
			return last_error();

		void *data = mmap(nullptr, bytes, PROT_READ | PROT_WRITE, MAP_SHARED, m_file, 0);
		if( data == MAP_FAILED )
			return last_error();

		m_data = static_cast<std::byte*>(data);
		m_size = bytes;
		return {};
	};
	auto error = map();
	if( error )
		unlock();
	return error;
}

error_code mapping::lock(bool wait)
{
	using namespace std::chrono_literals;
	const auto deadline = std::chrono::steady_clock::now() + (wait ? 20ms : 0ms);
	for(;;)
	{
		if( flock(m_file, LOCK_EX | LOCK_NB) == 0 )
			return {};

		if( errno != EINTR and errno != EWOULDBLOCK )
			return last_error();

		if( std::chrono::steady_clock::now() >= deadline )
			return make_error_code(errc::queue_full);

		std::this_thread::sleep_for(1ms);
	}
}

void mapping::unlock() noexcept
{
	while( flock(m_file, LOCK_UN) == -1 and errno == EINTR ) {}
}

void mapping::close() noexcept
{
	if( auto *data = std::exchange(m_data, nullptr) )
		munmap(data, std::exchange(m_size, 0));

	if( auto file = std::exchange(m_file, -1); file != -1 )
		::close(file);
}

std::byte *mapping::data() const noexcept
{
	return m_data;
}

} //namespace riwo::msgbus::shm::detail

#endif //__unix__ || __APPLE__
