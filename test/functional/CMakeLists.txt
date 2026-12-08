# SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
# SPDX-License-Identifier: MIT

add_riwo_test(core core/basic.cpp riwo.core)
add_riwo_test(core.global-header core/global_header.cpp riwo.core)
add_riwo_test(core.facilities core/facilities.cpp riwo.core)
add_riwo_test(core.runtime core/runtime.cpp riwo.core)
add_riwo_test(core.jthread core/jthread.cpp riwo.core)

# The native standard-library implementation is trusted. Force the fallback so
# this target always exercises Riwo's compatibility implementation.
target_compile_definitions(riwo.test.core.jthread PRIVATE
	RIWO_HAS_STD_JTHREAD=0
)
add_riwo_test(core.public-api core/public_api.cpp riwo.core)

if (RIWO_BUILD_CORO)
	add_riwo_test(coro coro/basic.cpp riwo.coro)
endif ()

if (RIWO_BUILD_SYSTEM)
	add_riwo_test(system system/basic.cpp riwo.system)
	add_riwo_test(system.process system/process.cpp riwo.system)

	add_library(riwo.test.system.library-fixture SHARED system/library_fixture.cpp)
	riwo_enable_strict_warnings(riwo.test.system.library-fixture)

	set_target_properties(riwo.test.system.library-fixture PROPERTIES
		PREFIX ""
		RUNTIME_OUTPUT_DIRECTORY ${RIWO_OUTPUT_DIR}/bin
		LIBRARY_OUTPUT_DIRECTORY ${RIWO_OUTPUT_DIR}/bin
	)
	set(library_fixture_args $<TARGET_FILE:riwo.test.system.library-fixture>)

	if (CMAKE_SYSTEM_NAME STREQUAL "Linux")
		add_library(riwo.test.system.library-unresolved SHARED system/library_fixture.cpp)
		riwo_enable_strict_warnings(riwo.test.system.library-unresolved)

		target_compile_definitions(riwo.test.system.library-unresolved PRIVATE RIWO_TEST_UNRESOLVED_SYMBOL)
		list(APPEND library_fixture_args $<TARGET_FILE:riwo.test.system.library-unresolved>)
	endif ()

	add_riwo_test(system.library system/library.cpp riwo.system ${library_fixture_args})
	add_dependencies(riwo.test.system.library riwo.test.system.library-fixture)

	if (TARGET riwo.test.system.library-unresolved)
		add_dependencies(riwo.test.system.library riwo.test.system.library-unresolved)
		target_compile_definitions(riwo.test.system.library PRIVATE RIWO_TEST_UNRESOLVED_SYMBOL)
	endif ()
endif ()

if (RIWO_BUILD_CRYPTO)
	add_riwo_test(crypto crypto/basic.cpp riwo.crypto)
endif ()

if (RIWO_BUILD_HTTP)
	add_riwo_test(http.public-api http/public_api.cpp riwo.http)
	add_riwo_test(http.protocol-api http/protocol_api.cpp riwo.http)
	add_riwo_test(http.transport-extension http/transport_extension.cpp riwo.http)
	add_riwo_test(http.body http/body.cpp riwo.http)
	add_riwo_test(http.http1 http/http1.cpp riwo.http)
	add_riwo_test(http.session-pool http/session_pool.cpp riwo.http)

	# Static builds expose the private implementation to the test through the
	# archive. Shared builds cannot reach that hidden implementation, so only
	# those builds compile a private copy. Its default factory deliberately
	# remains imported from the shared library.
	if (NOT RIWO_BUILD_STATIC)
		target_sources(riwo.test.http.session-pool PRIVATE
			${PROJECT_SOURCE_DIR}/riwo/http/client/detail/session_pool.cpp
		)
	endif ()

	# This white-box test owns a private implementation copy so it does not
	# reach across the shared-library boundary for hidden symbols.
	add_riwo_test(http.preface-internal http/preface.cpp riwo.http)
	target_sources(riwo.test.http.preface-internal PRIVATE
		${PROJECT_SOURCE_DIR}/riwo/http/transport/preface.cpp
	)
	if (TARGET Riwo::http_nghttp2)
		add_riwo_test(http.http2-client http/http2_client.cpp riwo.http)
		target_link_libraries(riwo.test.http.http2-client PRIVATE
			Riwo::http_nghttp2
		)
		add_riwo_test(http.http2-server http/http2_server.cpp riwo.http)
	endif ()

	add_riwo_test(http.application http/application.cpp riwo.http)
	add_riwo_test(http.compatibility http/compatibility.cpp riwo.http)
	add_riwo_test(http.reliability http/reliability.cpp riwo.http)
	add_riwo_test(http.regressions http/regressions.cpp riwo.http)
