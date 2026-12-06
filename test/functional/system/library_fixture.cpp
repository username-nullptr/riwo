// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <new>

#if defined(_WIN32)
# define RIWO_TEST_EXPORT __declspec(dllexport)
#elif defined(__GNUC__)
# define RIWO_TEST_EXPORT __attribute__((visibility("default")))
#else
# define RIWO_TEST_EXPORT
#endif

extern "C" RIWO_TEST_EXPORT int riwo_test_twice(int value)
{
	return value * 2;
}

extern "C" RIWO_TEST_EXPORT void *riwo_test_create(int *state)
{
	if( not state )
		return nullptr;
	auto object = new (std::nothrow) int*(state);
	if( object )
		++*state;
	return object;
}

extern "C" RIWO_TEST_EXPORT void riwo_test_destroy(void *value)
{
	auto object = static_cast<int**>(value);
	++**object;
	delete object;
}

#ifdef RIWO_TEST_UNRESOLVED_SYMBOL
extern "C" int riwo_test_deliberately_missing_dependency();

extern "C" RIWO_TEST_EXPORT int riwo_test_call_unresolved()
{
	return riwo_test_deliberately_missing_dependency();
}
#endif
