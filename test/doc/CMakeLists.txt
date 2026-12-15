# SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
# SPDX-License-Identifier: MIT

if (NOT CMAKE_CROSSCOMPILING)
	find_package(Python3 3.8 QUIET COMPONENTS Interpreter)
	if (Python3_Interpreter_FOUND)
		set(prefix_check "-DPYTHON=${Python3_EXECUTABLE}")
	endif ()
endif ()

set(doc_suites contract site browse inventory publication)
if (NOT RIWO_DOCS_HOST_TOOL)
	list(APPEND doc_suites incremental)
endif ()

foreach (suite IN LISTS doc_suites)
	set(test_name riwo.docs.${suite})

	add_riwo_ctest(${test_name} "${CMAKE_COMMAND}"
		"-DTOOL=$<TARGET_FILE:riwo.docs>"
		"-DCORE=$<TARGET_FILE:riwo.core>"
		"-DREPO=${PROJECT_SOURCE_DIR}"
		"-DSOURCE=${PROJECT_SOURCE_DIR}/doc/source"
		"-DINVENTORY_DIR=${RIWO_OUTPUT_DIR}/doc/api"
		"-DWORK=${RIWO_OUTPUT_DIR}/doc/test/${suite}"
		${prefix_check}
		-P "${CMAKE_CURRENT_SOURCE_DIR}/${suite}.cmake"
	)
	set_tests_properties(${test_name} PROPERTIES LABELS docs)
endforeach ()