endif ()

if (RIWO_BUILD_WEBSOCKET)
	add_riwo_test(websocket.public-api websocket/public_api.cpp riwo.websocket)
	add_riwo_test(websocket.protocol websocket/protocol.cpp riwo.websocket)
	add_riwo_test(websocket.stream websocket/stream.cpp riwo.websocket)
	add_riwo_test(websocket.reliability websocket/reliability.cpp riwo.websocket)
	add_riwo_test(websocket.client-server websocket/client_server.cpp riwo.websocket)
endif ()

if (RIWO_BUILD_MSGBUS)
	add_riwo_test(msgbus msgbus/main.cpp riwo.msgbus)
	target_sources(riwo.test.msgbus PRIVATE
		msgbus/extension.cpp
		msgbus/local.cpp
		msgbus/operations.cpp
		msgbus/simple.cpp
		msgbus/topic_state.cpp
		msgbus/udp.cpp
	)
endif ()

if (RIWO_BUILD_TOOLKIT)
	add_riwo_test(toolkit toolkit/basic.cpp riwo.toolkit)
	add_riwo_test(toolkit.runtime toolkit/runtime.cpp riwo.toolkit)

	# The module registry has one lifecycle per process.
	add_riwo_test(toolkit.modules toolkit/modules.cpp riwo.toolkit --case rollback --repeat 1)

	foreach (scenario shutdown cycle deinit-only)
		add_riwo_ctest(riwo.toolkit.modules.${scenario}
			$<TARGET_FILE:riwo.test.toolkit.modules> --case ${scenario} --repeat 1
		)
		configure_riwo_functional_test(riwo.toolkit.modules.${scenario})
	endforeach ()

	add_riwo_test(toolkit.facilities toolkit/facilities.cpp riwo.toolkit)
endif ()

# Network loopback tests remain the dependency-free baseline. When an
# independent implementation is already available in the build environment,
# add interoperability checks without downloading anything at configure time.
find_package(Python3 3.8 QUIET COMPONENTS Interpreter)

