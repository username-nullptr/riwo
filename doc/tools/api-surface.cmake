# SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
# SPDX-License-Identifier: MIT

cmake_minimum_required(VERSION 3.23)

# cmake [-DREPO=...] [-DSDK=installed-prefix] [-DOUTPUT=api-headers.json] -P doc/tools/api-surface.cmake
# Other documentation tools read headers[].path, source, component and classification.
if (NOT DEFINED REPO)
	get_filename_component(REPO "${CMAKE_CURRENT_LIST_DIR}/../.." ABSOLUTE)
endif ()


function(require_same expected actual label)
	set(missing ${expected})
	set(extra ${actual})

	if (actual)
		list(REMOVE_ITEM missing ${actual})
	endif ()

	if (expected)
		list(REMOVE_ITEM extra ${expected})
	endif ()

	if (missing OR extra)
		message(FATAL_ERROR "${label}: missing [${missing}], unexpected [${extra}]")
	endif ()
endfunction()


# Read just the header-install statements. Support the FILES and DIRECTORY
# forms used by this project and reject unfamiliar syntax for manual review.
function(header_install_rules script base)
	file(READ "${REPO}/${script}" contents)

	string(REGEX REPLACE "#[^\n]*" "" contents "${contents}")
	string(REGEX MATCHALL
		"install[ \t\r\n]*\\([ \t\r\n]*(FILES|DIRECTORY)[ \t\r\n]+[^)]*\\)" commands "${contents}"
	)
	foreach (command IN LISTS commands)
		if (NOT command MATCHES "\\$\\{CMAKE_INSTALL_INCLUDEDIR\\}")
			continue()
		endif ()

		string(REGEX REPLACE "^install[ \t\r\n]*\\(|\\)$" "" command "${command}")
		separate_arguments(args UNIX_COMMAND "${command}")

		list(POP_FRONT args mode)
		list(FIND args DESTINATION pos)

		if (pos LESS 1)
			message(FATAL_ERROR "Expected header install DESTINATION in ${script}: ${command}")
		endif ()

		list(SUBLIST args 0 ${pos} inputs)
		math(EXPR pos "${pos} + 1")

		list(SUBLIST args ${pos} -1 options)
		list(POP_FRONT options dest)

		string(REGEX REPLACE "^\\$\\{CMAKE_INSTALL_INCLUDEDIR\\}/?" "" dest "${dest}")

		if (mode STREQUAL "FILES")
			if (options)
				message(FATAL_ERROR "Review new install(FILES) options in ${script}: ${options}")
			endif ()

			foreach (input IN LISTS inputs)
				if (input MATCHES "^\\$\\{RIWO_[A-Z_]*CONFIG_INCLUDE\\}/(.+)$")
					set(source "${CMAKE_MATCH_1}.in")
				else ()
					cmake_path(ABSOLUTE_PATH input BASE_DIRECTORY "${REPO}/${base}" NORMALIZE OUTPUT_VARIABLE absolute)
					file(RELATIVE_PATH source "${REPO}" "${absolute}")
				endif ()

				if (NOT EXISTS "${REPO}/${source}")
					message(FATAL_ERROR "Missing installed header source: ${source} (${script})")
				endif ()

				get_filename_component(name "${input}" NAME)
				cmake_path(APPEND dest "${name}" OUTPUT_VARIABLE path)

				list(APPEND installed "${path}")
				set("source_${path}" "${source}" PARENT_SCOPE)
			endforeach ()

		else ()
			list(POP_FRONT options matching)
			if (NOT inputs STREQUAL "./" OR NOT matching STREQUAL "FILES_MATCHING")
				message(FATAL_ERROR "Review new install(DIRECTORY) in ${script}: ${command}")
			endif ()

			set(globs)
			set(exclusions)

			while(options)
				list(POP_FRONT options form pattern)
				if (options)
					list(GET options 0 next)
				else ()
					set(next "")
				endif ()

				if (next STREQUAL "EXCLUDE")
					list(POP_FRONT options)

					if (form STREQUAL "PATTERN" AND pattern MATCHES "^[A-Za-z0-9_.-]+$")
						string(REPLACE "." "[.]" pattern "${pattern}")
						set(pattern "/${pattern}(/|$)")

					elseif (NOT form STREQUAL "REGEX")
						message(FATAL_ERROR "Review new install exclusion in ${script}: ${pattern}")
					endif ()

					list(APPEND exclusions "${pattern}")

				elseif (form STREQUAL "PATTERN")
					list(APPEND globs "${REPO}/${base}/${pattern}")
				else ()
					message(FATAL_ERROR "Review new install match in ${script}: ${form} ${pattern}")
				endif ()
			endwhile()

			file(GLOB_RECURSE files RELATIVE "${REPO}/${base}" LIST_DIRECTORIES false ${globs})

			foreach (file IN LISTS files)
				set(include_file TRUE)

				foreach (pattern IN LISTS exclusions)
					if ("/${base}/${file}" MATCHES "${pattern}")
						set(include_file FALSE)
						break()
					endif ()
				endforeach ()

				if (include_file)
					set(path "${dest}/${file}")
					list(APPEND installed "${path}")
					set("source_${path}" "${base}/${file}" PARENT_SCOPE)
				endif ()
			endforeach ()
		endif ()
	endforeach ()

	set(installed "${installed}" PARENT_SCOPE)
