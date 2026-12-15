# SPDX-FileCopyrightText: 2025-2026 Xiaoqiang <username_nullptr@163.com>
# SPDX-License-Identifier: MIT

option(RIWO_BUILD_STATIC
	"-- ${PRO_NAME}: Build static libraries." ${riwo_build_static_default}
)
if (WIN32 AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND
	NOT riwo_gnu_shared_runtime_available AND NOT RIWO_BUILD_STATIC)
	message(FATAL_ERROR
		"${PRO_NAME}: Shared libraries require a shared GNU C++ runtime on Windows. "
		"Use -DRIWO_BUILD_STATIC=ON or a MinGW toolchain that provides libstdc++-6.dll."
	)
endif ()

set(RIWO_ASIO_PROVIDER "" CACHE STRING
	"-- ${PRO_NAME}: Asio provider (BUNDLED, EXTERNAL, or BOOST); empty uses BUNDLED."
)
set_property(CACHE RIWO_ASIO_PROVIDER PROPERTY STRINGS BUNDLED EXTERNAL BOOST)

string(STRIP "${RIWO_ASIO_PROVIDER}" RIWO_ASIO_PROVIDER)
string(TOUPPER "${RIWO_ASIO_PROVIDER}" RIWO_ASIO_PROVIDER)

if (RIWO_ASIO_PROVIDER STREQUAL "")
	set(RIWO_ASIO_PROVIDER BUNDLED)

elseif (NOT RIWO_ASIO_PROVIDER MATCHES "^(BUNDLED|EXTERNAL|BOOST)$")
	message(FATAL_ERROR
		"${PRO_NAME}: Invalid RIWO_ASIO_PROVIDER='${RIWO_ASIO_PROVIDER}'. "
		"Expected BUNDLED, EXTERNAL, BOOST, or an empty value."
	)
endif ()

set(RIWO_USING_BOOST_ASIO OFF)

if (RIWO_ASIO_PROVIDER STREQUAL "BOOST")
	set(RIWO_USING_BOOST_ASIO ON)
endif ()

set(RIWO_OPENSSL_INSTALL_PREFIX "" CACHE PATH
	"Install prefix of an external OpenSSL package."
)
set(RIWO_ZLIB_INSTALL_PREFIX "" CACHE PATH
	"Install prefix of an external zlib package."
)
option(RIWO_OPENSSL_SUPPORT
	"-- ${PRO_NAME}: OpenSSL support." OFF
)
if (RIWO_OPENSSL_SUPPORT)
	message(STATUS "${PRO_NAME}: Enable OpenSSL support.")
	add_definitions(-DRIWO_OPENSSL_SUPPORT=1)
endif ()

option(RIWO_IO_URING_SUPPORT
	"-- ${PRO_NAME}: Linux I/O uring support." OFF
)
if (RIWO_IO_URING_SUPPORT)
	if (NOT CMAKE_SYSTEM_NAME STREQUAL "Linux")
		message(FATAL_ERROR
			"${PRO_NAME}: RIWO_IO_URING_SUPPORT requires Linux."
		)
	endif ()
	message(STATUS "${PRO_NAME}: Enable Linux I/O uring support.")
endif ()

option(RIWO_BUILD_CORO
	"-- ${PRO_NAME}: Build module <Coroutine>." ON
)
set(RIWO_CORO_SUPPORT ${RIWO_BUILD_CORO})

if (RIWO_BUILD_CORO)
	message(STATUS "${PRO_NAME}: Build module <Coroutine>.")
endif ()

option(RIWO_BUILD_SYSTEM
	"-- ${PRO_NAME}: Build module <System>." ON
)
set(RIWO_SYSTEM_SUPPORT ${RIWO_BUILD_SYSTEM})

if (RIWO_BUILD_SYSTEM)
	message(STATUS "${PRO_NAME}: Build module <System>.")
endif ()

option(RIWO_BUILD_CRYPTO
	"-- ${PRO_NAME}: Build module <Crypto>." ON
)
set(RIWO_CRYPTO_SUPPORT ${RIWO_BUILD_CRYPTO})

if (RIWO_BUILD_CRYPTO)
	message(STATUS "${PRO_NAME}: Build module <Crypto>.")
endif ()