if (Python3_Interpreter_FOUND AND NOT CMAKE_CROSSCOMPILING)
	if (RIWO_BUILD_MSGBUS AND (WIN32 OR UNIX))
		add_riwo_test_program(riwo.test.msgbus.ipc-peer msgbus/ipc_peer.cpp riwo.msgbus)

		set(msgbus_ipc_runner
			${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/msgbus/ipc.py
			$<TARGET_FILE:riwo.test.msgbus.ipc-peer>
		)
		add_riwo_ctest(riwo.msgbus.shm ${msgbus_ipc_runner} shm)
		configure_riwo_functional_test(riwo.msgbus.shm)

		get_directory_property(msgbus_dbus_enabled
			DIRECTORY "${PROJECT_SOURCE_DIR}/riwo/msgbus" DEFINITION RIWO_MSGBUS_DBUS_ENABLED
		)
		if (msgbus_dbus_enabled)
			find_program(RIWO_TEST_DBUS_RUN_SESSION NAMES dbus-run-session)

			if (RIWO_TEST_DBUS_RUN_SESSION)
				add_riwo_ctest(riwo.msgbus.dbus
					${RIWO_TEST_DBUS_RUN_SESSION} -- ${msgbus_ipc_runner} dbus
				)
				configure_riwo_functional_test(riwo.msgbus.dbus)
			endif ()
		endif ()
	endif ()

	if (RIWO_BUILD_HTTP)
		find_program(RIWO_TEST_HTTP_CURL_EXECUTABLE NAMES curl)

		if (RIWO_TEST_HTTP_CURL_EXECUTABLE)
			set(riwo_http_interop_backend curl)
			set(riwo_http_interop_arguments
				--curl ${RIWO_TEST_HTTP_CURL_EXECUTABLE}
			)
		else ()
			set(riwo_http_interop_backend python-stdlib)
			set(riwo_http_interop_arguments)
		endif ()

		add_riwo_test_program(riwo.test.http.interop-peer
			http/interop_peer.cpp riwo.http
		)
		add_riwo_ctest(riwo.http.interop
			${Python3_EXECUTABLE}
			${CMAKE_CURRENT_SOURCE_DIR}/interop/http_interop.py
			--peer $<TARGET_FILE:riwo.test.http.interop-peer>
			--backend ${riwo_http_interop_backend}
			${riwo_http_interop_arguments}
		)
		configure_riwo_functional_test(riwo.http.interop)
		set_property(TEST riwo.http.interop APPEND PROPERTY
			LABELS interop external
		)
		message(STATUS
			"${PRO_NAME}: HTTP interoperability backend: "
			"${riwo_http_interop_backend}"
		)
	endif ()

	if (RIWO_BUILD_WEBSOCKET)
		find_program(RIWO_TEST_NODE_EXECUTABLE NAMES node nodejs)

		set(riwo_websocket_interop_backend "")
		set(riwo_websocket_interop_arguments)

		if (RIWO_TEST_NODE_EXECUTABLE)
			execute_process (
				COMMAND ${RIWO_TEST_NODE_EXECUTABLE} -p "require.resolve('ws')"
				RESULT_VARIABLE riwo_node_ws_result
				OUTPUT_VARIABLE riwo_node_ws_module
				OUTPUT_STRIP_TRAILING_WHITESPACE
				ERROR_QUIET
			)
			if (riwo_node_ws_result EQUAL 0)
				set(riwo_websocket_interop_backend node-ws)
				set(riwo_websocket_interop_arguments
					--node ${RIWO_TEST_NODE_EXECUTABLE}
					--node-ws-module ${riwo_node_ws_module}
					--node-helper
					${CMAKE_CURRENT_SOURCE_DIR}/interop/websocket_node_ws.js
				)
			endif ()
		endif ()

		if (NOT riwo_websocket_interop_backend)
			execute_process (
				COMMAND ${Python3_EXECUTABLE} -c
					"import websockets; assert hasattr(websockets, 'connect')"
				RESULT_VARIABLE riwo_python_websockets_result
				OUTPUT_QUIET ERROR_QUIET
			)
			if (riwo_python_websockets_result EQUAL 0)
				set(riwo_websocket_interop_backend python-websockets)
			endif ()
		endif ()

		if (NOT riwo_websocket_interop_backend)
			execute_process (
				COMMAND ${Python3_EXECUTABLE} -c
					"import websocket; assert hasattr(websocket, 'create_connection')"
				RESULT_VARIABLE riwo_python_websocket_client_result
				OUTPUT_QUIET ERROR_QUIET
			)
			if (riwo_python_websocket_client_result EQUAL 0)
				set(riwo_websocket_interop_backend python-websocket-client)
			endif ()
		endif ()

		if (NOT riwo_websocket_interop_backend)
			find_program(RIWO_TEST_WSCAT_EXECUTABLE NAMES wscat)

			if (RIWO_TEST_WSCAT_EXECUTABLE)
				set(riwo_websocket_interop_backend wscat)
				set(riwo_websocket_interop_arguments
					--wscat ${RIWO_TEST_WSCAT_EXECUTABLE}
				)
			endif ()
		endif ()

		if (riwo_websocket_interop_backend)
			add_riwo_test_program(riwo.test.websocket.interop-peer
				websocket/interop_peer.cpp riwo.websocket
			)
			add_riwo_ctest(riwo.websocket.interop
				${Python3_EXECUTABLE}
				${CMAKE_CURRENT_SOURCE_DIR}/interop/websocket_interop.py
				--peer $<TARGET_FILE:riwo.test.websocket.interop-peer>
				--backend ${riwo_websocket_interop_backend}
				${riwo_websocket_interop_arguments}
			)
			configure_riwo_functional_test(riwo.websocket.interop)

			set_property(TEST riwo.websocket.interop APPEND PROPERTY
				LABELS interop external
			)
			message(STATUS
				"${PRO_NAME}: WebSocket interoperability backend: ${riwo_websocket_interop_backend}"
			)
		else ()
			message(STATUS
				"${PRO_NAME}: No external WebSocket client found; using Riwo loopback tests."
			)
		endif ()
	endif ()
else ()
	if (CMAKE_CROSSCOMPILING)
		message(STATUS
			"${PRO_NAME}: External interoperability tests disabled while cross-compiling; using Riwo loopback tests."
		)
	else ()
		message(STATUS
			"${PRO_NAME}: Python 3.8+ not found; using Riwo HTTP/WebSocket loopback tests."
		)
	endif ()
endif ()
