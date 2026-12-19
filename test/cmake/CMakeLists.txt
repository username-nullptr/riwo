# SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
# SPDX-License-Identifier: MIT

set(riwo_cmake_test_work_dir "${CMAKE_CURRENT_BINARY_DIR}/work")

# A cross build can select its target on the command line, independently
# of a toolchain file. Seed each nested project with those same settings.
# An initial cache preserves list arguments (notably the emulator and its
# arguments) while allowing individual probes to override search paths.
if (CMAKE_CROSSCOMPILING)
	set(riwo_cross_cache "${CMAKE_CURRENT_BINARY_DIR}/cross-cache.cmake")
	set(riwo_cross_settings "")

	foreach (variable IN ITEMS
		CMAKE_SYSTEM_NAME CMAKE_SYSTEM_VERSION CMAKE_SYSTEM_PROCESSOR
		CMAKE_SYSROOT CMAKE_SYSROOT_COMPILE CMAKE_SYSROOT_LINK
		CMAKE_C_COMPILER_TARGET CMAKE_CXX_COMPILER_TARGET
		CMAKE_C_COMPILER_EXTERNAL_TOOLCHAIN CMAKE_CXX_COMPILER_EXTERNAL_TOOLCHAIN
		CMAKE_CROSSCOMPILING_EMULATOR CMAKE_TRY_COMPILE_TARGET_TYPE
		CMAKE_FIND_ROOT_PATH CMAKE_FIND_ROOT_PATH_MODE_PROGRAM
		CMAKE_FIND_ROOT_PATH_MODE_LIBRARY CMAKE_FIND_ROOT_PATH_MODE_INCLUDE
		CMAKE_FIND_ROOT_PATH_MODE_PACKAGE CMAKE_DISABLE_FIND_PACKAGE_PkgConfig
		CMAKE_OSX_ARCHITECTURES CMAKE_OSX_SYSROOT CMAKE_OSX_DEPLOYMENT_TARGET
		ANDROID_ABI ANDROID_PLATFORM ANDROID_STL
	)
		if (DEFINED CACHE{${variable}})
			string(APPEND riwo_cross_settings
				"set(${variable} [==[$CACHE{${variable}}]==] CACHE STRING \"\")\n"
			)
		endif ()
	endforeach ()

	file(WRITE "${riwo_cross_cache}" "${riwo_cross_settings}")
	set(riwo_cross_cache_arg "-DTEST_CROSS_CACHE=${riwo_cross_cache}")
endif ()

function(add_riwo_configure_case name)
	cmake_parse_arguments(CASE "SUCCESS;TOGGLE_HTTP2" "ASIO;ERROR;HTTP2;ZLIB"
		"OPTIONS;COMPONENTS" ${ARGN}
	)
	string(MD5 case_work_id "configure-${name}")
	string(SUBSTRING "${case_work_id}" 0 12 case_work_id)

	if (CASE_SUCCESS)
		set(case_expect_success ON)
	else ()
		set(case_expect_success OFF)
	endif ()

	string(JOIN "|" case_options ${CASE_OPTIONS})
	string(JOIN "," case_components ${CASE_COMPONENTS})

	add_test(NAME riwo.cmake.configure.${name}
		COMMAND ${CMAKE_COMMAND}
			${riwo_cross_cache_arg}
			"-DTEST_NAME=${name}"
			"-DTEST_SOURCE_DIR=${PROJECT_SOURCE_DIR}"
			"-DTEST_BINARY_DIR=${riwo_cmake_test_work_dir}/c-${case_work_id}"
			"-DTEST_GENERATOR=${CMAKE_GENERATOR}"
			"-DTEST_GENERATOR_PLATFORM=${CMAKE_GENERATOR_PLATFORM}"
			"-DTEST_GENERATOR_TOOLSET=${CMAKE_GENERATOR_TOOLSET}"
			"-DTEST_MAKE_PROGRAM=${CMAKE_MAKE_PROGRAM}"
			"-DTEST_C_COMPILER=${CMAKE_C_COMPILER}"
			"-DTEST_CXX_COMPILER=${CMAKE_CXX_COMPILER}"
			"-DTEST_RC_COMPILER=${CMAKE_RC_COMPILER}"
			"-DTEST_MT=${CMAKE_MT}"
			"-DTEST_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE}"
			"-DTEST_VCPKG_TARGET_TRIPLET=${VCPKG_TARGET_TRIPLET}"
			"-DTEST_BUILD_TYPE=${CMAKE_BUILD_TYPE}"
			"-DTEST_EXPECT_SUCCESS=${case_expect_success}"
			"-DTEST_EXPECT_ASIO=${CASE_ASIO}"
			"-DTEST_EXPECT_ERROR=${CASE_ERROR}"
			"-DTEST_EXPECT_HTTP2=${CASE_HTTP2}"
			"-DTEST_TOGGLE_HTTP2=${CASE_TOGGLE_HTTP2}"
			"-DTEST_CXX_OUTPUT_EXTENSION=${CMAKE_CXX_OUTPUT_EXTENSION}"
			"-DTEST_EXPECT_ZLIB=${CASE_ZLIB}"
			"-DTEST_OPTIONS=${case_options}"
			"-DTEST_EXPECT_COMPONENTS=${case_components}"
			-P "${CMAKE_CURRENT_SOURCE_DIR}/run_configure.cmake"
	)
	configure_riwo_ctest_environment(riwo.cmake.configure.${name})

	set_tests_properties(riwo.cmake.configure.${name} PROPERTIES
		LABELS "cmake;configure"
		TIMEOUT 120
	)
