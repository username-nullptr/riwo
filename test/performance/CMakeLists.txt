# SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
# SPDX-License-Identifier: MIT

if (RIWO_TEST_LOCK_FREE_SIZE)
	add_riwo_performance_test(lock-free-queue lock_free_queue.cpp riwo.core)
endif ()

add_riwo_performance_test(core core.cpp riwo.core)
add_riwo_performance_test(mutex mutex.cpp riwo.core)

if (RIWO_BUILD_CORO)
	add_riwo_performance_test(coro coro.cpp riwo.coro)
endif ()

if (RIWO_BUILD_CRYPTO)
	add_riwo_performance_test(crypto crypto.cpp riwo.crypto)
endif ()

if (RIWO_BUILD_HTTP)
	add_riwo_performance_test(http http.cpp riwo.http --case "HTTP loopback throughput")
	set(http_benchmark riwo.test.performance.http)

	add_riwo_performance_ctest(http.concurrent ${http_benchmark}
		--case "HTTP concurrent loopback throughput"
	)
	add_riwo_performance_ctest(http.protocol ${http_benchmark}
		--case "HTTP protocol hot paths"
	)
	if (RIWO_HTTP_HTTP2_SUPPORT)
		add_riwo_performance_ctest(http.http2 ${http_benchmark}
			--case "HTTP HTTP/2 loopback throughput"
		)
		add_riwo_performance_ctest(http.http2.multiplexed ${http_benchmark}
			--case "HTTP HTTP/2 multiplexed throughput"
		)
	endif ()

	if (RIWO_HTTP_ZLIB_SUPPORT)
		add_riwo_performance_ctest(http.compression ${http_benchmark}
			--case "HTTP compression hot path"
		)
		add_riwo_performance_ctest(http.compression.policy ${http_benchmark}
			--case "HTTP compression policy"
		)
	endif ()
endif ()

if (RIWO_BUILD_WEBSOCKET)
	add_riwo_performance_test(websocket websocket.cpp riwo.websocket)
endif ()

if (RIWO_BUILD_MSGBUS)
	add_riwo_performance_test(msgbus msgbus.cpp riwo.msgbus)

	if (WIN32 OR UNIX)
		add_riwo_performance_test(msgbus.ipc msgbus_ipc.cpp riwo.msgbus
			--case "IPC local baseline" --case "shared memory IPC performance"
		)
		get_directory_property(msgbus_dbus_enabled
			DIRECTORY "${PROJECT_SOURCE_DIR}/riwo/msgbus" DEFINITION RIWO_MSGBUS_DBUS_ENABLED
		)
		if (msgbus_dbus_enabled AND NOT CMAKE_CROSSCOMPILING)
			find_program(RIWO_TEST_DBUS_RUN_SESSION NAMES dbus-run-session)

			if (RIWO_TEST_DBUS_RUN_SESSION)
				add_riwo_performance_ctest(msgbus.dbus ${RIWO_TEST_DBUS_RUN_SESSION} --
					$<TARGET_FILE:riwo.test.performance.msgbus.ipc> --case "D-Bus IPC performance"
				)
			endif ()
		endif ()
	endif ()
endif ()

if (RIWO_BUILD_TOOLKIT)
	add_riwo_performance_test(logger logger.cpp riwo.toolkit)
	add_riwo_performance_test(signal-slot signal_slot.cpp riwo.toolkit)
endif ()
