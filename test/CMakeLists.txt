# SPDX-FileCopyrightText: 2024-2026 Xiaoqiang <username_nullptr@163.com>
# SPDX-License-Identifier: MIT

set(RIWO_TEST_SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR})
set(RIWO_TEST_LAUNCHER)

if (riwo_clang_cl_runtime_dir)
	set(riwo_msvc_sanitizer_runtime_dir "${riwo_clang_cl_runtime_dir}")

elseif (MSVC AND (RIWO_ENABLE_TEST_SANITIZERS OR RIWO_BUILD_FUZZ_TESTS))
	get_filename_component(riwo_msvc_sanitizer_runtime_dir
		"${CMAKE_CXX_COMPILER}" DIRECTORY
	)
endif ()

# CMake's Ninja generator relies on INCLUDE/LIB from the MSVC developer
# environment, but CTest is often launched by an IDE or shell which does not
# reproduce that environment. Preserve the values seen by the successful
# outer configure so nested configure tests use the same compiler toolchain.
if (MSVC)
	foreach (variable INCLUDE LIB LIBPATH)
		if (NOT "$ENV{${variable}}" STREQUAL "")
			set(RIWO_MSVC_TEST_${variable} "$ENV{${variable}}"
				CACHE INTERNAL "MSVC environment for nested CMake tests" FORCE
			)
		endif ()
	endforeach ()
endif ()

function(configure_riwo_ctest_environment test_name)
	foreach (variable INCLUDE LIB LIBPATH)
		if (RIWO_MSVC_TEST_${variable})
			string(REPLACE ";" "\\;" environment_value
				"${RIWO_MSVC_TEST_${variable}}"
			)
			set_property(TEST ${test_name} APPEND PROPERTY ENVIRONMENT
				"${variable}=${environment_value}"
			)
		endif ()
	endforeach ()
endfunction()

# GCC's ThreadSanitizer cannot reserve its shadow-memory layout with the more
# aggressive address randomisation used by some recent Linux kernels.  Probe a
# per-process ASLR-disabled launcher instead of requiring developers to know the
# platform-specific setarch workaround.  The personality is inherited by
# interoperability peers spawned by Python as well.
if (RIWO_ENABLE_TEST_TSAN AND CMAKE_SYSTEM_NAME STREQUAL "Linux" AND NOT CMAKE_CROSSCOMPILING)
	find_program(RIWO_TEST_SETARCH_EXECUTABLE NAMES setarch)
	if (RIWO_TEST_SETARCH_EXECUTABLE)
		execute_process (
			COMMAND ${RIWO_TEST_SETARCH_EXECUTABLE}
				${CMAKE_SYSTEM_PROCESSOR} -R ${CMAKE_COMMAND} -E true
			RESULT_VARIABLE riwo_test_setarch_result
			OUTPUT_QUIET ERROR_QUIET
		)
		if (riwo_test_setarch_result EQUAL 0)
			set(RIWO_TEST_LAUNCHER
				${RIWO_TEST_SETARCH_EXECUTABLE} ${CMAKE_SYSTEM_PROCESSOR} -R
			)
			message(STATUS
				"${PRO_NAME}: TSan tests disable ASLR per process with setarch."
			)
		endif ()
	endif ()
	mark_as_advanced(RIWO_TEST_SETARCH_EXECUTABLE)
endif ()


function(add_riwo_ctest test_name command)
	# CMake applies CROSSCOMPILING_EMULATOR only to an executable target in
	# command position. The native TSan launcher needs the executable path.
	if (RIWO_TEST_LAUNCHER AND TARGET "${command}")
		set(command "$<TARGET_FILE:${command}>")
	endif ()

	add_test(NAME ${test_name} COMMAND ${RIWO_TEST_LAUNCHER} "${command}" ${ARGN})

	# CTest may be launched from an environment whose PATH contains another
	# MinGW distribution.  Put the runtime matching CMAKE_CXX_COMPILER first for
	# every suite, not just the functional tests, so DLL resolution is stable.
	if (riwo_gnu_runtime_dir)
		set_property(TEST ${test_name} APPEND PROPERTY
			ENVIRONMENT_MODIFICATION
			"PATH=path_list_prepend:${riwo_gnu_runtime_dir}"
		)
	endif ()

	if (riwo_msvc_sanitizer_runtime_dir)
		set_property(TEST ${test_name} APPEND PROPERTY
			ENVIRONMENT_MODIFICATION
			"PATH=path_list_prepend:${riwo_msvc_sanitizer_runtime_dir}"
		)
	endif ()
endfunction()


if (CMAKE_COMPILER_IS_GNUCXX)
	include(CheckCXXCompilerFlag)
	check_cxx_compiler_flag("-Wa,-mbig-obj" RIWO_TEST_GNU_BIG_OBJ)
endif ()