endfunction()

function(add_riwo_package_probe_case name)
	cmake_parse_arguments(CASE "FOUND" "COMPONENT;ERROR"
		"OPTIONS;COMPONENTS;PROBE_OPTIONS" ${ARGN}
	)
	string(MD5 case_work_id "package-${name}")
	string(SUBSTRING "${case_work_id}" 0 12 case_work_id)

	if (CASE_FOUND)
		set(case_expect_found ON)
	else ()
		set(case_expect_found OFF)
	endif ()

	string(JOIN "|" case_options ${CASE_OPTIONS})
	string(JOIN "," case_components ${CASE_COMPONENTS})
	string(JOIN "|" case_probe_options ${CASE_PROBE_OPTIONS})

	add_test(NAME riwo.cmake.package.${name}
		COMMAND ${CMAKE_COMMAND}
			${riwo_cross_cache_arg}
			"-DTEST_NAME=${name}"
			"-DTEST_SOURCE_DIR=${PROJECT_SOURCE_DIR}"
			"-DTEST_BINARY_DIR=${riwo_cmake_test_work_dir}/p-${case_work_id}"
			"-DTEST_PROBE_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}/package_probe"
			"-DTEST_GENERATOR=${CMAKE_GENERATOR}"
			"-DTEST_GENERATOR_PLATFORM=${CMAKE_GENERATOR_PLATFORM}"
			"-DTEST_GENERATOR_TOOLSET=${CMAKE_GENERATOR_TOOLSET}"
			"-DTEST_MAKE_PROGRAM=${CMAKE_MAKE_PROGRAM}"
			"-DTEST_C_COMPILER=${CMAKE_C_COMPILER}"
			"-DTEST_CXX_COMPILER=${CMAKE_CXX_COMPILER}"
			"-DTEST_RC_COMPILER=${CMAKE_RC_COMPILER}"
			"-DTEST_MT=${CMAKE_MT}"
			"-DTEST_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE}"
			"-DTEST_VCPKG_TARGET_TRIPLET=${VCPKG_TARGET_TRIPLET}"
			"-DTEST_BUILD_TYPE=${CMAKE_BUILD_TYPE}"
			-DTEST_EXPECT_SUCCESS=ON
			"-DTEST_OPTIONS=${case_options}"
			"-DTEST_EXPECT_COMPONENTS=${case_components}"
			"-DTEST_PROBE_COMPONENT=${CASE_COMPONENT}"
			"-DTEST_PROBE_EXPECT_FOUND=${case_expect_found}"
			"-DTEST_PROBE_EXPECT_ERROR=${CASE_ERROR}"
			"-DTEST_PROBE_OPTIONS=${case_probe_options}"
			-P "${CMAKE_CURRENT_SOURCE_DIR}/run_package_probe.cmake"
	)
	configure_riwo_ctest_environment(riwo.cmake.package.${name})

	set_tests_properties(riwo.cmake.package.${name} PROPERTIES
		LABELS "cmake;package"
		TIMEOUT 120
	)
endfunction()

# Exercise the Coroutines/HTTP/WebSocket/Toolkit matrix. The expected result is
# calculated independently from the validation code in cmake/options.cmake.
foreach (coro OFF ON)
	foreach (http OFF ON)
		foreach (websocket OFF ON)
			foreach (toolkit OFF ON)
				set(case_name
					"modules-c${coro}-h${http}-w${websocket}-t${toolkit}"
				)
				string(TOLOWER "${case_name}" case_name)

				set(case_options
					"RIWO_BUILD_CORO=${coro}"
					"RIWO_BUILD_HTTP=${http}"
					"RIWO_BUILD_WEBSOCKET=${websocket}"
					"RIWO_BUILD_TOOLKIT=${toolkit}"
				)
				if (websocket AND NOT http)
					add_riwo_configure_case(${case_name}
						ERROR "<WebSocket> module depends on <HTTP> module"
						OPTIONS ${case_options}
					)
				else ()
					set(case_components core crypto system)

					if (coro)
						list(APPEND case_components coro)
					endif ()

					if (http)
						list(APPEND case_components http)
					endif ()

					if (websocket)
						list(APPEND case_components websocket)
					endif ()

					if (toolkit)
						list(APPEND case_components toolkit)
					endif ()

					add_riwo_configure_case(${case_name} SUCCESS
						OPTIONS ${case_options}
						COMPONENTS ${case_components}
					)
				endif ()
			endforeach ()
		endforeach ()
	endforeach ()
