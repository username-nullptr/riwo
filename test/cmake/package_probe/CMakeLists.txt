# SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
# SPDX-License-Identifier: MIT

cmake_minimum_required(VERSION 3.15)
project(riwo_package_probe LANGUAGES CXX)

if (NOT PROBE_COMPONENT)
	message(FATAL_ERROR "PROBE_COMPONENT is required.")
endif ()

find_package(Riwo CONFIG QUIET COMPONENTS ${PROBE_COMPONENT})

if (PROBE_UNEXPECTED_TARGET AND TARGET "${PROBE_UNEXPECTED_TARGET}")
	message(FATAL_ERROR "Restored an unrequested target '${PROBE_UNEXPECTED_TARGET}'.")
endif ()

if (PROBE_EXPECT_FOUND)
	if (NOT Riwo_FOUND)
		message(FATAL_ERROR
			"Riwo component '${PROBE_COMPONENT}' was unexpectedly rejected: "
			"${Riwo_NOT_FOUND_MESSAGE}"
		)
	endif ()

	if (PROBE_EXPECT_TARGET)
		if (NOT TARGET ${PROBE_EXPECT_TARGET})
			message(FATAL_ERROR "Missing restored target '${PROBE_EXPECT_TARGET}'.")
		endif ()

		if (PROBE_EXPECT_INCLUDE_DIR)
			get_target_property(actual_include_dir ${PROBE_EXPECT_TARGET}
				INTERFACE_INCLUDE_DIRECTORIES
			)
			if (NOT actual_include_dir STREQUAL PROBE_EXPECT_INCLUDE_DIR)
				message(FATAL_ERROR "Unexpected include directory: ${actual_include_dir}.")
			endif ()
		endif ()

		find_package(Riwo CONFIG REQUIRED COMPONENTS ${PROBE_COMPONENT})
	endif ()

else ()
	if (Riwo_FOUND)
		message(FATAL_ERROR
			"Riwo component '${PROBE_COMPONENT}' was unexpectedly accepted."
		)
	endif ()

	if (PROBE_EXPECT_ERROR AND NOT Riwo_NOT_FOUND_MESSAGE MATCHES
		"${PROBE_EXPECT_ERROR}")
		message(FATAL_ERROR
			"Riwo component '${PROBE_COMPONENT}' failed for the wrong reason.\n"
			"Expected: ${PROBE_EXPECT_ERROR}\n"
			"Actual: ${Riwo_NOT_FOUND_MESSAGE}"
		)
	endif ()
endif ()
