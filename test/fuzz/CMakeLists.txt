# SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
# SPDX-License-Identifier: MIT

function(add_riwo_fuzzer module name source library)
	cmake_parse_arguments(FUZZ "" "CORPUS;DICTIONARY" "" ${ARGN})
	set(target riwo.fuzz.${module}.${name})

	if (RIWO_FUZZER_STANDALONE)
		add_executable(${target} ${source}
			${CMAKE_CURRENT_SOURCE_DIR}/standalone_main.cpp
		)
	else ()
		add_executable(${target} ${source})
	endif ()

	riwo_enable_strict_warnings(${target})
	target_link_libraries(${target} PRIVATE ${library})

	if (MSVC)
		target_compile_options(${target} PRIVATE ${riwo_fuzzer_compile_flags})
		target_link_options(${target} PRIVATE ${riwo_fuzzer_link_options})

	elseif (RIWO_FUZZER_STANDALONE)
		target_compile_options(${target} PRIVATE
			-fsanitize=address,undefined
			-fno-omit-frame-pointer
			-fno-sanitize-recover=all
		)
		target_link_options(${target} PRIVATE
			-fsanitize=address,undefined
		)
	elseif (RIWO_FUZZER_RUNTIME_LIBRARIES)
		target_compile_options(${target} PRIVATE
			-fsanitize=fuzzer-no-link,address,undefined
			-fno-omit-frame-pointer
		)
		target_link_options(${target} PRIVATE
			-fsanitize=fuzzer-no-link,address,undefined
		)
		target_link_libraries(${target} PRIVATE ${RIWO_FUZZER_RUNTIME_LIBRARIES})
	else ()
		target_compile_options(${target} PRIVATE
			-fsanitize=fuzzer,address,undefined
			-fno-omit-frame-pointer
		)
		target_link_options(${target} PRIVATE
			-fsanitize=fuzzer,address,undefined
		)
	endif ()

	target_compile_definitions(${target} PRIVATE
		RIWO_FUZZ_MAX_LENGTH=${RIWO_FUZZ_MAX_LENGTH}
	)
	set_target_properties(${target} PROPERTIES
		RUNTIME_OUTPUT_DIRECTORY ${RIWO_OUTPUT_DIR}/fuzz
	)
	set(fuzzer_artifacts ${CMAKE_CURRENT_BINARY_DIR}/artifacts/${module}-${name})
	file(MAKE_DIRECTORY ${fuzzer_artifacts})

	if (FUZZ_CORPUS)
		set(fuzzer_corpus ${CMAKE_CURRENT_BINARY_DIR}/corpus/${module}-${name})
		file(MAKE_DIRECTORY ${fuzzer_corpus})

		file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/${FUZZ_CORPUS}/
			DESTINATION ${fuzzer_corpus}
		)
	endif ()

	if (RIWO_FUZZER_STANDALONE)
		if (NOT FUZZ_CORPUS)
			message(FATAL_ERROR
				"${PRO_NAME}: GNU fuzz target ${target} requires a corpus."
			)
		endif ()

		set(fuzzer_arguments
			--corpus=${fuzzer_corpus}
			--runs=${RIWO_FUZZ_SMOKE_RUNS}
			--seed=${RIWO_FUZZ_SEED}
			--max-len=${RIWO_FUZZ_MAX_LENGTH}
			--artifact=${fuzzer_artifacts}/last-input
		)
	else ()
		set(fuzzer_arguments
			-runs=${RIWO_FUZZ_SMOKE_RUNS}
			-seed=${RIWO_FUZZ_SEED}
			-max_len=${RIWO_FUZZ_MAX_LENGTH}
			-rss_limit_mb=${RIWO_FUZZ_RSS_LIMIT_MB}
			-timeout=${RIWO_FUZZ_TIMEOUT}
			-use_value_profile=1
			-print_final_stats=1
			-artifact_prefix=${fuzzer_artifacts}/
		)
		if (FUZZ_CORPUS)
			list(APPEND fuzzer_arguments ${fuzzer_corpus})
		endif ()

		if (FUZZ_DICTIONARY)
			list(APPEND fuzzer_arguments
				-dict=${CMAKE_CURRENT_SOURCE_DIR}/${FUZZ_DICTIONARY})
		endif ()
	endif ()

	add_riwo_ctest(${target} ${target} ${fuzzer_arguments})
	set(fuzzer_environment
		"ASAN_OPTIONS=detect_leaks=0:halt_on_error=1:abort_on_error=1"
	)
	if (NOT MSVC OR riwo_clang_cl_asan_options)
		list(APPEND fuzzer_environment
			"UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1"
		)
	endif ()

	if (RIWO_FUZZER_STANDALONE)
		set(fuzzer_labels "fuzz;fuzz-regression;sanitizer")
	else ()
		set(fuzzer_labels "fuzz;sanitizer")
	endif ()

	set_tests_properties(${target} PROPERTIES
		LABELS "${fuzzer_labels}"
		RUN_SERIAL TRUE
		TIMEOUT ${RIWO_FUZZ_SMOKE_TIMEOUT}
		ENVIRONMENT "${fuzzer_environment}"
	)
