# SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
# SPDX-License-Identifier: MIT

cmake_minimum_required(VERSION 3.23)

# cmake -DBUILD=<configured Riwo build> [-DCONFIG=Release] -P doc/tools/examples.cmake
# Configure all documented modules, examples and OpenSSL before running this gate.
# CMAKE_BUILD_PARALLEL_LEVEL controls compilation. Examples can start servers or
# require device access, so this gate compiles and links them without running them.
get_filename_component(repo "${CMAKE_CURRENT_LIST_DIR}/../.." ABSOLUTE)

if (NOT DEFINED SOURCE)
	set(SOURCE "${repo}/doc/source")
endif ()

if (NOT DEFINED BUILD OR NOT EXISTS "${BUILD}/CMakeCache.txt")
	message(FATAL_ERROR "Set BUILD to a configured Riwo project build directory.")
endif ()

cmake_path(ABSOLUTE_PATH BUILD NORMALIZE)
set(api_dir "${BUILD}/.cmake/api/v1")

file(MAKE_DIRECTORY "${api_dir}/query/client-riwo-docs")
file(WRITE "${api_dir}/query/client-riwo-docs/codemodel-v2" "")

execute_process(COMMAND "${CMAKE_COMMAND}" -S "${repo}" -B "${BUILD}"
	COMMAND_ERROR_IS_FATAL ANY
)

file(GLOB indexes "${api_dir}/reply/index-*.json")

list(SORT indexes ORDER DESCENDING)
list(GET indexes 0 latest_index)

file(READ "${latest_index}" index)
string(JSON model_file GET "${index}" reply client-riwo-docs codemodel-v2 jsonFile)

file(READ "${api_dir}/reply/${model_file}" model)
string(JSON config_count LENGTH "${model}" configurations)

math(EXPR config_last "${config_count} - 1")

if (config_count GREATER 1 AND NOT DEFINED CONFIG)
	message(FATAL_ERROR "Set CONFIG to the multi-configuration build to check (e.g. Release).")
endif ()

foreach (i RANGE 0 ${config_last})
	string(JSON name GET "${model}" configurations ${i} name)

	if (NOT DEFINED CONFIG OR name STREQUAL CONFIG)
		string(JSON targets GET "${model}" configurations ${i} targets)
		string(JSON directories GET "${model}" configurations ${i} directories)

		set(CONFIG "${name}")
		break()
	endif ()
endforeach ()

if (NOT DEFINED targets)
	message(FATAL_ERROR "Configuration '${CONFIG}' is unavailable in ${BUILD}.")
endif ()

# Match IDs using the codemodel's name-to-ID mapping. CMake's target IDs
# are opaque, and the dependency list may include transitive libraries.
string(JSON target_count LENGTH "${targets}")
math(EXPR target_last "${target_count} - 1")

foreach (i RANGE 0 ${target_last})
	string(JSON name GET "${targets}" ${i} name)
	string(JSON target_id GET "${targets}" ${i} id)

	set("id_${name}" "${target_id}")

	string(JSON dir_index GET "${targets}" ${i} directoryIndex)
	string(JSON source_dir GET "${directories}" ${dir_index} source)

	if (source_dir MATCHES "^examples(/|$)")
		string(JSON target_file GET "${targets}" ${i} jsonFile)

		file(READ "${api_dir}/reply/${target_file}" definition)
		string(JSON type GET "${definition}" type)

		if (type STREQUAL "EXECUTABLE")
			set("file_${name}" "${target_file}")
			list(APPEND executables "${name}")
		endif ()
	endif ()
endforeach ()


