# SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
# SPDX-License-Identifier: MIT

cmake_minimum_required(VERSION 3.23)

foreach (required_variable
	TEST_NAME
	TEST_SOURCE_DIR
	TEST_BINARY_DIR
	TEST_GENERATOR
	TEST_EXPECT_SUCCESS
)
	if (NOT DEFINED ${required_variable})
		message(FATAL_ERROR "Missing ${required_variable}.")
	endif ()
endforeach ()

file(REMOVE_RECURSE "${TEST_BINARY_DIR}")

set(configure_command
	"${CMAKE_COMMAND}"
	-S "${TEST_SOURCE_DIR}"
	-B "${TEST_BINARY_DIR}"
	-G "${TEST_GENERATOR}"
)
if (TEST_CROSS_CACHE)
	list(APPEND configure_command -C "${TEST_CROSS_CACHE}")
endif ()

if (TEST_GENERATOR_PLATFORM)
	list(APPEND configure_command -A "${TEST_GENERATOR_PLATFORM}")
endif ()

if (TEST_GENERATOR_TOOLSET)
	list(APPEND configure_command -T "${TEST_GENERATOR_TOOLSET}")
endif ()

if (TEST_MAKE_PROGRAM)
	list(APPEND configure_command "-DCMAKE_MAKE_PROGRAM=${TEST_MAKE_PROGRAM}")
endif ()

if (TEST_C_COMPILER)
	list(APPEND configure_command "-DCMAKE_C_COMPILER=${TEST_C_COMPILER}")
endif ()

if (TEST_CXX_COMPILER)
	list(APPEND configure_command "-DCMAKE_CXX_COMPILER=${TEST_CXX_COMPILER}")
endif ()

if (TEST_RC_COMPILER)
	list(APPEND configure_command "-DCMAKE_RC_COMPILER=${TEST_RC_COMPILER}")
endif ()

if (TEST_MT)
	list(APPEND configure_command "-DCMAKE_MT=${TEST_MT}")
endif ()

if (TEST_TOOLCHAIN_FILE)
	list(APPEND configure_command "-DCMAKE_TOOLCHAIN_FILE=${TEST_TOOLCHAIN_FILE}")
endif ()

if (TEST_VCPKG_TARGET_TRIPLET)
	list(APPEND configure_command
		"-DVCPKG_TARGET_TRIPLET=${TEST_VCPKG_TARGET_TRIPLET}"
	)
endif ()

if (TEST_BUILD_TYPE)
	list(APPEND configure_command "-DCMAKE_BUILD_TYPE=${TEST_BUILD_TYPE}")
endif ()

list(APPEND configure_command
	-DBUILD_TESTING=OFF
	-DRIWO_BUILD_CMAKE_TESTS=OFF
	-DRIWO_BUILD_EXAMPLES=OFF
)
if (TEST_OPTIONS)
	string(REPLACE "|" ";" test_options "${TEST_OPTIONS}")

	foreach (option IN LISTS test_options)
		list(APPEND configure_command "-D${option}")
	endforeach ()
endif ()

execute_process (
	COMMAND ${configure_command}
	RESULT_VARIABLE configure_result
	OUTPUT_VARIABLE configure_stdout
	ERROR_VARIABLE configure_stderr
)
set(configure_output "${configure_stdout}\n${configure_stderr}")