endfunction()


set(riwo_fuzz_libraries riwo.core riwo.crypto riwo.coro riwo.http riwo.websocket riwo.toolkit)
if (riwo_clang_cl_asan_options)
	# MS STL requires matching ASan container annotations across all archives.
	list(APPEND riwo_fuzz_libraries riwo.system riwo.msgbus)
endif ()

foreach (target IN LISTS riwo_fuzz_libraries)
	if (TARGET ${target})
		if (riwo_clang_cl_asan_options)
			target_compile_options(${target} PRIVATE -fsanitize=fuzzer-no-link,address,undefined /Zi)

		elseif (MSVC)
			target_compile_options(${target} PRIVATE
				/fsanitize=fuzzer
				/fsanitize=address
				/Zi
			)
			target_link_options(${target} PRIVATE
				/DEBUG
				/INCREMENTAL:NO
			)
		elseif (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
			target_compile_options(${target} PRIVATE
				-fsanitize=address,undefined
				-fno-omit-frame-pointer
				-fno-sanitize-recover=all
			)
			target_link_options(${target} PRIVATE
				-fsanitize=address,undefined
			)
		else ()
			target_compile_options(${target} PRIVATE
				-fsanitize=fuzzer-no-link,address,undefined
				-fno-omit-frame-pointer
			)
			target_link_options(${target} PRIVATE -fsanitize=address,undefined)
		endif ()
	endif ()
endforeach ()


add_riwo_fuzzer(core url core_url.cpp riwo.core
	CORPUS corpus/core DICTIONARY dictionaries/core.dict
)
add_riwo_fuzzer(core public-api core_public_api.cpp riwo.core
	CORPUS corpus/core DICTIONARY dictionaries/core.dict
)
add_riwo_fuzzer(core queue core_queue.cpp riwo.core
	CORPUS corpus/sequences DICTIONARY dictionaries/sequences.dict
)
if (RIWO_BUILD_CORO)
	add_riwo_fuzzer(coro sync-primitives coro_sync_primitives.cpp riwo.coro
		CORPUS corpus/sequences DICTIONARY dictionaries/sequences.dict
	)
endif ()

if (RIWO_BUILD_HTTP)
	add_riwo_fuzzer(http request-parser http_request_parser.cpp
		riwo.http
		CORPUS corpus/http-request DICTIONARY dictionaries/http.dict
	)
	add_riwo_fuzzer(http response-parser http_response_parser.cpp
		riwo.http
		CORPUS corpus/http-response DICTIONARY dictionaries/http.dict
	)
endif ()

if (RIWO_BUILD_WEBSOCKET)
	add_riwo_fuzzer(websocket frame-parser
		websocket_frame_parser.cpp riwo.websocket
		CORPUS corpus/websocket-frame DICTIONARY dictionaries/websocket.dict
	)
	add_riwo_fuzzer(websocket handshake-parser
		websocket_handshake_parser.cpp riwo.websocket
		CORPUS corpus/websocket-handshake DICTIONARY dictionaries/websocket.dict
	)
	add_riwo_fuzzer(websocket public-api
		websocket_public_api.cpp riwo.websocket
		CORPUS corpus/websocket-values DICTIONARY dictionaries/websocket.dict
	)
endif ()

if (RIWO_BUILD_TOOLKIT)
	add_riwo_fuzzer(toolkit ini toolkit_ini.cpp riwo.toolkit
		CORPUS corpus/ini DICTIONARY dictionaries/ini.dict
	)
	add_riwo_fuzzer(toolkit signal-sequence toolkit_signal_sequence.cpp riwo.toolkit
		CORPUS corpus/sequences DICTIONARY dictionaries/sequences.dict
	)
endif ()
