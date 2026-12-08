# SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
# SPDX-License-Identifier: MIT

add_riwo_stress_test(core core.cpp riwo.core)
add_riwo_stress_test(core.jthread jthread.cpp riwo.core)

# Stress only the Riwo fallback, never the native standard-library type.
target_compile_definitions(riwo.test.stress.core.jthread PRIVATE
	RIWO_HAS_STD_JTHREAD=0
)
if (RIWO_BUILD_CORO)
	add_riwo_stress_test(coro coro.cpp riwo.coro)
endif ()

if (RIWO_BUILD_HTTP)
	add_riwo_stress_test(http http.cpp riwo.http)
endif ()

if (RIWO_BUILD_WEBSOCKET)
	add_riwo_stress_test(websocket websocket.cpp riwo.websocket)
endif ()

if (RIWO_BUILD_MSGBUS)
	add_riwo_stress_test(msgbus msgbus.cpp riwo.msgbus)
	add_riwo_stress_test(msgbus.topic_state msgbus_topic_state.cpp riwo.msgbus)

	if (WIN32 OR UNIX)
		add_riwo_stress_test(msgbus.shm msgbus_ipc.cpp riwo.msgbus
			--case "shared memory concurrent fanout"
			--case "shared memory ring overwrite and recovery"
		)
		get_directory_property(msgbus_dbus_enabled
			DIRECTORY "${PROJECT_SOURCE_DIR}/riwo/msgbus" DEFINITION RIWO_MSGBUS_DBUS_ENABLED
		)
		if (msgbus_dbus_enabled AND NOT CMAKE_CROSSCOMPILING)
			find_program(RIWO_TEST_DBUS_RUN_SESSION NAMES dbus-run-session)

			if (RIWO_TEST_DBUS_RUN_SESSION)
				add_riwo_stress_ctest(msgbus.dbus ${RIWO_TEST_DBUS_RUN_SESSION} --
					$<TARGET_FILE:riwo.test.stress.msgbus.shm> --case "D-Bus concurrent fanout"
				)
			endif ()
		endif ()

		if (NOT CMAKE_CROSSCOMPILING)
			find_package(Python3 3.8 QUIET COMPONENTS Interpreter)

			if (Python3_Interpreter_FOUND)
				add_riwo_test_program(riwo.test.stress.msgbus.load-peer msgbus_ipc_load.cpp riwo.msgbus)
				math(EXPR msgbus_messages_per_writer "5000 * ${RIWO_STRESS_SCALE}")

				set(msgbus_load_runner
					${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/msgbus_ipc_load.py
					$<TARGET_FILE:riwo.test.stress.msgbus.load-peer>
					--messages ${msgbus_messages_per_writer}
				)
				add_riwo_stress_ctest(msgbus.shm.load ${msgbus_load_runner} --backend shm)

				if (msgbus_dbus_enabled AND RIWO_TEST_DBUS_RUN_SESSION)
					add_riwo_stress_ctest(msgbus.dbus.load ${RIWO_TEST_DBUS_RUN_SESSION} --
						${msgbus_load_runner} --backend dbus
					)
				endif ()
			endif ()
		endif ()
	endif ()

	set(topic_state_conflict_rounds 128)
	if (RIWO_ENABLE_TEST_TSAN OR (MSVC AND RIWO_ENABLE_TEST_SANITIZERS))
		# Preserve the concurrent replica count within the default CTest timeout.
		set(topic_state_conflict_rounds 32)
	endif ()

	target_compile_definitions(riwo.test.stress.msgbus.topic_state PRIVATE
		RIWO_TOPIC_STATE_CONFLICT_ROUNDS=${topic_state_conflict_rounds}
	)
endif ()

if (RIWO_BUILD_TOOLKIT)
	add_riwo_stress_test(toolkit toolkit.cpp riwo.toolkit)
endif ()