# Match the circular queue's compile-time requirement, even when the target
# cannot run on the build host. A failed probe alone must not disable tests.
function(riwo_check_test_queue_support)
	include(CheckCXXSourceCompiles)
	set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

	check_cxx_source_compiles([=[
		#include <atomic>
		static_assert(std::atomic_size_t::is_always_lock_free);
	]=] RIWO_TEST_LOCK_FREE_SIZE)

	if (NOT RIWO_TEST_LOCK_FREE_SIZE)
		check_cxx_source_compiles([=[
			#include <atomic>
			static_assert(!std::atomic_size_t::is_always_lock_free);
		]=] RIWO_TEST_NON_LOCK_FREE_SIZE)

		if (NOT RIWO_TEST_NON_LOCK_FREE_SIZE)
			message(FATAL_ERROR "${PRO_NAME}: Cannot determine atomic_size_t lock-free support.")
		endif ()

		message(STATUS
			"${PRO_NAME}: Skipping circular queue tests because atomic_size_t is not always lock-free. Linked queue tests remain enabled."
		)
		add_compile_definitions(RIWO_TEST_NO_CIRCULAR_QUEUE)
	endif ()
endfunction()


riwo_check_test_queue_support()

# Build a test program without necessarily registering it as a standalone
# CTest test. Interoperability runners use this for the Riwo peer process.
function(add_riwo_test_program test_target source library)
	add_executable(${test_target} ${source})
	riwo_enable_strict_warnings(${test_target})
	target_link_libraries(${test_target} PRIVATE ${library})

	# QEMU linux-user write-protects translated code. On SPARC the PLT
	# can share a page with libstdc++'s futex wait pool in writable data.
	if (CMAKE_CROSSCOMPILING AND CMAKE_SYSTEM_NAME STREQUAL "Linux" AND
		CMAKE_CROSSCOMPILING_EMULATOR MATCHES "(^|/)qemu-sparc64(-static)?(;|$)")
		set(page_script "${RIWO_TEST_SOURCE_DIR}/cmake/qemu-sparc64.ld")
		target_link_options(${test_target} PRIVATE "LINKER:-T,${page_script}")
		set_property(TARGET ${test_target} APPEND PROPERTY LINK_DEPENDS "${page_script}")
	endif ()

	if ("${library}" MATCHES "^riwo\\.(http|websocket)$")
		riwo_limit_heavy_compile(${test_target})
	endif ()

	target_compile_options(${test_target} PRIVATE
		$<$<AND:$<CXX_COMPILER_ID:GNU>,$<BOOL:${RIWO_TEST_GNU_BIG_OBJ}>>:-Wa,-mbig-obj>
	)
	if (RIWO_ENABLE_TEST_SANITIZERS OR RIWO_ENABLE_TEST_TSAN)
		target_link_libraries(${test_target} PRIVATE riwo.test.sanitizer)

	elseif (RIWO_BUILD_FUZZ_TESTS AND riwo_clang_cl_asan_options)
		target_compile_options(${test_target} PRIVATE -fsanitize=address,undefined /Zi)
		target_link_options(${test_target} PRIVATE ${riwo_clang_cl_asan_options})

	elseif (RIWO_BUILD_FUZZ_TESTS AND CMAKE_CXX_COMPILER_ID MATCHES "Clang")
		# Clang fuzz builds instrument Riwo libraries for libFuzzer. Stress
		# executables need the matching ASan/UBSan runtime, but must retain their
		# own main() instead of linking the libFuzzer driver.
		target_compile_options(${test_target} PRIVATE
			-fsanitize=address,undefined
			-fno-omit-frame-pointer
		)
		target_link_options(${test_target} PRIVATE
			-fsanitize=address,undefined
		)
	endif ()

	target_include_directories(${test_target} PRIVATE ${RIWO_TEST_SOURCE_DIR})

	set_target_properties(${test_target} PROPERTIES
		RUNTIME_OUTPUT_DIRECTORY ${RIWO_OUTPUT_DIR}/bin
	)
endfunction()


function(configure_riwo_sanitized_test test_name)
	if (RIWO_ENABLE_TEST_SANITIZERS OR RIWO_ENABLE_TEST_TSAN OR RIWO_BUILD_FUZZ_TESTS)
		set_property(TEST ${test_name} APPEND PROPERTY LABELS sanitizer)
		set_property(TEST ${test_name} PROPERTY RUN_SERIAL TRUE)

		set_property(TEST ${test_name} APPEND PROPERTY FAIL_REGULAR_EXPRESSION
			"AddressSanitizer" "LeakSanitizer" "ThreadSanitizer" "runtime error:"
		)
		if (RIWO_ENABLE_TEST_SANITIZERS OR RIWO_BUILD_FUZZ_TESTS)
			set(riwo_asan_options
				"detect_leaks=0:halt_on_error=1:abort_on_error=1"
			)
			# Ubuntu's libc++abi 18 frees standard exception messages through
			# free(), while compiler-rt records their allocation as operator new.
			# A standalone throw/catch reproduces this runtime mismatch, so do not
			# treat it as a project allocation error in libc++ sanitizer builds.
			if (RIWO_USE_LIBCXX AND CMAKE_SYSTEM_NAME STREQUAL "Linux")
				string(APPEND riwo_asan_options ":alloc_dealloc_mismatch=0")
			endif ()

			set_property(TEST ${test_name} APPEND PROPERTY ENVIRONMENT
				"ASAN_OPTIONS=${riwo_asan_options}"
			)
			if (NOT MSVC OR riwo_clang_cl_asan_options)
				set_property(TEST ${test_name} APPEND PROPERTY ENVIRONMENT
					"UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1"
				)
			endif ()

		else ()
			set(riwo_tsan_options "halt_on_error=1")

			# Distribution libc++ is not TSan-instrumented. Its future and
			# condition-variable internals otherwise produce false races (and can
			# stall waits), while project code remains fully instrumented.
			if (RIWO_USE_LIBCXX AND CMAKE_SYSTEM_NAME STREQUAL "Linux")
				string(APPEND riwo_tsan_options
					":ignore_noninstrumented_modules=1")
			endif ()

			set_property(TEST ${test_name} APPEND PROPERTY ENVIRONMENT
				"TSAN_OPTIONS=${riwo_tsan_options}"
			)
		endif ()
	endif ()
