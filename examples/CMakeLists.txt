# SPDX-FileCopyrightText: 2024-2026 Xiaoqiang <username_nullptr@163.com>
# SPDX-License-Identifier: MIT

include(CMakeParseArguments)

if (CMAKE_COMPILER_IS_GNUCXX)
	include(CheckCXXCompilerFlag)
	check_cxx_compiler_flag("-Wa,-mbig-obj" RIWO_EXAMPLE_GNU_BIG_OBJ)
endif ()


function(riwo_add_example category name)
	set(options)
	set(one_value_args)
	set(multi_value_args SOURCES LIBRARIES)

	cmake_parse_arguments(EXAMPLE
		"${options}" "${one_value_args}" "${multi_value_args}" ${ARGN}
	)
	if (NOT EXAMPLE_SOURCES)
		set(EXAMPLE_SOURCES "${category}/${name}.cpp")
	endif ()

	set(target "riwo.example.${category}.${name}")
	add_executable(${target} ${EXAMPLE_SOURCES})
	# riwo_enable_strict_warnings(${target})

	if (category MATCHES "^(http|websocket)$")
		riwo_limit_heavy_compile(${target})
	endif ()

	target_link_libraries(${target} PRIVATE ${EXAMPLE_LIBRARIES})
	target_compile_options(${target} PRIVATE
		$<$<CXX_COMPILER_ID:MSVC>:/bigobj>
		$<$<AND:$<CXX_COMPILER_ID:GNU>,$<BOOL:${RIWO_EXAMPLE_GNU_BIG_OBJ}>>:-Wa,-mbig-obj>
	)
	set_target_properties(${target} PROPERTIES
		OUTPUT_NAME ${name}
		RUNTIME_OUTPUT_DIRECTORY "${RIWO_OUTPUT_DIR}/examples/${category}"
	)
	install(TARGETS ${target}
		RUNTIME DESTINATION "examples/${category}"
	)
endfunction()


# Core
riwo_add_example(core algorithms      LIBRARIES riwo.core)
riwo_add_example(core executable_paths LIBRARIES riwo.core)
riwo_add_example(core execution       LIBRARIES riwo.core)
riwo_add_example(core lock_free_queue LIBRARIES riwo.core)
riwo_add_example(core value           LIBRARIES riwo.core)

# System
if (RIWO_BUILD_SYSTEM)
	riwo_add_example(system filesystem_watcher LIBRARIES riwo.system)
	riwo_add_example(system dynamic_library    LIBRARIES riwo.system)
	riwo_add_example(system environment        LIBRARIES riwo.system)
	riwo_add_example(system files              LIBRARIES riwo.system)
	riwo_add_example(system process            LIBRARIES riwo.system)
	riwo_add_example(system process_capture    LIBRARIES riwo.system)
	riwo_add_example(system process_stdio      LIBRARIES riwo.system)

	add_library(riwo.example.system.dynamic_library_plugin SHARED
		system/dynamic_library_plugin.cpp
	)
	riwo_enable_strict_warnings(riwo.example.system.dynamic_library_plugin)
	set_target_properties(riwo.example.system.dynamic_library_plugin PROPERTIES
		OUTPUT_NAME dynamic_library_plugin
		PREFIX ""
		LIBRARY_OUTPUT_DIRECTORY "${RIWO_OUTPUT_DIR}/examples/system"
		RUNTIME_OUTPUT_DIRECTORY "${RIWO_OUTPUT_DIR}/examples/system"
	)
	install(TARGETS riwo.example.system.dynamic_library_plugin
		LIBRARY DESTINATION examples/system
		RUNTIME DESTINATION examples/system
	)
	add_dependencies(riwo.example.system.dynamic_library
		riwo.example.system.dynamic_library_plugin
	)
endif ()

# Coroutines
if (RIWO_BUILD_CORO)
	riwo_add_example(coro basics             LIBRARIES riwo.coro)
	riwo_add_example(coro mutex              LIBRARIES riwo.coro)
	riwo_add_example(coro shared_mutex       LIBRARIES riwo.coro)
	riwo_add_example(coro semaphore          LIBRARIES riwo.coro)
	riwo_add_example(coro condition_variable LIBRARIES riwo.coro)
endif ()

# Crypto
if (RIWO_BUILD_CRYPTO)
	riwo_add_example(crypto algorithms LIBRARIES riwo.crypto)
endif ()

# HTTP
if (RIWO_BUILD_HTTP)
	foreach (name client client_sync client_awaitable client_cookies client_file
		proxy_client protocol server server_acceptor server_aop server_file
		server_session transport)
		riwo_add_example(http ${name}
			SOURCES http/${name}.cpp
			LIBRARIES riwo.http
		)
	endforeach ()

	if (RIWO_OPENSSL_SUPPORT)
		riwo_add_example(http https_server
			SOURCES http/https_server.cpp
			LIBRARIES riwo.http
		)
	endif ()
