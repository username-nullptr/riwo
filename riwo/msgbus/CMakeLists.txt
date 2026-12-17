# SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
# SPDX-License-Identifier: MIT

set(target_name riwo.msgbus)
add_project(${target_name} riwo.core)

set(RIWO_MSGBUS_DBUS_SUPPORT "AUTO" CACHE STRING
	"D-Bus support for Msgbus: AUTO, ON or OFF."
)
set_property(CACHE RIWO_MSGBUS_DBUS_SUPPORT PROPERTY STRINGS AUTO ON OFF)
string(TOUPPER "${RIWO_MSGBUS_DBUS_SUPPORT}" RIWO_MSGBUS_DBUS_SUPPORT)

if (NOT RIWO_MSGBUS_DBUS_SUPPORT MATCHES "^(AUTO|ON|OFF)$")
	message(FATAL_ERROR "${PRO_NAME}: RIWO_MSGBUS_DBUS_SUPPORT must be AUTO, ON or OFF.")
endif ()

set(RIWO_MSGBUS_DBUS_ENABLED OFF)

if (UNIX AND NOT ANDROID AND NOT RIWO_MSGBUS_DBUS_SUPPORT STREQUAL "OFF")
	find_package(PkgConfig QUIET)

	if (PkgConfig_FOUND)
		pkg_check_modules(RIWO_DBUS QUIET IMPORTED_TARGET dbus-1>=1.10)
	endif ()

	if (TARGET PkgConfig::RIWO_DBUS)
		set(RIWO_MSGBUS_DBUS_ENABLED ON)
		target_compile_definitions(${target_name} PRIVATE RIWO_MSGBUS_HAS_DBUS)
		target_link_libraries(${target_name} PRIVATE PkgConfig::RIWO_DBUS)
	endif ()
endif ()

if (RIWO_MSGBUS_DBUS_SUPPORT STREQUAL "ON" AND NOT RIWO_MSGBUS_DBUS_ENABLED)
	message(FATAL_ERROR
		"${PRO_NAME}: Msgbus D-Bus requires a supported Unix platform and pkg-config dbus-1 >= 1.10."
	)
endif ()

install(FILES ../msgbus.h
	DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/riwo
)
install(DIRECTORY ./
	DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/riwo/msgbus
	FILES_MATCHING PATTERN "*.h" PATTERN "*.hpp" PATTERN "*.ipp"
	PATTERN "memory_store.h" EXCLUDE
	PATTERN "poll_timer.h" EXCLUDE
	PATTERN "mapping.h" EXCLUDE
)
