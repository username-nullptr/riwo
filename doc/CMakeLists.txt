# SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
# SPDX-License-Identifier: MIT

set(target_name riwo.docs)
set(RIWO_DOCS_OUTPUT_DIR "${RIWO_OUTPUT_DIR}/doc")

set(RIWO_DOCS_BASE_URL "/riwo/docs/" CACHE STRING
	"-- ${PRO_NAME}: Deployment path prefix for the static 404 page"
)
set(RIWO_DOCS_PREVIOUS_SOURCE "" CACHE PATH
	"-- ${PRO_NAME}: Previous doc/source tree for translation and URL checks"
)
set(RIWO_DOCS_PREVIOUS_PUBLICATION "" CACHE PATH
	"-- ${PRO_NAME}: Extracted versioned documentation publication to include"
)
option(RIWO_DOCS_PUBLISHED_ONLY
	"-- ${PRO_NAME}: Generate only published translations" OFF
)
set(RIWO_DOCS_HOST_TOOL "" CACHE FILEPATH
	"Host ${target_name} executable for a cross build"
)
if (RIWO_DOCS_HOST_TOOL)
	add_executable(${target_name} IMPORTED GLOBAL)
	set_target_properties(${target_name} PROPERTIES IMPORTED_LOCATION "${RIWO_DOCS_HOST_TOOL}")

elseif (CMAKE_CROSSCOMPILING)
	message(FATAL_ERROR
		"Build ${target_name} in a native Riwo build with RIWO_BUILD_DOCS=ON, "
		"then set RIWO_DOCS_HOST_TOOL to that executable."
	)
else ()
	add_executable(${target_name}
		tools/native/api_review.cpp
		tools/native/browse.cpp
		tools/native/browse_site.cpp
		tools/native/check.cpp
		tools/native/contract.cpp
		tools/native/declarations.cpp
		tools/native/inventory.cpp
		tools/native/json.cpp
		tools/native/main.cpp
		tools/native/markdown.cpp
		tools/native/progress.cpp
		tools/native/references.cpp
		tools/native/shell.cpp
	)
	target_link_libraries(${target_name} PRIVATE riwo.core)

	# Keep the generator next to the core DLL in shared Windows builds.
	set_target_properties(${target_name} PROPERTIES
		RUNTIME_OUTPUT_DIRECTORY "${RIWO_OUTPUT_DIR}/bin"
	)
	if (MSVC)
		target_compile_options(${target_name} PRIVATE /utf-8 /EHsc)
	elseif (MINGW)
		target_link_options(${target_name} PRIVATE -municode)
	endif ()
endif ()

set(docs_repo "${PROJECT_SOURCE_DIR}")
set(docs_site "${RIWO_DOCS_OUTPUT_DIR}/site")
set(docs_browse "${RIWO_DOCS_OUTPUT_DIR}/browse")
set(docs_inventory "${RIWO_DOCS_OUTPUT_DIR}/api")

set(docs_args
	--source "${CMAKE_CURRENT_SOURCE_DIR}/source"
	--repo-root "${docs_repo}"
	--inventory-dir "${docs_inventory}"
	--base-url "${RIWO_DOCS_BASE_URL}"
)
if (RIWO_DOCS_PREVIOUS_SOURCE)
	list(APPEND docs_args --previous-source "${RIWO_DOCS_PREVIOUS_SOURCE}")
endif ()

set(api_surface_script
	"${CMAKE_CURRENT_SOURCE_DIR}/tools/api-surface.cmake"
)
set(api_inventory_args
	--repo-root "${docs_repo}"
	--source "${CMAKE_CURRENT_SOURCE_DIR}/source"
	--inventory-dir "${docs_inventory}"
)
set(browse_args ${api_inventory_args} --output "${docs_browse}")

add_custom_target(riwo.docs.api.headers
	COMMAND "${CMAKE_COMMAND}" "-DREPO=${docs_repo}" "-DOUTPUT=${docs_inventory}/api-headers.json" -P "${api_surface_script}"
	BYPRODUCTS "${docs_inventory}/api-headers.json"
	COMMENT "Collecting installed headers and CMake exports" VERBATIM
)
add_dependencies(${target_name} riwo.docs.api.headers)