endforeach ()

add_riwo_configure_case(system-disabled SUCCESS
	OPTIONS
		"RIWO_BUILD_SYSTEM=OFF"
		"RIWO_BUILD_CORO=OFF"
	COMPONENTS core crypto
)
set(riwo_msgbus_test_options
	"RIWO_BUILD_CORO=OFF"
	"RIWO_BUILD_CRYPTO=OFF"
	"RIWO_BUILD_SYSTEM=OFF"
)
add_riwo_configure_case(msgbus-with-core-only SUCCESS
	OPTIONS ${riwo_msgbus_test_options} "RIWO_BUILD_MSGBUS=ON"
	COMPONENTS core msgbus
)
add_riwo_package_probe_case(msgbus-enabled FOUND
	COMPONENT msgbus
	OPTIONS ${riwo_msgbus_test_options} "RIWO_BUILD_MSGBUS=ON"
	COMPONENTS core msgbus
)
add_riwo_package_probe_case(msgbus-disabled
	COMPONENT msgbus
	ERROR "Required Riwo components are unavailable: msgbus"
	OPTIONS ${riwo_msgbus_test_options} "RIWO_BUILD_MSGBUS=OFF"
	COMPONENTS core
)
add_riwo_configure_case(crypto-disabled SUCCESS
	OPTIONS
		"RIWO_BUILD_CRYPTO=OFF"
		"RIWO_BUILD_HTTP=OFF"
	COMPONENTS core system coro
)
add_riwo_configure_case(http-without-crypto
	ERROR "<HTTP> module depends on <Crypto> module"
	OPTIONS
		"RIWO_BUILD_CRYPTO=OFF"
		"RIWO_BUILD_HTTP=ON"
)
add_riwo_configure_case(http-without-system
	ERROR "<HTTP> module depends on <System> module"
	OPTIONS
		"RIWO_BUILD_SYSTEM=OFF"
		"RIWO_BUILD_CORO=ON"
		"RIWO_BUILD_HTTP=ON"
)
add_riwo_configure_case(toolkit-with-core-only SUCCESS
	OPTIONS
		"RIWO_BUILD_CORO=OFF"
		"RIWO_BUILD_CRYPTO=OFF"
		"RIWO_BUILD_SYSTEM=OFF"
		"RIWO_BUILD_TOOLKIT=ON"
	COMPONENTS core toolkit
)
add_riwo_configure_case(http-without-coro SUCCESS
	OPTIONS
		"RIWO_BUILD_CORO=OFF"
		"RIWO_BUILD_HTTP=ON"
		"RIWO_HTTP2_SUPPORT=OFF"
	COMPONENTS core crypto system http
)

find_package(Boost CONFIG QUIET)
if (Boost_FOUND)
	add_riwo_configure_case(http-boost-asio SUCCESS
		ASIO BOOST
		OPTIONS
			"RIWO_BUILD_CORO=ON"
			"RIWO_BUILD_HTTP=ON"
			"RIWO_ASIO_PROVIDER=BOOST"
			"RIWO_HTTP2_SUPPORT=OFF"
		COMPONENTS core crypto system coro http
	)
endif ()

