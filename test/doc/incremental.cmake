# SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
# SPDX-License-Identifier: MIT

cmake_minimum_required(VERSION 3.23)

string(RANDOM LENGTH 16 ALPHABET 0123456789abcdef nonce)
set(run "${WORK}/incremental-${nonce}")

set(src "${run}/source")
set(site "${run}/site")

file(COPY "${SOURCE}" DESTINATION "${run}")

# Exercise the real generator with just the landing and error pages.
foreach (manifest page-map api-manifest examples)
	set(path "${src}/shared/${manifest}.json")
	file(READ "${path}" contents)

	string(REGEX REPLACE "\"status\"[ \t\r\n]*:[ \t\r\n]*\"[^\"]+\"" [["status":"draft"]] contents "${contents}")
	file(WRITE "${path}" "${contents}")
endforeach ()

function(generate expected)
	execute_process(COMMAND "${CMAKE_COMMAND}" "-DTOOL=${TOOL}" "-DCORE=${CORE}"
		"-DREPO=${REPO}" "-DSOURCE=${src}" "-DINVENTORY_DIR=${INVENTORY_DIR}"
		"-DOUTPUT=${site}" "-DBASE_URL=${prefix}" -DPUBLISHED_ONLY=ON
		-P "${REPO}/doc/tools/generate-site.cmake"
		RESULT_VARIABLE code OUTPUT_VARIABLE stdout ERROR_VARIABLE stderr
	)
	if (expected STREQUAL "failure")
		if (code STREQUAL "0" OR NOT stderr MATCHES "ui.json")
			message(FATAL_ERROR "Expected an invalid UI file to fail the build: ${stdout}${stderr}")
		endif ()

	elseif (NOT code STREQUAL "0" OR NOT stdout MATCHES "${expected}")
		message(FATAL_ERROR "Expected '${expected}': ${stdout}${stderr}")
	endif ()
endfunction()

set(prefix /first/)
generate("Built documentation")
generate("up to date")

file(APPEND "${src}/assets/docs.css" "\n/* updated */\n")
generate("Built documentation")

file(READ "${src}/assets/docs.css" original_css)
file(READ "${site}/assets/docs.css" output_css)

if (NOT original_css STREQUAL output_css)
	message(FATAL_ERROR "Changed asset was not published")
endif ()

file(REMOVE "${site}/en/index.html")
generate("Built documentation")

if (NOT EXISTS "${site}/en/index.html")
	message(FATAL_ERROR "Deleted article was not restored")
endif ()

file(APPEND "${site}/assets/docs.css" "corrupt")
generate("Built documentation")

file(READ "${site}/assets/docs.css" repaired_css)
if (NOT original_css STREQUAL repaired_css)
	message(FATAL_ERROR "Corrupted output was not repaired")
endif ()

set(prefix /second/)
generate("Built documentation")

file(READ "${site}/404.html" error_page)
if (NOT error_page MATCHES "/second/404.html")
	message(FATAL_ERROR "Changed deployment prefix was not published")
endif ()

file(COPY_FILE "${src}/assets/ui.json" "${run}/original.json")
file(WRITE "${src}/assets/ui.json" "{")

generate("failure")

file(COPY_FILE "${run}/original.json" "${src}/assets/ui.json")
generate("up to date")

file(REMOVE_RECURSE "${run}")
