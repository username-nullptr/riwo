// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/system/file_lock.h>

#ifdef _WIN32
# include <Windows.h>
#else //_WIN32
# include <cerrno>
# include <unistd.h>
# include <fcntl.h>
# include <sys/file.h>
#endif //_WIN32

namespace riwo::system
{

class RIWO_DECL_HIDDEN file_lock::impl
{
	RIWO_DISABLE_COPY_MOVE(impl)

public:
	impl() = default;
	~impl()
	{
#ifdef _WIN32
		if( handle == INVALID_HANDLE_VALUE )
			return ;

		OVERLAPPED range {};
		UnlockFileEx(handle, 0, 1, 0, &range);
		CloseHandle(handle);
#else //_WIN32
		if( handle < 0 )
			return ;

		while( ::flock(handle, LOCK_UN) < 0 and errno == EINTR ) {}
		::close(handle);
#endif //_WIN32
	}

#ifdef _WIN32
	HANDLE handle = INVALID_HANDLE_VALUE;
#else //_WIN32
	int handle = -1;
#endif //_WIN32
};

file_lock::file_lock() noexcept = default;
file_lock::~file_lock() = default;

file_lock::file_lock(file_lock &&other) noexcept = default;
file_lock &file_lock::operator=(file_lock &&other) noexcept = default;

sys_expected<optional<file_lock>> file_lock::try_lock(const std::filesystem::path &path)
{
	using path_t = std::filesystem::path;
	if( path.empty() or path.native().find(path_t::value_type{}) != path_t::string_type::npos )
		return sys_unexpected(make_system_error_code(std::errc::invalid_argument));

	optional<file_lock> lock(std::in_place);
	lock->m_impl = std::make_unique<impl>();

#ifdef _WIN32
	auto handle = CreateFileW (
		path.c_str(), GENERIC_READ | GENERIC_WRITE,
		FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
		OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr
	);
	if( handle == INVALID_HANDLE_VALUE )
		return sys_unexpected(error_code(static_cast<int>(GetLastError()), system_category()));

	OVERLAPPED range {};
	if( LockFileEx(handle, LOCKFILE_EXCLUSIVE_LOCK | LOCKFILE_FAIL_IMMEDIATELY, 0, 1, 0, &range) )
	{
		lock->m_impl->handle = handle;
		return lock;
	}
	DWORD error = GetLastError();
	CloseHandle(handle);

	if( error == ERROR_LOCK_VIOLATION )
		return optional<file_lock> {};

	return sys_unexpected(error_code(static_cast<int>(error), system_category()));

#else //_WIN32
	int file = 0;
	do {
		file = ::open(path.c_str(), O_RDWR | O_CREAT | O_CLOEXEC, 0600);
	}
	while( file < 0 and errno == EINTR );

	if( file < 0 )
		return sys_unexpected(error_code(errno, riwo::system_category()));

	int result;
	do {
		result = ::flock(file, LOCK_EX | LOCK_NB);
	}
	while( result < 0 and errno == EINTR );

	if( result == 0 )
	{
		lock->m_impl->handle = file;
		return lock;
	}
	int error = errno;
	::close(file);

	if( error == EWOULDBLOCK )
		return optional<file_lock> {};

	return sys_unexpected(error_code(error, riwo::system_category()));
#endif //_WIN32
}

bool file_lock::owns_lock() const noexcept
{
	return m_impl != nullptr;
}

void file_lock::unlock() noexcept
{
	m_impl.reset();
}

} //namespace riwo::system