add_riwo_configure_case(websocket-without-http
	ERROR "<WebSocket> module depends on <HTTP> module"
	OPTIONS
		"RIWO_BUILD_CORO=ON"
		"RIWO_BUILD_HTTP=OFF"
		"RIWO_BUILD_WEBSOCKET=ON"
)
add_riwo_configure_case(websocket-enabled SUCCESS
	OPTIONS
		"RIWO_BUILD_CORO=ON"
		"RIWO_BUILD_HTTP=ON"
		"RIWO_BUILD_WEBSOCKET=ON"
		"RIWO_HTTP2_SUPPORT=OFF"
	COMPONENTS core crypto system coro http websocket
)
add_riwo_configure_case(http2-auto-unavailable SUCCESS
	HTTP2 0
	OPTIONS
		"RIWO_BUILD_CORO=ON"
		"RIWO_BUILD_HTTP=ON"
		"RIWO_HTTP2_SUPPORT=AUTO"
		"CMAKE_DISABLE_FIND_PACKAGE_nghttp2=TRUE"
		"CMAKE_DISABLE_FIND_PACKAGE_PkgConfig=TRUE"
		"RIWO_NGHTTP2_INCLUDE_DIR=${CMAKE_CURRENT_SOURCE_DIR}/fixtures/zlib"
		"RIWO_NGHTTP2_LIBRARY=${CMAKE_COMMAND}"
	COMPONENTS core crypto system coro http
)
add_riwo_configure_case(http2-required-unavailable
	ERROR "RIWO_HTTP2_SUPPORT=ON requires an nghttp2 library"
	OPTIONS
		"RIWO_BUILD_CORO=ON"
		"RIWO_BUILD_HTTP=ON"
		"RIWO_HTTP2_SUPPORT=ON"
		"CMAKE_DISABLE_FIND_PACKAGE_nghttp2=TRUE"
		"CMAKE_DISABLE_FIND_PACKAGE_PkgConfig=TRUE"
		"RIWO_NGHTTP2_INCLUDE_DIR=${CMAKE_CURRENT_SOURCE_DIR}/fixtures/zlib"
		"RIWO_NGHTTP2_LIBRARY=${CMAKE_COMMAND}"
)
add_riwo_configure_case(http-invalid-http2-mode
	ERROR "RIWO_HTTP2_SUPPORT must be AUTO, ON or OFF"
	OPTIONS "RIWO_HTTP2_SUPPORT=invalid"
)
set(riwo_http_zlib_options
	"RIWO_BUILD_CORO=ON"
	"RIWO_BUILD_HTTP=ON"
	"RIWO_HTTP2_SUPPORT=OFF"
	"RIWO_HTTP_ZLIB_SUPPORT=ON"
	"ZLIB_INCLUDE_DIR=${CMAKE_CURRENT_SOURCE_DIR}/fixtures/zlib"
	"ZLIB_LIBRARY=${CMAKE_COMMAND}"
)
add_riwo_configure_case(http-zlib-default-off SUCCESS
	ZLIB 0
	OPTIONS
		"RIWO_BUILD_CORO=ON"
		"RIWO_BUILD_HTTP=ON"
		"RIWO_HTTP2_SUPPORT=OFF"
		"CMAKE_DISABLE_FIND_PACKAGE_ZLIB=TRUE"
	COMPONENTS core crypto system coro http
)
add_riwo_configure_case(http-zlib-enabled SUCCESS
	ZLIB 1
	OPTIONS ${riwo_http_zlib_options}
	COMPONENTS core crypto system coro http
)
add_riwo_configure_case(http-zlib-required-unavailable
	ERROR "ZLIB"
	OPTIONS
		"RIWO_BUILD_CORO=ON"
		"RIWO_BUILD_HTTP=ON"
		"RIWO_HTTP2_SUPPORT=OFF"
		"RIWO_HTTP_ZLIB_SUPPORT=ON"
		"CMAKE_DISABLE_FIND_PACKAGE_ZLIB=TRUE"
)
add_riwo_configure_case(invalid-asio-provider
	ERROR "Invalid RIWO_ASIO_PROVIDER='INVALID'"
	OPTIONS "RIWO_ASIO_PROVIDER=invalid"
)
# These header fixtures live outside the target sysroot. Treat their source
# tree as a staging area without opening the search to host system headers.
if (CMAKE_CROSSCOMPILING)
	set(riwo_header_fixture_option "CMAKE_STAGING_PREFIX=${PROJECT_SOURCE_DIR}")
endif ()

add_riwo_configure_case(external-header-providers SUCCESS
	OPTIONS
		${riwo_header_fixture_option}
		"RIWO_ASIO_PROVIDER=external"
		"RIWO_ASIO_INSTALL_PREFIX=${PROJECT_SOURCE_DIR}/3rd_party/asio"
		"RIWO_USE_BUNDLED_SPDLOG=OFF"
		"RIWO_SPDLOG_INSTALL_PREFIX=${PROJECT_SOURCE_DIR}/3rd_party/spdlog"
	COMPONENTS core crypto system coro
)
set(riwo_legacy_asio_dir "${CMAKE_CURRENT_SOURCE_DIR}/fixtures/asio-legacy")

set(riwo_asio_header_options
	${riwo_header_fixture_option}
	"RIWO_ASIO_PROVIDER=EXTERNAL"
	"CMAKE_DISABLE_FIND_PACKAGE_asio=TRUE"
	"CMAKE_DISABLE_FIND_PACKAGE_Asio=TRUE"
)
add_riwo_configure_case(external-asio-missing-token-api
	ERROR "External standalone Asio lacks the required completion-token API"
	OPTIONS ${riwo_asio_header_options}
		"RIWO_ASIO_INSTALL_PREFIX=${riwo_legacy_asio_dir}"
)
set(riwo_asio_explicit_prefix_options ${riwo_asio_header_options}
	"RIWO_ASIO_INSTALL_PREFIX=${PROJECT_SOURCE_DIR}/3rd_party/asio"
	"CMAKE_PREFIX_PATH=${riwo_legacy_asio_dir}"
)
add_riwo_configure_case(external-asio-prefers-explicit-header-prefix SUCCESS
	ASIO EXTERNAL
	OPTIONS ${riwo_asio_explicit_prefix_options}
	COMPONENTS core crypto system coro
)
add_riwo_configure_case(stress-without-testing
	ERROR "Stress and performance tests require BUILD_TESTING=ON"
	OPTIONS "RIWO_BUILD_STRESS_TESTS=ON"
)
add_riwo_configure_case(performance-without-testing
	ERROR "Stress and performance tests require BUILD_TESTING=ON"
	OPTIONS "RIWO_BUILD_PERFORMANCE_TESTS=ON"
)
add_riwo_configure_case(cmake-tests-without-testing
	ERROR "CMake integration tests require BUILD_TESTING=ON"
	OPTIONS "RIWO_BUILD_CMAKE_TESTS=ON"
)
add_riwo_configure_case(sanitizers-mutually-exclusive
	ERROR "ASan/UBSan and TSan cannot be enabled together"
	OPTIONS
		"RIWO_ENABLE_TEST_SANITIZERS=ON"
		"RIWO_ENABLE_TEST_TSAN=ON"
)
add_riwo_configure_case(sanitizer-without-testing
	ERROR "Test sanitizers require BUILD_TESTING=ON"
	OPTIONS "RIWO_ENABLE_TEST_SANITIZERS=ON"
)
if (MSVC)
	add_riwo_configure_case(msvc-tsan-unavailable
		ERROR "MSVC does not provide ThreadSanitizer"
		OPTIONS
			"BUILD_TESTING=ON"
			"RIWO_ENABLE_TEST_TSAN=ON"
	)
	add_riwo_configure_case(msvc-fuzzer-requires-static
		ERROR "MSVC fuzz tests require RIWO_BUILD_STATIC=ON"
		OPTIONS
			"BUILD_TESTING=ON"
			"RIWO_BUILD_FUZZ_TESTS=ON"
			"RIWO_BUILD_STATIC=OFF"
	)