if (TEST_EXPECT_SUCCESS)
	if (NOT configure_result EQUAL 0)
		message(FATAL_ERROR
			"Configuration '${TEST_NAME}' unexpectedly failed:\n${configure_output}"
		)
	endif ()

	set(package_config "${TEST_BINARY_DIR}/RiwoConfig.cmake")

	if (NOT EXISTS "${package_config}")
		message(FATAL_ERROR
			"Configuration '${TEST_NAME}' did not generate RiwoConfig.cmake."
		)
	endif ()

	file(READ "${package_config}" package_config_contents)
	string(REPLACE "," ";" expected_components "${TEST_EXPECT_COMPONENTS}")

	if (NOT package_config_contents MATCHES "set\\(Riwo_core_FOUND TRUE\\)")
		message(FATAL_ERROR "The generated package does not expose core.")
	endif ()

	foreach (component crypto system coro http websocket msgbus toolkit)
		if (component IN_LIST expected_components)
			set(expected_value ON)
		else ()
			set(expected_value OFF)
		endif ()

		if (NOT package_config_contents MATCHES
			"set\\(Riwo_${component}_FOUND ${expected_value}\\)")
			message(FATAL_ERROR
				"Configuration '${TEST_NAME}' generated an inconsistent "
				"${component} component state; expected ${expected_value}."
			)
		endif ()
	endforeach ()

	if (NOT "${TEST_EXPECT_ASIO}" STREQUAL "")
		file(READ "${TEST_BINARY_DIR}/output/config_include/riwo/core/cxx/configs.h" core_config)

		if (TEST_EXPECT_ASIO STREQUAL "BOOST")
			set(expected_boost 1)
		else ()
			set(expected_boost 0)
		endif ()

		if (NOT core_config MATCHES "#define RIWO_USING_BOOST_ASIO ${expected_boost}")
			message(FATAL_ERROR
				"Configuration '${TEST_NAME}' generated an inconsistent Asio config header."
			)
		endif ()

		if (NOT package_config_contents MATCHES "set\\(Riwo_ASIO_PROVIDER \"${TEST_EXPECT_ASIO}\"\\)")
			message(FATAL_ERROR
				"Configuration '${TEST_NAME}' generated an inconsistent "
				"Asio provider; expected ${TEST_EXPECT_ASIO}."
			)
		endif ()
	endif ()

	if (NOT "${TEST_EXPECT_HTTP2}" STREQUAL "")
		set(http_config
			"${TEST_BINARY_DIR}/output/config_include/riwo/http/cxx/configs.h"
		)
		if (NOT EXISTS "${http_config}")
			message(FATAL_ERROR
				"Configuration '${TEST_NAME}' did not generate the HTTP config."
			)
		endif ()

		file(READ "${http_config}" http_config_contents)
		if (NOT http_config_contents MATCHES
			"#define RIWO_HTTP_HTTP2_SUPPORT ${TEST_EXPECT_HTTP2}")
			message(FATAL_ERROR
				"Configuration '${TEST_NAME}' generated an inconsistent HTTP/2 "
				"capability; expected ${TEST_EXPECT_HTTP2}."
			)
		endif ()
	endif ()

	if (NOT "${TEST_EXPECT_ZLIB}" STREQUAL "")
		set(http_config
			"${TEST_BINARY_DIR}/output/config_include/riwo/http/cxx/configs.h"
		)
		if (NOT EXISTS "${http_config}")
			message(FATAL_ERROR
				"Configuration '${TEST_NAME}' did not generate the HTTP config."
			)
		endif ()

		file(READ "${http_config}" http_config_contents)
		if (NOT http_config_contents MATCHES
			"#define RIWO_HTTP_ZLIB_SUPPORT ${TEST_EXPECT_ZLIB}")
			message(FATAL_ERROR
				"Configuration '${TEST_NAME}' generated an inconsistent zlib "
				"capability; expected ${TEST_EXPECT_ZLIB}."
			)
		endif ()
	endif ()

	if (TEST_TOGGLE_HTTP2)
		set(engine_object
			"riwo/http/CMakeFiles/riwo.http.dir/protocol/v2/engine.cpp${TEST_CXX_OUTPUT_EXTENSION}"
		)
		foreach (enabled 1 0)
			if (NOT enabled)
				execute_process (
					COMMAND ${configure_command} -DRIWO_HTTP2_SUPPORT=OFF
					RESULT_VARIABLE reconfigure_result
				)
				if (NOT reconfigure_result EQUAL 0)
					message(FATAL_ERROR "Disabling HTTP/2 in the existing build failed.")
				endif ()
			endif ()

			file(STRINGS "${TEST_BINARY_DIR}/compile_commands.json" engine_command
				REGEX "\"command\".*protocol[/\\\\]+v2[/\\\\]+engine\\.cpp"
			)
			if (NOT engine_command MATCHES "[-/]DRIWO_HTTP_HTTP2_SUPPORT=${enabled}([ \"\\\\]|$)")
				message(FATAL_ERROR "The HTTP/2 compiler command did not track the capability switch to ${enabled}.")
			endif ()

			execute_process (
				COMMAND "${CMAKE_COMMAND}" --build "${TEST_BINARY_DIR}" --target "${engine_object}"
				RESULT_VARIABLE build_result
			)
			if (NOT build_result EQUAL 0)
				message(FATAL_ERROR "HTTP/2 engine compilation failed with support set to ${enabled}.")
			endif ()

			file(SHA256 "${TEST_BINARY_DIR}/${engine_object}" engine_hash)

			if (enabled)
				set(enabled_engine_hash "${engine_hash}")
			elseif (engine_hash STREQUAL enabled_engine_hash)
				message(FATAL_ERROR "Disabling HTTP/2 left the engine object unchanged.")
			endif ()
		endforeach ()
	endif ()

	message(STATUS "Configuration '${TEST_NAME}' succeeded as expected.")

else ()
	if (configure_result EQUAL 0)
		message(FATAL_ERROR
			"Configuration '${TEST_NAME}' unexpectedly succeeded."
		)
	endif ()

	if (TEST_EXPECT_ERROR AND NOT configure_output MATCHES "${TEST_EXPECT_ERROR}")
		message(FATAL_ERROR
			"Configuration '${TEST_NAME}' failed for the wrong reason.\n"
			"Expected: ${TEST_EXPECT_ERROR}\nActual output:\n${configure_output}"
		)
	endif ()

	message(STATUS "Configuration '${TEST_NAME}' was rejected as expected.")
endif ()
