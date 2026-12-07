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