endif ()

if (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
	add_riwo_configure_case(msvc-fuzzer-with-stress
		ERROR "Fuzz tests can combine with stress tests only under Clang"
		OPTIONS
			"BUILD_TESTING=ON"
			"RIWO_BUILD_FUZZ_TESTS=ON"
			"RIWO_BUILD_STATIC=ON"
			"RIWO_BUILD_STRESS_TESTS=ON"
	)
endif ()

if (CMAKE_CXX_COMPILER_ID MATCHES "Clang")
	set(riwo_clang_fuzz_options)
	set(riwo_clang_fuzzer_expectation SUCCESS)

	if (MSVC)
		list(APPEND riwo_clang_fuzz_options "RIWO_BUILD_STATIC=ON")

	elseif (CMAKE_CROSSCOMPILING)
		# The host Clang installation may lack compiler-rt for the target.
		# Verify the driver's link capability independently of Riwo.
		include(CMakePushCheckState)
		include(CheckCXXSourceCompiles)

		cmake_push_check_state(RESET)

		set(CMAKE_REQUIRED_FLAGS "-fsanitize=fuzzer,address,undefined")
		set(CMAKE_REQUIRED_LINK_OPTIONS -fsanitize=fuzzer,address,undefined)

		unset(RIWO_CMAKE_CLANG_FUZZ_RUNTIME_AVAILABLE CACHE)

		check_cxx_source_compiles([=[
#include <cstddef>
#include <cstdint>
extern "C" int LLVMFuzzerTestOneInput(const std::uint8_t*, std::size_t) { return 0; }
]=] RIWO_CMAKE_CLANG_FUZZ_RUNTIME_AVAILABLE)

		cmake_pop_check_state()

		if (NOT RIWO_CMAKE_CLANG_FUZZ_RUNTIME_AVAILABLE)
			set(riwo_clang_fuzzer_expectation ERROR
				"libFuzzer is unavailable for the selected compiler and C[+][+] runtime")
		endif ()
	endif ()

	add_riwo_configure_case(clang-fuzzer-with-stress ${riwo_clang_fuzzer_expectation}
		OPTIONS
			${riwo_clang_fuzz_options}
			"BUILD_TESTING=ON"
			"RIWO_BUILD_FUZZ_TESTS=ON"
			"RIWO_BUILD_STRESS_TESTS=ON"
			"RIWO_BUILD_EXAMPLES=OFF"
			"RIWO_BUILD_CORO=OFF"
			"RIWO_BUILD_HTTP=OFF"
			"RIWO_BUILD_WEBSOCKET=OFF"
			"RIWO_BUILD_TOOLKIT=OFF"
		COMPONENTS core crypto system
	)
	add_riwo_configure_case(http-fuzzer ${riwo_clang_fuzzer_expectation}
		OPTIONS
			${riwo_clang_fuzz_options}
			"BUILD_TESTING=ON"
			"RIWO_BUILD_FUZZ_TESTS=ON"
			"RIWO_BUILD_EXAMPLES=OFF"
			"RIWO_BUILD_CORO=ON"
			"RIWO_BUILD_HTTP=ON"
			"RIWO_HTTP2_SUPPORT=OFF"
			"RIWO_BUILD_WEBSOCKET=OFF"
			"RIWO_BUILD_TOOLKIT=OFF"
		COMPONENTS core crypto system coro http
	)
endif ()

if (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
	include(CMakePushCheckState)
	include(CheckCXXSourceCompiles)

	cmake_push_check_state()
	string(APPEND CMAKE_REQUIRED_FLAGS " -fsanitize=address,undefined")

	list(APPEND CMAKE_REQUIRED_LINK_OPTIONS -fsanitize=address,undefined)
	unset(RIWO_CMAKE_GNU_FUZZ_RUNTIME_AVAILABLE CACHE)

	check_cxx_source_compiles("int main() { return 0; }" RIWO_CMAKE_GNU_FUZZ_RUNTIME_AVAILABLE)
	cmake_pop_check_state()

	if (RIWO_CMAKE_GNU_FUZZ_RUNTIME_AVAILABLE)
		set(riwo_gnu_fuzzer_expectation SUCCESS)
	else ()
		set(riwo_gnu_fuzzer_expectation ERROR "ASan/UBSan are unavailable for the GNU fuzz build")
	endif ()

	add_riwo_configure_case(gnu-fuzzer-core ${riwo_gnu_fuzzer_expectation}
		OPTIONS
			"BUILD_TESTING=ON"
			"RIWO_BUILD_FUZZ_TESTS=ON"
			"RIWO_BUILD_EXAMPLES=OFF"
			"RIWO_BUILD_CORO=OFF"
			"RIWO_BUILD_HTTP=OFF"
			"RIWO_BUILD_WEBSOCKET=OFF"
			"RIWO_BUILD_TOOLKIT=OFF"
		COMPONENTS core crypto system
	)
endif ()

add_riwo_configure_case(performance-with-sanitizer
	ERROR "Performance tests cannot be combined with test sanitizers"
	OPTIONS
		"BUILD_TESTING=ON"
		"RIWO_BUILD_PERFORMANCE_TESTS=ON"
		"RIWO_ENABLE_TEST_SANITIZERS=ON"
)
add_riwo_configure_case(fuzzer-without-testing
	ERROR "Fuzz tests require BUILD_TESTING=ON"
	OPTIONS "RIWO_BUILD_FUZZ_TESTS=ON"
)
add_riwo_configure_case(fuzzer-with-performance
	ERROR "Fuzz tests cannot be combined with performance tests"
	OPTIONS
		"BUILD_TESTING=ON"
		"RIWO_BUILD_FUZZ_TESTS=ON"
		"RIWO_BUILD_STATIC=ON"
		"RIWO_BUILD_PERFORMANCE_TESTS=ON"
)
add_riwo_configure_case(invalid-positive-integer
	ERROR "RIWO_FUNCTIONAL_REPEAT must be a positive integer"
	OPTIONS "RIWO_FUNCTIONAL_REPEAT=0"
)
add_riwo_configure_case(invalid-seed
	ERROR "RIWO_FUNCTIONAL_SEED must be a non-negative integer"
	OPTIONS "RIWO_FUNCTIONAL_SEED=-1"
)

set(riwo_unavailable_dependency_probe_options
	"CMAKE_DISABLE_FIND_PACKAGE_spdlog=TRUE"
	"CMAKE_FIND_ROOT_PATH=${riwo_cmake_test_work_dir}/unavailable-root"
	"CMAKE_FIND_ROOT_PATH_MODE_INCLUDE=ONLY"
)
if (NOT CMAKE_CROSSCOMPILING)
	# Isolate native vcpkg searches without dropping a cross toolchain.
	list(APPEND riwo_unavailable_dependency_probe_options "CMAKE_TOOLCHAIN_FILE=")
endif ()

set(riwo_external_spdlog_options
	${riwo_header_fixture_option}
	"RIWO_USE_BUNDLED_SPDLOG=OFF"
	"RIWO_SPDLOG_INSTALL_PREFIX=${PROJECT_SOURCE_DIR}/3rd_party/spdlog"
)
add_riwo_package_probe_case(system-component-found FOUND
	COMPONENT system
	OPTIONS "RIWO_BUILD_CORO=OFF"
	COMPONENTS core crypto system
)
add_riwo_package_probe_case(crypto-component-found FOUND
	COMPONENT crypto
	COMPONENTS core crypto system coro
)
add_riwo_package_probe_case(crypto-component-disabled
	COMPONENT crypto
	ERROR "Required Riwo components are unavailable: crypto"
	OPTIONS "RIWO_BUILD_CRYPTO=OFF"
	COMPONENTS core system coro
)
add_riwo_package_probe_case(core-ignores-unused-spdlog FOUND
	COMPONENT core
	OPTIONS
		${riwo_external_spdlog_options}
		"RIWO_BUILD_TOOLKIT=OFF"
	COMPONENTS core crypto system coro
	PROBE_OPTIONS ${riwo_unavailable_dependency_probe_options}
)
add_riwo_package_probe_case(missing-component-precedes-dependencies
	COMPONENT toolkit
	ERROR "Required Riwo components are unavailable: toolkit"
	OPTIONS
		${riwo_external_spdlog_options}
		"RIWO_BUILD_TOOLKIT=OFF"
	COMPONENTS core crypto system coro
	PROBE_OPTIONS ${riwo_unavailable_dependency_probe_options}
)
add_riwo_package_probe_case(toolkit-restores-external-spdlog
	COMPONENT toolkit
	ERROR "external spdlog"
	OPTIONS
		${riwo_external_spdlog_options}
		"RIWO_BUILD_TOOLKIT=ON"
	COMPONENTS core crypto system coro toolkit
	PROBE_OPTIONS ${riwo_unavailable_dependency_probe_options}
)

set(riwo_websocket_zlib_options
	"RIWO_BUILD_STATIC=ON"
	"RIWO_BUILD_HTTP=ON"
	"RIWO_HTTP2_SUPPORT=OFF"
	"RIWO_BUILD_WEBSOCKET=ON"
	"RIWO_HTTP_ZLIB_SUPPORT=OFF"
	"RIWO_WEBSOCKET_ZLIB_SUPPORT=ON"
	"ZLIB_INCLUDE_DIR=${CMAKE_CURRENT_SOURCE_DIR}/fixtures/zlib"
	"ZLIB_LIBRARY=${CMAKE_COMMAND}"
)
add_riwo_package_probe_case(http-ignores-websocket-zlib FOUND
	COMPONENT http
	OPTIONS ${riwo_websocket_zlib_options}
	COMPONENTS core crypto system coro http websocket
	PROBE_OPTIONS "CMAKE_DISABLE_FIND_PACKAGE_ZLIB=TRUE"
)
add_riwo_package_probe_case(websocket-restores-zlib
	COMPONENT websocket
	ERROR "dependency ZLIB"
	OPTIONS ${riwo_websocket_zlib_options}
	COMPONENTS core crypto system coro http websocket
	PROBE_OPTIONS "CMAKE_DISABLE_FIND_PACKAGE_ZLIB=TRUE"
)
set(riwo_http_zlib_static_options
	"RIWO_BUILD_STATIC=ON"
	${riwo_http_zlib_options}
)
add_riwo_package_probe_case(http-ignores-unrequested-zlib FOUND
	COMPONENT coro
	OPTIONS ${riwo_http_zlib_static_options}
	COMPONENTS core crypto system coro http
	PROBE_OPTIONS "CMAKE_DISABLE_FIND_PACKAGE_ZLIB=TRUE"
)
add_riwo_package_probe_case(http-restores-zlib
	COMPONENT http
	ERROR "dependency ZLIB"
	OPTIONS ${riwo_http_zlib_static_options}
	COMPONENTS core crypto system coro http
	PROBE_OPTIONS "CMAKE_DISABLE_FIND_PACKAGE_ZLIB=TRUE"
)
add_riwo_package_probe_case(external-asio-consumer-prefers-explicit-header-prefix FOUND
	COMPONENT core
	OPTIONS ${riwo_asio_explicit_prefix_options}
	COMPONENTS core crypto system coro
	PROBE_OPTIONS
		${riwo_header_fixture_option}
		"CMAKE_DISABLE_FIND_PACKAGE_asio=TRUE"
		"CMAKE_DISABLE_FIND_PACKAGE_Asio=TRUE"
		"CMAKE_PREFIX_PATH=${riwo_legacy_asio_dir}"
		"PROBE_EXPECT_TARGET=asio::asio"
		"PROBE_EXPECT_INCLUDE_DIR=${PROJECT_SOURCE_DIR}/3rd_party/asio"
)

if (RIWO_HTTP_HTTP2_SUPPORT)
	set(riwo_http2_test_options "RIWO_BUILD_HTTP=ON" "RIWO_HTTP2_SUPPORT=ON")
	set(riwo_http2_probe_options "PROBE_EXPECT_TARGET=Riwo::http_nghttp2")

	if (RIWO_HTTP_NGHTTP2_PROVIDER STREQUAL "library")
		list(APPEND riwo_http2_test_options
			"RIWO_NGHTTP2_INCLUDE_DIR=${RIWO_NGHTTP2_INCLUDE_DIR}"
			"RIWO_NGHTTP2_LIBRARY=${RIWO_NGHTTP2_LIBRARY}"
		)
		list(APPEND riwo_http2_probe_options
			"Riwo_NGHTTP2_INCLUDE_DIR=${RIWO_NGHTTP2_INCLUDE_DIR}"
			"Riwo_NGHTTP2_LIBRARY=${RIWO_NGHTTP2_LIBRARY}"
		)
	endif ()

	add_riwo_package_probe_case(static-http2-restores-nghttp2 FOUND
		COMPONENT http
		OPTIONS ${riwo_http2_test_options} "RIWO_BUILD_STATIC=ON"
		COMPONENTS core crypto system coro http
		PROBE_OPTIONS ${riwo_http2_probe_options}
	)
	add_riwo_package_probe_case(static-websocket-restores-nghttp2 FOUND
		COMPONENT websocket
		OPTIONS ${riwo_http2_test_options} "RIWO_BUILD_STATIC=ON" "RIWO_BUILD_WEBSOCKET=ON"
		COMPONENTS core crypto system coro http websocket
		PROBE_OPTIONS ${riwo_http2_probe_options}
	)
	add_riwo_package_probe_case(core-ignores-unused-nghttp2 FOUND
		COMPONENT core
		OPTIONS ${riwo_http2_test_options} "RIWO_BUILD_STATIC=ON"
		COMPONENTS core crypto system coro http
		PROBE_OPTIONS
			"PROBE_UNEXPECTED_TARGET=Riwo::http_nghttp2"
			"CMAKE_DISABLE_FIND_PACKAGE_PkgConfig=TRUE"
			"CMAKE_DISABLE_FIND_PACKAGE_nghttp2=TRUE"
			"CMAKE_FIND_ROOT_PATH=${riwo_cmake_test_work_dir}/unavailable-root"
			"CMAKE_FIND_ROOT_PATH_MODE_INCLUDE=ONLY"
			"CMAKE_FIND_ROOT_PATH_MODE_LIBRARY=ONLY"
	)
	if (CMAKE_GENERATOR STREQUAL "Ninja")
		add_riwo_configure_case(http2-incremental-toggle SUCCESS TOGGLE_HTTP2
			HTTP2 1
			OPTIONS ${riwo_http2_test_options} "CMAKE_EXPORT_COMPILE_COMMANDS=ON"
			COMPONENTS core crypto system coro http
		)
	endif ()
endif ()

set(riwo_consumer_components core)

if (RIWO_BUILD_CRYPTO)
	list(APPEND riwo_consumer_components crypto)
endif ()

foreach (component system coro http websocket msgbus toolkit)
	string(TOUPPER "${component}" component_upper)

	if (RIWO_BUILD_${component_upper})
		list(APPEND riwo_consumer_components ${component})
	endif ()

endforeach ()

string(JOIN "," riwo_consumer_components_arg ${riwo_consumer_components})
set(riwo_missing_component unknown)

foreach (component crypto system coro http websocket msgbus toolkit)
	if (NOT component IN_LIST riwo_consumer_components)
		set(riwo_missing_component ${component})
		break()
	endif ()
endforeach ()

if (CMAKE_CONFIGURATION_TYPES)
	set(riwo_consumer_configuration "$<CONFIG>")
else ()
	set(riwo_consumer_configuration "${CMAKE_BUILD_TYPE}")
endif ()

# A fuzz test build adds private sanitizer instrumentation directly to the Riwo
# archives.  It is a dedicated harness configuration rather than an installable
# package configuration, so validate installation in all other test builds.
if (NOT RIWO_BUILD_FUZZ_TESTS)
	# Use the common launcher so sanitizer process settings (notably TSan's
	# setarch -R personality) are inherited by the nested consumer CTest.
	string(REPLACE ";" "\\;" riwo_consumer_prefix_path "${CMAKE_PREFIX_PATH}")

	add_riwo_ctest(riwo.cmake.install-consumer
		${CMAKE_COMMAND}
		${riwo_cross_cache_arg}
		"-DTEST_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR}/consumer"
		"-DTEST_BINARY_DIR=${riwo_cmake_test_work_dir}/consumer-build"
		"-DTEST_MISSING_BINARY_DIR=${riwo_cmake_test_work_dir}/consumer-missing-build"
		"-DTEST_INSTALL_PREFIX=${riwo_cmake_test_work_dir}/install"
		"-DTEST_INSTALL_CMAKEDIR=${RIWO_INSTALL_CMAKEDIR}"
		"-DRIWO_BINARY_DIR=${PROJECT_BINARY_DIR}"
		"-DTEST_GENERATOR=${CMAKE_GENERATOR}"
		"-DTEST_GENERATOR_PLATFORM=${CMAKE_GENERATOR_PLATFORM}"
		"-DTEST_GENERATOR_TOOLSET=${CMAKE_GENERATOR_TOOLSET}"
		"-DTEST_MAKE_PROGRAM=${CMAKE_MAKE_PROGRAM}"
		"-DTEST_CXX_COMPILER=${CMAKE_CXX_COMPILER}"
		"-DTEST_RC_COMPILER=${CMAKE_RC_COMPILER}"
		"-DTEST_MT=${CMAKE_MT}"
		"-DTEST_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE}"
		"-DTEST_VCPKG_TARGET_TRIPLET=${VCPKG_TARGET_TRIPLET}"
		"-DTEST_CMAKE_PREFIX_PATH=${riwo_consumer_prefix_path}"
		"-DTEST_BUILD_TYPE=${CMAKE_BUILD_TYPE}"
		"-DTEST_CONFIGURATION=${riwo_consumer_configuration}"
		"-DTEST_VERSION=${PROJECT_VERSION}"
		"-DTEST_COMPONENTS=${riwo_consumer_components_arg}"
		"-DTEST_MISSING_COMPONENT=${riwo_missing_component}"
		"-DTEST_CTEST_COMMAND=${CMAKE_CTEST_COMMAND}"
		-P "${CMAKE_CURRENT_SOURCE_DIR}/run_install_consumer.cmake"
	)
	configure_riwo_ctest_environment(riwo.cmake.install-consumer)

	set_tests_properties(riwo.cmake.install-consumer PROPERTIES
		LABELS "cmake;install;consumer"
		RUN_SERIAL TRUE
		TIMEOUT 300
	)
endif ()