endfunction()


# Discover component targets from the same module subdirectories as the library build.
file(STRINGS "${REPO}/riwo/CMakeLists.txt" subdirs REGEX "^[ \t]*add_subdirectory[ \t]*\\(")

foreach (line IN LISTS subdirs)
	if (NOT line MATCHES "add_subdirectory[ \t]*\\(([a-z0-9_]+)\\)")
		message(FATAL_ERROR "Review module discovery for: ${line}")
	endif ()

	set(component "${CMAKE_MATCH_1}")
	file(READ "${REPO}/riwo/${component}/CMakeLists.txt" module_cmake)

	if (NOT module_cmake MATCHES "set\\(target_name riwo[.]${component}\\)" OR
	   NOT module_cmake MATCHES "add_project\\(\\$\\{target_name\\}")
		message(FATAL_ERROR "Review export mapping for component ${component}")
	endif ()

	list(APPEND components "${component}")
endforeach ()

list(SORT components)
file(STRINGS "${REPO}/cmake/RiwoConfig.cmake.in" availability REGEX "^set\\(Riwo_[a-z0-9_]+_FOUND ")

set(package_components)

foreach (line IN LISTS availability)
	string(REGEX MATCH "Riwo_([a-z0-9_]+)_FOUND" match "${line}")
	list(APPEND package_components "${CMAKE_MATCH_1}")
endforeach ()

require_same("${components}" "${package_components}" "find_package components")

file(READ "${REPO}/cmake/provider.cmake" provider)
file(READ "${REPO}/cmake/project.cmake" project_rules)

if (NOT provider MATCHES "install\\(EXPORT RiwoTargets[^)]*NAMESPACE Riwo::" OR
	NOT project_rules MATCHES "EXPORT_NAME[ \t\r\n]+\\$\\{target_export_name\\}" OR
	NOT project_rules MATCHES "install\\(TARGETS[ \t\r\n]+\\$\\{target_name\\}[ \t\r\n]+EXPORT RiwoTargets")
	message(FATAL_ERROR "Review the component export mapping in cmake/project.cmake and cmake/provider.cmake")
endif ()

header_install_rules(CMakeLists.txt .)
header_install_rules(cmake/options.cmake .)

foreach (component IN LISTS components)
	header_install_rules("riwo/${component}/CMakeLists.txt" "riwo/${component}")
	list(APPEND required_exports "Riwo::${component}")
endforeach ()

list(REMOVE_DUPLICATES installed)
list(SORT installed)

# These headers consist of public include groups below the top-level umbrellas.
set(sub_umbrellas
	riwo/core/asio.h riwo/core/cxx.h riwo/core/operation.h
	riwo/http/body.h riwo/http/body/file.h riwo/http/client.h riwo/http/protocol.h
	riwo/http/server.h riwo/http/session.h riwo/http/transport.h riwo/msgbus/topic_state.h)
set(records)

foreach (path IN LISTS installed)
	set(source "${source_${path}}")
	set(component "")

	if (path MATCHES "^riwo/([a-z0-9_]+)(/|[.]h$)")
		set(component "${CMAKE_MATCH_1}")
	endif ()

	set(extra "")
	if (path STREQUAL "riwo.h" OR path STREQUAL "riwo/${component}.h" OR path IN_LIST sub_umbrellas)
		set(class umbrella)
		file(STRINGS "${REPO}/${source}" includes REGEX "^[ \t]*#[ \t]*include[ \t]*[<\"]riwo/")
		set(included)

		foreach (line IN LISTS includes)
			string(REGEX MATCH "[<\"](riwo/[^>\"]+)[>\"]" match "${line}")
			set(dependency "${CMAKE_MATCH_1}")

			if (NOT dependency IN_LIST installed)
				message(FATAL_ERROR "${source} includes an uninstalled header: ${dependency}")
			endif ()

			list(APPEND included "\"${dependency}\"")
		endforeach ()

		list(JOIN included ", " included)
		set(extra ", \"includes\": [${included}]")

	elseif (source MATCHES "[.]in$")
		set(class generated)
	elseif (path MATCHES "/detail/|[.]ipp$|^riwo/msgbus/backend/udp/(endpoint|reassembly|wire)[.]h$")
		set(class internal)
	else ()
		set(class public)
	endif ()

	list(APPEND records "    {\"path\": \"${path}\", \"source\": \"${source}\", \"component\": \"${component}\", \"classification\": \"${class}\"${extra}}")