option(RIWO_BUILD_HTTP
	"-- ${PRO_NAME}: Build module <HTTP>." OFF
)
set(RIWO_HTTP_SUPPORT ${RIWO_BUILD_HTTP})

if (RIWO_BUILD_HTTP)
	if (NOT RIWO_BUILD_SYSTEM)
		message(FATAL_ERROR "${PRO_NAME}: <HTTP> module depends on <System> module.")
		unset(RIWO_BUILD_HTTP)
	elseif (NOT RIWO_BUILD_CRYPTO)
		message(FATAL_ERROR "${PRO_NAME}: <HTTP> module depends on <Crypto> module.")
		unset(RIWO_BUILD_HTTP)
	elseif (RIWO_OPENSSL_SUPPORT)
		message(STATUS "${PRO_NAME}: Build module <HTTP/HTTPS>.")
	else ()
		message(STATUS "${PRO_NAME}: Build module <HTTP>.")
	endif ()
endif ()

set(RIWO_HTTP2_SUPPORT "AUTO" CACHE STRING
	"HTTP/2 support for HTTP: AUTO, ON or OFF."
)
set_property(CACHE RIWO_HTTP2_SUPPORT PROPERTY STRINGS AUTO ON OFF)
string(TOUPPER "${RIWO_HTTP2_SUPPORT}" RIWO_HTTP2_SUPPORT)

if (NOT RIWO_HTTP2_SUPPORT MATCHES "^(AUTO|ON|OFF)$")
	message(FATAL_ERROR
		"${PRO_NAME}: RIWO_HTTP2_SUPPORT must be AUTO, ON or OFF."
	)
endif ()

option(RIWO_BUILD_WEBSOCKET
	"-- ${PRO_NAME}: Build module <WebSocket>." OFF
)
set(RIWO_WEBSOCKET_SUPPORT ${RIWO_BUILD_WEBSOCKET})

if (RIWO_BUILD_WEBSOCKET)
	if (NOT RIWO_BUILD_HTTP)
		message(FATAL_ERROR
			"${PRO_NAME}: <WebSocket> module depends on <HTTP> module."
		)
		unset(RIWO_BUILD_WEBSOCKET)
	else ()
		message(STATUS "${PRO_NAME}: Build module <WebSocket>.")
	endif ()
endif ()

option(RIWO_BUILD_MSGBUS
	"-- ${PRO_NAME}: Build module <Msgbus>." OFF
)
set(RIWO_MSGBUS_SUPPORT ${RIWO_BUILD_MSGBUS})

if (RIWO_BUILD_MSGBUS)
	message(STATUS "${PRO_NAME}: Build module <Msgbus>.")
endif ()

option(RIWO_BUILD_TOOLKIT
	"-- ${PRO_NAME}: Build module <Toolkit>." OFF
)
set(RIWO_TOOLKIT_SUPPORT ${RIWO_BUILD_TOOLKIT})

if (RIWO_BUILD_TOOLKIT)
	message(STATUS "${PRO_NAME}: Build module <Toolkit>.")
endif ()

option(RIWO_BUILD_EXAMPLES
	"-- ${PRO_NAME}: Enable this to build the examples." OFF
)
if (RIWO_BUILD_EXAMPLES)
	message(STATUS "${PRO_NAME}: Enable this to build the examples.")
endif ()

option(RIWO_BUILD_DOCS
	"-- ${PRO_NAME}: Enable this to build the documents." OFF
)
if (RIWO_BUILD_DOCS)
	message(STATUS "${PRO_NAME}: Enable this to build the documents.")
endif ()

set(RIWO_CONFIG_INCLUDE
	${RIWO_OUTPUT_DIR}/config_include
)
set(RIWO_CONFIG_INCLUDE
	${RIWO_CONFIG_INCLUDE} CACHE PATH
	"Path to riwo config include directory."
)
configure_file (
	${PROJECT_SOURCE_DIR}/riwo/core/cxx/configs.h.in
	${RIWO_CONFIG_INCLUDE}/riwo/core/cxx/configs.h
	@ONLY
)
include_directories(${RIWO_CONFIG_INCLUDE})

install(FILES
	${RIWO_CONFIG_INCLUDE}/riwo/core/cxx/configs.h
	DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/riwo/core/cxx
)