add_custom_target(riwo.docs.api.check
	COMMAND "$<TARGET_FILE:${target_name}>" inventory ${api_inventory_args} --require-complete-coverage
	DEPENDS ${target_name} riwo.docs.api.headers
	USES_TERMINAL
	COMMENT "Checking installed headers, CMake exports and API declaration candidates" VERBATIM
)
add_custom_target(riwo.docs.api.refresh
	COMMAND "$<TARGET_FILE:${target_name}>" inventory ${api_inventory_args} --write-inventory
	DEPENDS ${target_name} riwo.docs.api.headers
	COMMENT "Generating API declaration candidate snapshots for review" VERBATIM
)
add_custom_target(riwo.docs.api.coverage
	COMMAND "$<TARGET_FILE:${target_name}>" inventory ${api_inventory_args} --coverage-report
	DEPENDS ${target_name} riwo.docs.api.headers
	BYPRODUCTS "${docs_inventory}/API_COVERAGE.md"
	COMMENT "Summarizing API coverage by component" VERBATIM
)
if (RIWO_DOCS_PUBLISHED_ONLY)
	list(APPEND docs_args --published-only)
endif ()

list(APPEND docs_args --output "${docs_site}")

# A supplied host tool may have different runtime dependencies and commands.
if (RIWO_DOCS_HOST_TOOL)
	set(generate_site "$<TARGET_FILE:${target_name}>" build ${docs_args})
else ()
	set(generate_site "${CMAKE_COMMAND}"
		"-DTOOL=$<TARGET_FILE:${target_name}>" "-DCORE=$<TARGET_FILE:riwo.core>"
		"-DREPO=${docs_repo}" "-DSOURCE=${CMAKE_CURRENT_SOURCE_DIR}/source"
		"-DINVENTORY_DIR=${docs_inventory}" "-DOUTPUT=${docs_site}"
		"-DPREVIOUS=${RIWO_DOCS_PREVIOUS_SOURCE}" "-DBASE_URL=${RIWO_DOCS_BASE_URL}"
		"-DPUBLISHED_ONLY=${RIWO_DOCS_PUBLISHED_ONLY}"
		-P "${CMAKE_CURRENT_SOURCE_DIR}/tools/generate-site.cmake"
	)
endif ()

# Let Ninja stream generator progress while the site is being built and checked.
add_custom_target(riwo.docs.generate ALL
	COMMAND ${generate_site}
	DEPENDS riwo.docs.api.check
	USES_TERMINAL
	COMMENT "Generating the Riwo documentation site" VERBATIM
)
add_custom_target(riwo.docs.browse.refresh
	COMMAND "$<TARGET_FILE:${target_name}>" browse ${browse_args}
	DEPENDS ${target_name} riwo.docs.api.headers
	COMMENT "Generating the Riwo Markdown manual" VERBATIM
)
add_custom_target(riwo.docs.browse.check
	COMMAND "$<TARGET_FILE:${target_name}>" check-browse ${browse_args}
	DEPENDS ${target_name} riwo.docs.api.headers
	COMMENT "Checking the generated Markdown manual against its sources" VERBATIM
)
add_custom_target(riwo.docs.check
	COMMAND "$<TARGET_FILE:${target_name}>" check-browse ${browse_args}
	COMMAND "$<TARGET_FILE:${target_name}>" check ${docs_args}
	DEPENDS riwo.docs.generate riwo.docs.browse.refresh riwo.docs.api.coverage
	USES_TERMINAL
	COMMENT "Checking the Markdown and HTML manuals" VERBATIM
)
add_custom_target(riwo.docs.package
	COMMAND "${CMAKE_COMMAND}"
		"-DTOOL=$<TARGET_FILE:${target_name}>" "-DREPO=${docs_repo}" "-DSOURCE=${CMAKE_CURRENT_SOURCE_DIR}/source"
		"-DINVENTORY_DIR=${docs_inventory}"
		"-DOUTPUT=${RIWO_DOCS_OUTPUT_DIR}/publication" "-DBASE_URL=${RIWO_DOCS_BASE_URL}"
		"-DPREVIOUS=${RIWO_DOCS_PREVIOUS_PUBLICATION}" -P "${CMAKE_CURRENT_SOURCE_DIR}/tools/package-site.cmake"
	DEPENDS riwo.docs.check
	USES_TERMINAL
	COMMENT "Packaging the versioned Riwo documentation site" VERBATIM
)

install(DIRECTORY "${docs_site}/"
	DESTINATION "${CMAKE_INSTALL_DOCDIR}"
	COMPONENT Documentation
	PATTERN ".riwo-docs-site" EXCLUDE
)
