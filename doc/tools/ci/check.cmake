# SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
# SPDX-License-Identifier: MIT

cmake_minimum_required(VERSION 3.23)

# cmake -DBUILD_ROOT=build/doc-ci [-DSTAGE=site|examples|package] -P doc/tools/ci/check.cmake
get_filename_component(repo "${CMAKE_CURRENT_LIST_DIR}/../../.." ABSOLUTE)

if (NOT BUILD_ROOT)
	message(FATAL_ERROR "Set BUILD_ROOT to the documentation CI build directory")
endif ()

cmake_path(ABSOLUTE_PATH BUILD_ROOT NORMALIZE)

if (NOT DEFINED STAGE)
	set(STAGE all)
endif ()

if (NOT STAGE MATCHES "^(all|site|examples|package)$")
	message(FATAL_ERROR "Unknown CI stage '${STAGE}'")
endif ()

if (NOT CONFIG)
	set(CONFIG Release)
endif ()

set(docs "${BUILD_ROOT}/docs")
set(sdk "${BUILD_ROOT}/sdk")


function(run)
	execute_process(COMMAND ${ARGV} COMMAND_ERROR_IS_FATAL ANY)
endfunction()


if (STAGE MATCHES "^(all|site|package)$")
	if (PREVIOUS_SOURCE AND NOT EXISTS "${PREVIOUS_SOURCE}/shared/page-map.json")
		message(FATAL_ERROR "Missing baseline page map under PREVIOUS_SOURCE: ${PREVIOUS_SOURCE}")
	endif ()

	run("${CMAKE_COMMAND}" -Werror=dev -Werror=deprecated -S "${repo}" -B "${docs}"
		"-DCMAKE_BUILD_TYPE=${CONFIG}" -DBUILD_TESTING=ON -DRIWO_BUILD_DOCS=ON
		-DRIWO_BUILD_CORO=OFF -DRIWO_BUILD_CRYPTO=OFF -DRIWO_BUILD_SYSTEM=OFF
		-DRIWO_DOCS_PUBLISHED_ONLY=OFF
		"-DRIWO_DOCS_PREVIOUS_SOURCE=${PREVIOUS_SOURCE}"
		"-DRIWO_DOCS_PREVIOUS_PUBLICATION=${PREVIOUS_PUBLICATION}"
	)
endif ()

if (STAGE MATCHES "^(all|site)$")
	run("${CMAKE_COMMAND}"
		--build "${docs}"
		--config "${CONFIG}"
		--target riwo.docs.check
	)
	run("${CMAKE_COMMAND}"
		--install "${docs}"
		--config "${CONFIG}"
		--prefix "${BUILD_ROOT}/installed"
		--component Documentation
	)
	run("${CMAKE_CTEST_COMMAND}"
		--test-dir "${docs}" -C "${CONFIG}"
		-L docs --output-on-failure --no-tests=error
	)
endif ()

if (STAGE MATCHES "^(all|examples)$")
	run("${CMAKE_COMMAND}" -Werror=dev -Werror=deprecated -S "${repo}" -B "${sdk}"
		"-DCMAKE_BUILD_TYPE=${CONFIG}" -DBUILD_TESTING=OFF -DRIWO_BUILD_STATIC=ON
		-DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_DOCS=OFF
		-DRIWO_BUILD_CORO=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON
		-DRIWO_BUILD_HTTP=ON -DRIWO_BUILD_WEBSOCKET=ON -DRIWO_BUILD_MSGBUS=ON
		-DRIWO_BUILD_TOOLKIT=ON -DRIWO_OPENSSL_SUPPORT=ON -DRIWO_HTTP2_SUPPORT=OFF
		-DRIWO_MSGBUS_DBUS_SUPPORT=OFF
	)
	run("${CMAKE_COMMAND}"
		"-DBUILD=${sdk}" "-DCONFIG=${CONFIG}" -P "${repo}/doc/tools/examples.cmake"
	)
	run("${CMAKE_COMMAND}"
		--install "${sdk}" --config "${CONFIG}" --prefix "${BUILD_ROOT}/installed"
	)
	run("${CMAKE_COMMAND}"
		"-DREPO=${repo}" "-DSDK=${BUILD_ROOT}/installed" -P "${repo}/doc/tools/api-surface.cmake"
	)
endif ()

# A release job can also assemble a versioned, uncompressed site on request.
if (STAGE STREQUAL "package" OR (STAGE STREQUAL "all" AND RELEASE_TAG))
	run("${CMAKE_COMMAND}" --build "${docs}" --config "${CONFIG}" --target riwo.docs.package)

	if (RELEASE_TAG)
		file(READ "${repo}/doc/source/shared/page-map.json" map)
		string(JSON version GET "${map}" version)

		if (NOT RELEASE_TAG STREQUAL "docs-${version}")
			message(FATAL_ERROR "Release tag '${RELEASE_TAG}' must match the page-map version docs-${version}")
		endif ()

		file(READ "${docs}/output/doc/publication/publication.json" manifest)
		string(JSON count GET "${manifest}" versions "${version}" published_translations)

		if (count LESS 1)
			message(FATAL_ERROR "Documentation ${version} has no published translations")
		endif ()

		if (NOT EXISTS "${RELEASE_TAGS_FILE}")
			message(FATAL_ERROR "Pass RELEASE_TAGS_FILE with the checkout's full docs-* tag history")
		endif ()

		file(STRINGS "${RELEASE_TAGS_FILE}" tags ENCODING UTF-8)
		if (NOT RELEASE_TAG IN_LIST tags)
			message(FATAL_ERROR "Missing current release tag '${RELEASE_TAG}' in RELEASE_TAGS_FILE")
		endif ()

		foreach (tag IN LISTS tags)
			if (tag MATCHES "^docs-([0-9]+([.][0-9]+)+)$" AND NOT tag STREQUAL RELEASE_TAG)
				set(previous_version "${CMAKE_MATCH_1}")

				if (NOT PREVIOUS_PUBLICATION)
					message(FATAL_ERROR "Restore the complete previous publication containing ${tag}")
				endif ()

				string(JSON hash GET "${manifest}" versions "${previous_version}" sha256)
			endif ()
		endforeach ()
	endif ()
endif ()
