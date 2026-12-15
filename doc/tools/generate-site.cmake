# SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
# SPDX-License-Identifier: MIT

cmake_minimum_required(VERSION 3.23)

# Keep the cache outside the installed tree. Serialize the fingerprint and
# publish steps so concurrent configurations cannot pair different builds.
set(stamp "${OUTPUT}.sha256")
file(LOCK "${stamp}.lock" TIMEOUT 0)

set(args --repo-root "${REPO}" --source "${SOURCE}" --inventory-dir "${INVENTORY_DIR}"
	--output "${OUTPUT}" --base-url "${BASE_URL}")
if (PUBLISHED_ONLY)
	list(APPEND args --published-only)
endif ()
if (PREVIOUS)
	list(APPEND args --previous-source "${PREVIOUS}")
endif ()

function(fingerprint result)
	set(records "")
	foreach (path IN LISTS ARGN)
		if (IS_SYMLINK "${path}")
			# A link may point outside the scanned tree. Always rebuild in this case.
			set(${result} "" PARENT_SCOPE)
			return()
		elseif (IS_DIRECTORY "${path}")
			string(APPEND records "dir ${path}\n")
		else ()
			file(SHA256 "${path}" hash)
			string(APPEND records "${hash} ${path}\n")
		endif ()
	endforeach ()
	string(SHA256 digest "${records}")
	set(${result} "${digest}" PARENT_SCOPE)
endfunction()

function(site_fingerprint result)
	file(GLOB_RECURSE files LIST_DIRECTORIES true "${OUTPUT}/*")
	fingerprint(digest "${OUTPUT}" ${files})
	set(${result} "${digest}" PARENT_SCOPE)
endfunction()

# Discover added and removed snippet files on every build, including ones
# without a page yet. Validate repository links before reading their targets.
execute_process(COMMAND "${TOOL}" repo-inputs ${args}
	OUTPUT_VARIABLE paths ENCODING UTF-8 COMMAND_ERROR_IS_FATAL ANY)
string(REPLACE "\n" ";" paths "${paths}")
list(FILTER paths EXCLUDE REGEX "^$")
list(TRANSFORM paths PREPEND "${REPO}/")
file(GLOB_RECURSE inputs LIST_DIRECTORIES true "${SOURCE}/*")
file(GLOB_RECURSE snippets LIST_DIRECTORIES false "${REPO}/examples/*.cpp" "${REPO}/test/*.cpp")
list(APPEND inputs ${snippets} ${paths} "${TOOL}" "${CORE}" "${INVENTORY_DIR}/api-headers.json"
	"${CMAKE_CURRENT_LIST_FILE}")
if (PREVIOUS)
	file(GLOB_RECURSE previous_inputs LIST_DIRECTORIES true "${PREVIOUS}/*")
	list(APPEND inputs ${previous_inputs})
endif ()
list(REMOVE_DUPLICATES inputs)
fingerprint(sources ${inputs})
string(SHA256 key "${args}\n${sources}")

if (sources AND EXISTS "${stamp}" AND EXISTS "${OUTPUT}/.riwo-docs-site"
		AND NOT IS_SYMLINK "${OUTPUT}" AND NOT EXISTS "${OUTPUT}.generating")
	file(READ "${stamp}" cached)
	if (cached MATCHES "^${key} ")
		site_fingerprint(site)
		if (site AND cached STREQUAL "${key} ${site}\n")
			message(STATUS "Riwo HTML site is up to date")
			return()
		endif ()
	endif ()
endif ()

execute_process(COMMAND "${TOOL}" build ${args} COMMAND_ERROR_IS_FATAL ANY)
if (sources)
	site_fingerprint(site)
	if (site)
		file(WRITE "${stamp}" "${key} ${site}\n")
	endif ()
endif ()