endif ()

# WebSocket
if (RIWO_BUILD_WEBSOCKET)
	riwo_add_example(websocket client
		SOURCES websocket/client.cpp
		LIBRARIES riwo.websocket
	)
	riwo_add_example(websocket server
		SOURCES websocket/server.cpp
		LIBRARIES riwo.websocket
	)
endif ()

# Msgbus
set(msgbus_local_sources
	msgbus/local.cpp
	msgbus/local/modules.h
	msgbus/local/operator.cpp
	msgbus/local/fan.cpp
	msgbus/local/dashboard.cpp
	msgbus/local/audit.cpp
)
set(msgbus_backends_sources
	msgbus/backends.cpp
	msgbus/backends/modules.h
	msgbus/backends/sensor.cpp
	msgbus/backends/gateway.cpp
	msgbus/backends/panel.cpp
)
set(msgbus_topic_state_sources
	msgbus/topic_state.cpp
	msgbus/topic_state/modules.h
	msgbus/topic_state/device.cpp
	msgbus/topic_state/panel.cpp
	msgbus/topic_state/operator.cpp
)
if (RIWO_BUILD_MSGBUS)
	riwo_add_example(msgbus simple                                              LIBRARIES riwo.msgbus)
	riwo_add_example(msgbus local       SOURCES   ${msgbus_local_sources}       LIBRARIES riwo.msgbus)
	riwo_add_example(msgbus backends    SOURCES   ${msgbus_backends_sources}    LIBRARIES riwo.msgbus)
	riwo_add_example(msgbus topic_state SOURCES   ${msgbus_topic_state_sources} LIBRARIES riwo.msgbus)
endif ()

# Toolkit
if (RIWO_BUILD_TOOLKIT)
	riwo_add_example(toolkit args_parser LIBRARIES riwo.toolkit)
	riwo_add_example(toolkit ini         LIBRARIES riwo.toolkit)
	riwo_add_example(toolkit logger      LIBRARIES riwo.toolkit)
	riwo_add_example(toolkit structured_logger LIBRARIES riwo.toolkit)
	riwo_add_example(toolkit observer    LIBRARIES riwo.toolkit)
	riwo_add_example(toolkit signal_slot LIBRARIES riwo.toolkit)
	riwo_add_example(toolkit modules
		SOURCES
			toolkit/modules/main.cpp
			toolkit/modules/foundation.cpp
			toolkit/modules/cache.cpp
			toolkit/modules/api.cpp
		LIBRARIES riwo.toolkit
	)
	if (RIWO_BUILD_SYSTEM)
		riwo_add_example(toolkit config LIBRARIES riwo.toolkit riwo.system)
		install(FILES toolkit/config.ini DESTINATION examples/toolkit)
	endif ()
endif ()

source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES
	msgbus/simple.cpp
	${msgbus_local_sources}
	${msgbus_backends_sources}
	${msgbus_topic_state_sources}
	core/algorithms.cpp
	crypto/algorithms.cpp
	core/executable_paths.cpp
	core/execution.cpp
	core/lock_free_queue.cpp
	core/value.cpp
	system/filesystem_watcher.cpp
	system/dynamic_library.cpp
	system/dynamic_library_plugin.cpp
	system/environment.cpp
	system/files.cpp
	system/process.cpp
	system/process_capture.cpp
	system/process_stdio.cpp
	coro/basics.cpp
	coro/condition_variable.cpp
	coro/mutex.cpp
	coro/semaphore.cpp
	coro/shared_mutex.cpp
	http/client.cpp
	http/client_awaitable.cpp
	http/client_cookies.cpp
	http/client_file.cpp
	http/client_sync.cpp
	http/common.h
	http/https_server.cpp
	http/protocol.cpp
	http/proxy_client.cpp
	http/server.cpp
	http/server_acceptor.cpp
	http/server_aop.cpp
	http/server_file.cpp
	http/server_session.cpp
	http/transport.cpp
	websocket/client.cpp
	websocket/server.cpp
	toolkit/args_parser.cpp
	toolkit/config.cpp
	toolkit/config.ini
	toolkit/ini.cpp
	toolkit/logger.cpp
	toolkit/modules/api.cpp
	toolkit/modules/cache.cpp
	toolkit/modules/foundation.cpp
	toolkit/modules/main.cpp
	toolkit/observer.cpp
	toolkit/signal_slot.cpp
	toolkit/structured_logger.cpp
)