function(check_example example)
	string(JSON target GET "${example}" target)
	string(JSON source GET "${example}" source)

	if (NOT target IN_LIST executables)
		message(FATAL_ERROR "${target} is not an enabled example executable. Configure all documented modules, RIWO_BUILD_EXAMPLES and RIWO_OPENSSL_SUPPORT.")
	endif ()

	string(JSON module GET "${example}" module)
	string(TOLOWER "${module}" component)

	if (component STREQUAL "coroutine")
		set(component "coro")
	endif ()

	if (NOT target MATCHES "^riwo[.]example[.]([^.]+)[.]" OR NOT CMAKE_MATCH_1 STREQUAL component)
		message(FATAL_ERROR "${target} does not belong to its documented module ${module}.")
	endif ()

	file(READ "${api_dir}/reply/${file_${target}}" definition)
	string(JSON count LENGTH "${definition}" sources)

	math(EXPR last "${count} - 1")

	foreach (i RANGE 0 ${last})
		string(JSON path GET "${definition}" sources ${i} path)
		string(JSON group ERROR_VARIABLE error GET "${definition}" sources ${i} compileGroupIndex)

		if (path STREQUAL source AND NOT error)
			set(compiled TRUE)
			break()
		endif ()
	endforeach ()

	if (NOT compiled)
		message(FATAL_ERROR "${target} does not compile its documented source ${source}.")
	endif ()

	string(JSON count LENGTH "${definition}" dependencies)
	math(EXPR last "${count} - 1")

	foreach (i RANGE 0 ${last})
		string(JSON dep_id GET "${definition}" dependencies ${i} id)
		list(APPEND dependencies "${dep_id}")
	endforeach ()

	string(JSON count LENGTH "${example}" dependencies)
	math(EXPR last "${count} - 1")

	foreach (i RANGE 0 ${last})
		string(JSON dep GET "${example}" dependencies ${i})

		if (dep STREQUAL "OpenSSL")
			string(JSON compiler_group GET "${definition}" compileGroups ${group})
			string(JSON count LENGTH "${compiler_group}" defines)

			math(EXPR define_last "${count} - 1")
			foreach (j RANGE 0 ${define_last})
				string(JSON define GET "${compiler_group}" defines ${j} define)

				if (define STREQUAL "RIWO_OPENSSL_SUPPORT=1")
					set(tls_enabled TRUE)
					break()
				endif ()
			endforeach ()

			if (NOT tls_enabled)
				message(FATAL_ERROR "${target} requires OpenSSL support.")
			endif ()

		elseif (NOT "${id_${dep}}" IN_LIST dependencies)
			message(FATAL_ERROR "${target} is missing documented dependency ${dep}.")
		endif ()
	endforeach ()
endfunction()


file(READ "${SOURCE}/shared/examples.json" catalog)
string(JSON count LENGTH "${catalog}" examples)

if (count EQUAL 0)
	message(FATAL_ERROR "The documentation example catalog is empty.")
endif ()

math(EXPR last "${count} - 1")

foreach (i RANGE 0 ${last})
	string(JSON example GET "${catalog}" examples ${i})
	check_example("${example}")

	string(JSON target GET "${example}" target)
	if (target IN_LIST documented)
		message(FATAL_ERROR "Duplicate documented example target ${target}.")
	endif ()

	list(APPEND documented "${target}")
endforeach ()

list(REMOVE_ITEM executables ${documented})

if (executables)
	message(FATAL_ERROR "Example executables missing from the catalog: ${executables}")
endif ()

file(READ "${SOURCE}/shared/api-manifest.json" manifest)
string(JSON count LENGTH "${manifest}" entities)

math(EXPR last "${count} - 1")

foreach (i RANGE 0 ${last})
	string(JSON probe GET "${manifest}" entities ${i} probe)

	if (NOT probe IN_LIST documented)
		message(FATAL_ERROR "API probe ${probe} has no documented executable target.")
	endif ()

	list(APPEND probes "${probe}")
endforeach ()

list(REMOVE_DUPLICATES probes)
list(LENGTH documented example_count)
list(LENGTH probes probe_count)

if (CONFIG)
	set(build_config --config "${CONFIG}")
endif ()

execute_process(COMMAND "${CMAKE_COMMAND}" --build "${BUILD}" ${build_config} --target ${documented}
	COMMAND_ERROR_IS_FATAL ANY
)
message(STATUS
	"Built ${example_count} documented examples, including ${probe_count} distinct API probes."
)