endfunction()


function(configure_riwo_functional_test test_name)
	set_tests_properties(${test_name} PROPERTIES
		LABELS functional
		TIMEOUT ${RIWO_FUNCTIONAL_TIMEOUT}
	)
	set_property(TEST ${test_name} APPEND PROPERTY ENVIRONMENT
		"RIWO_TEST_REPEAT=${RIWO_FUNCTIONAL_REPEAT}"
		"RIWO_TEST_SEED=${RIWO_FUNCTIONAL_SEED}"
		"RIWO_TEST_FAIL_FAST=1"
	)
	configure_riwo_sanitized_test(${test_name})
endfunction()


# Functional tests keep their historical target and CTest names so existing
# per-test invocations continue to work.
function(add_riwo_functional_test name source library)
	set(test_target riwo.test.${name})
	add_riwo_test_program(${test_target} ${source} ${library})

	add_riwo_ctest(riwo.${name} ${test_target} ${ARGN})
	configure_riwo_functional_test(riwo.${name})
endfunction()


# Compatibility wrapper for out-of-tree tests using the old helper name.
function(add_riwo_test name source library)
	add_riwo_functional_test(${name} ${source} ${library} ${ARGN})
endfunction()


function(add_riwo_stress_ctest name)
	add_riwo_ctest(riwo.stress.${name} ${ARGN}
		--repeat ${RIWO_STRESS_REPEAT}
		--seed ${RIWO_STRESS_SEED}
		--fail-fast
	)
	set_tests_properties(riwo.stress.${name} PROPERTIES
		LABELS stress
		RUN_SERIAL TRUE
		TIMEOUT ${RIWO_STRESS_TIMEOUT}
	)
	configure_riwo_sanitized_test(riwo.stress.${name})
endfunction()


function(add_riwo_stress_test name source library)
	set(test_target riwo.test.stress.${name})
	add_riwo_test_program(${test_target} ${source} ${library})

	target_compile_definitions(${test_target} PRIVATE
		RIWO_STRESS_SCALE=${RIWO_STRESS_SCALE}
	)
	add_riwo_stress_ctest(${name} ${test_target} ${ARGN})
endfunction()


function(add_riwo_performance_ctest name)
	add_riwo_ctest(riwo.performance.${name} ${ARGN})
	set_tests_properties(riwo.performance.${name} PROPERTIES
		LABELS performance
		RUN_SERIAL TRUE
		TIMEOUT ${RIWO_PERFORMANCE_TIMEOUT}
	)
endfunction()

function(add_riwo_performance_test name source library)
	set(test_target riwo.test.performance.${name})
	add_riwo_test_program(${test_target} ${source} ${library})

	target_compile_definitions(${test_target} PRIVATE
		RIWO_PERFORMANCE_SCALE=${RIWO_PERFORMANCE_SCALE}
	)
	add_riwo_performance_ctest(${name} ${test_target} ${ARGN})
endfunction()


if (RIWO_BUILD_FUZZ_TESTS)
	add_subdirectory(fuzz)

	if (RIWO_BUILD_STRESS_TESTS)
		add_subdirectory(stress)
	endif ()

	message(STATUS
		"${PRO_NAME}: Functional and Performance suites disabled in the fuzz test build."
	)
else ()
	add_subdirectory(functional)

	if (RIWO_BUILD_STRESS_TESTS)
		add_subdirectory(stress)
	endif ()

	if (RIWO_BUILD_PERFORMANCE_TESTS)
		add_subdirectory(performance)
	endif ()

	if (NOT RIWO_BUILD_STRESS_TESTS AND NOT RIWO_BUILD_PERFORMANCE_TESTS)
		message(STATUS
			"${PRO_NAME}: Enable RIWO_BUILD_STRESS_TESTS or "
			"RIWO_BUILD_PERFORMANCE_TESTS for opt-in non-functional suites."
		)
	endif ()
endif ()

if (RIWO_BUILD_CMAKE_TESTS)
	add_subdirectory(cmake)
endif ()

if (RIWO_BUILD_DOCS)
	add_subdirectory(doc)
endif ()