endforeach ()

list(JOIN records ",\n" headers_json)

# add_project exports the canonical component name. Bundled/provider
# adapters and the optional sanitizer runtime also occur in RiwoTargets.
set(target_records)

foreach (component IN LISTS components)
	list(APPEND target_records "    {\"component\": \"${component}\", \"target\": \"Riwo::${component}\", \"source\": \"riwo/${component}/CMakeLists.txt\"}")
endforeach ()

list(JOIN target_records ",\n" targets_json)
set(dependencies)

foreach (script IN ITEMS 3rd_party/CMakeLists.txt cmake/test.cmake)
	file(READ "${REPO}/${script}" target_cmake)
	string(REGEX MATCHALL "install\\(TARGETS[ \t\r\n]+riwo[.][a-z.]+[ \t\r\n]+EXPORT[ \t\r\n]+RiwoTargets[ \t\r\n]*\\)" adapters "${target_cmake}")

	foreach (adapter IN LISTS adapters)
		string(REGEX MATCH "riwo[.][a-z.]+" source_target "${adapter}")

		if (NOT target_cmake MATCHES "set_target_properties\\(${source_target}[ \t\r\n]+PROPERTIES[ \t\r\n]+EXPORT_NAME[ \t\r\n]+([a-z_]+)")
			message(FATAL_ERROR "Review export name for ${source_target}")
		endif ()

		set(target "Riwo::${CMAKE_MATCH_1}")

		if (target STREQUAL "Riwo::sanitizer")
			set(condition "sanitizer-enabled builds")
			list(APPEND optional_exports "${target}")

		elseif (target STREQUAL "Riwo::spdlog")
			set(condition "toolkit component")
			list(APPEND required_exports "${target}")

		elseif (target STREQUAL "Riwo::asio")
			set(condition "core component")
			list(APPEND required_exports "${target}")
		else ()
			message(FATAL_ERROR "Classify new exported dependency target: ${target}")
		endif ()

		list(APPEND dependencies "    {\"target\": \"${target}\", \"condition\": \"${condition}\", \"source\": \"${script}\"}")
	endforeach ()
endforeach ()

list(SORT dependencies)
list(JOIN dependencies ",\n" deps_json)

set(result "{\n  \"contract_version\": 1,\n  \"component_targets\": [\n${targets_json}\n  ],\n  \"dependency_targets\": [\n${deps_json}\n  ],\n  \"headers\": [\n${headers_json}\n  ]\n}\n")

if (DEFINED SDK AND NOT SDK STREQUAL "")
	get_filename_component(SDK "${SDK}" ABSOLUTE)
	file(GLOB_RECURSE sdk_headers RELATIVE "${SDK}/include" LIST_DIRECTORIES false "${SDK}/include/riwo/*")

	if (EXISTS "${SDK}/include/riwo.h")
		list(APPEND sdk_headers riwo.h)
	endif ()

	require_same("${installed}" "${sdk_headers}" "Installed Riwo headers")
	file(GLOB_RECURSE exports LIST_DIRECTORIES false "${SDK}/RiwoTargets.cmake")
	list(LENGTH exports count)

	if (NOT count EQUAL 1)
		message(FATAL_ERROR "Expected one RiwoTargets.cmake in installed SDK: ${SDK}")
	endif ()

	file(STRINGS "${exports}" declarations REGEX "^add_(library|executable)\\(Riwo::")
	set(imports)

	foreach (declaration IN LISTS declarations)
		string(REGEX MATCH "Riwo::[^ \t)]+" target "${declaration}")

		if (NOT target IN_LIST optional_exports)
			list(APPEND imports "${target}")
		endif ()
	endforeach ()

	require_same("${required_exports}" "${imports}" "Installed all-module Riwo exports")
endif ()

if (OUTPUT)
	file(CONFIGURE OUTPUT "${OUTPUT}" CONTENT "${result}" @ONLY NEWLINE_STYLE LF)
endif ()

list(LENGTH installed count)
message(STATUS "Verified ${count} Riwo headers")
