# SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
# SPDX-License-Identifier: MIT

cmake_minimum_required(VERSION 3.23)

# Build a static artifact. All source and previous-publication inputs are read-only.
foreach (required TOOL REPO SOURCE INVENTORY_DIR OUTPUT BASE_URL)
	if (NOT DEFINED ${required} OR "${${required}}" STREQUAL "")
		message(FATAL_ERROR "Pass -D${required}=... to package-site.cmake")
	endif ()
endforeach ()

if (NOT BASE_URL MATCHES "^/([A-Za-z0-9._~-]+/)*[A-Za-z0-9._~-]*$"
		OR BASE_URL MATCHES "/\\.\\.?(/|$)")
	message(FATAL_ERROR "BASE_URL must be an absolute URL path such as /riwo/docs/")
endif ()

if (NOT BASE_URL MATCHES "/$")
	string(APPEND BASE_URL "/")
endif ()

set(inputs TOOL REPO SOURCE INVENTORY_DIR)
if (PREVIOUS)
	list(APPEND inputs PREVIOUS)
endif ()

if (IS_SYMLINK "${OUTPUT}" OR (DEFINED PREVIOUS AND IS_SYMLINK "${PREVIOUS}"))
	message(FATAL_ERROR "Choose real directories for OUTPUT and PREVIOUS")
endif ()

foreach (input IN LISTS inputs)
	if (NOT EXISTS "${${input}}")
		message(FATAL_ERROR "${input} does not exist: ${${input}}")
	endif ()

	file(REAL_PATH "${${input}}" ${input})
endforeach ()

# Resolve through the closest existing ancestor on the first run without
# creating anything inside a source tree that may be rejected below.
cmake_path(ABSOLUTE_PATH OUTPUT NORMALIZE OUTPUT_VARIABLE ancestor)
set(suffix "")

while(NOT EXISTS "${ancestor}")
	cmake_path(GET ancestor FILENAME component)

	if (IS_SYMLINK "${ancestor}" OR component STREQUAL "")
		message(FATAL_ERROR "Invalid output path: ${OUTPUT}")
	endif ()

	set(suffix "/${component}${suffix}")
	cmake_path(GET ancestor PARENT_PATH ancestor)
endwhile()

file(REAL_PATH "${ancestor}" resolved)
set(OUTPUT "${resolved}${suffix}")

cmake_path(NORMAL_PATH OUTPUT)

foreach (input REPO SOURCE TOOL INVENTORY_DIR)
	cmake_path(IS_PREFIX OUTPUT "${${input}}" NORMALIZE overlaps)

	if (overlaps)
		message(FATAL_ERROR "OUTPUT contains the ${input} input")
	endif ()
endforeach ()

cmake_path(IS_PREFIX SOURCE "${OUTPUT}" NORMALIZE overlaps)
if (overlaps)
	message(FATAL_ERROR "OUTPUT must be outside SOURCE")
endif ()

if (PREVIOUS AND NOT PREVIOUS STREQUAL OUTPUT)
	cmake_path(IS_PREFIX OUTPUT "${PREVIOUS}" NORMALIZE contains_previous)
	cmake_path(IS_PREFIX PREVIOUS "${OUTPUT}" NORMALIZE inside_previous)

	if (contains_previous OR inside_previous)
		message(FATAL_ERROR "The previous publication and output directories overlap")
	endif ()
endif ()


function(check_version version)
	if (NOT version MATCHES "^(0|[1-9][0-9]*)(\\.(0|[1-9][0-9]*))+$")
		message(FATAL_ERROR "Expected a dotted numeric documentation version, got '${version}'")
	endif ()
endfunction()


# file(WRITE) uses host line endings. Use a single substitution to preserve
# arbitrary HTML/JavaScript verbatim and keep archive hashes portable.
function(write_text path contents)
	file(CONFIGURE OUTPUT "${path}" CONTENT "@contents@" @ONLY NEWLINE_STYLE UNIX)
endfunction()


# Include file names and bytes. Reject links before reading or copying any
# archive files. The publication manifest itself stores the whole-tree checksum.
function(fingerprint root result)
	file(GLOB_RECURSE paths LIST_DIRECTORIES true RELATIVE "${root}" "${root}/*")
	set(records "")

	foreach (path IN LISTS paths)
		if (IS_SYMLINK "${root}/${path}" OR NOT path MATCHES "^[A-Za-z0-9._~/-]+$")
			message(FATAL_ERROR "Unexpected publication path: ${root}/${path}")
		endif ()

		if (IS_DIRECTORY "${root}/${path}")
			string(APPEND records "dir ${path}\n")

		elseif (NOT path STREQUAL "publication.json")
			file(SHA256 "${root}/${path}" sha)
			string(APPEND records "${sha} ${path}\n")
		endif ()
	endforeach ()

	string(SHA256 sha "${records}")
	set(${result} "${sha}" PARENT_SCOPE)
endfunction()


function(import_publication previous)
	if (NOT EXISTS "${previous}/publication.json" OR IS_SYMLINK "${previous}/publication.json")
		message(FATAL_ERROR "Expected an existing Riwo publication in ${previous}")
	endif ()

	file(READ "${previous}/publication.json" manifest)

	string(JSON format GET "${manifest}" format)
	string(JSON prefix GET "${manifest}" base_url)
	string(JSON expected GET "${manifest}" tree_sha256)

	if (NOT format STREQUAL "riwo-docs-publication-v1" OR NOT prefix STREQUAL BASE_URL)
		message(FATAL_ERROR "Incompatible publication or deployment prefix in ${previous}")
	endif ()

	fingerprint("${previous}" actual)
	if (NOT actual STREQUAL expected)
		message(FATAL_ERROR "Publication contents changed in ${previous}")
	endif ()

	file(GLOB directories RELATIVE "${previous}/versions" "${previous}/versions/*")
	list(REMOVE_ITEM directories index.html)

	string(JSON count LENGTH "${manifest}" versions)
	list(LENGTH directories directory_count)

	if (count EQUAL 0 OR NOT count EQUAL directory_count)
		message(FATAL_ERROR "Archive inventory does not match ${previous}/versions")
	endif ()

	foreach (v IN LISTS directories)
		check_version("${v}")
		string(JSON expected GET "${manifest}" versions "${v}" sha256)
		fingerprint("${previous}/versions/${v}" actual)

		if (NOT expected STREQUAL actual)
			message(FATAL_ERROR "Archive checksum mismatch for ${v} in ${previous}")
		endif ()

		if (EXISTS "${archives}/${v}")
			fingerprint("${archives}/${v}" existing)

			if (NOT existing STREQUAL actual)
				message(FATAL_ERROR "Conflicting archives for immutable documentation version ${v}")
			endif ()

		else ()
			file(COPY "${previous}/versions/${v}" DESTINATION "${archives}")
		endif ()
	endforeach ()
endfunction()


# Link the existing translated version section to the shared directory.
# Calculate the href at its final depth, including when generated in staging.
function(link_directory source destination final)
	file(GLOB homes RELATIVE "${source}" "${source}/*.html" "${source}/*/index.html")

	foreach (home IN LISTS homes)
		if (home STREQUAL "404.html")
			continue()
		endif ()

		file(READ "${source}/${home}" html)

		if (html MATCHES [[(<section id="versions"><h2>[^<]+</h2><a href=")[^"]+">]])
			set(old "${CMAKE_MATCH_0}")
			set(start "${CMAKE_MATCH_1}")

			cmake_path(GET home PARENT_PATH parent)
			file(RELATIVE_PATH href "${final}/${parent}" "${archives}/index.html")

			string(REPLACE "${old}" "${start}${href}\">" html "${html}")
			write_text("${destination}/${home}" "${html}")

		else ()
			message(FATAL_ERROR "Missing documentation version link in ${home}")
		endif ()
	endforeach ()
endfunction()


# The renderer uses a deployment-absolute base on error pages so a host can
# serve them for an arbitrary missing URL. All ordinary routes are relative.
function(make_alias snapshot destination prefix)
	file(COPY "${snapshot}/" DESTINATION "${destination}")
	link_directory("${snapshot}" "${destination}" "${destination}")
	file(GLOB errors RELATIVE "${snapshot}" "${snapshot}/404.html" "${snapshot}/*/404.html")

	foreach (route IN LISTS errors)
		file(READ "${snapshot}/${route}" html)

		string(REPLACE "<base href=\"${BASE_URL}versions/${latest}/${route}\">"
			"<base href=\"${prefix}${route}\">" html "${html}"
		)
		write_text("${destination}/${route}" "${html}")
	endforeach ()
endfunction()


function(restore_route route snapshot destination)
	cmake_path(GET route PARENT_PATH parent)

	file(MAKE_DIRECTORY "${destination}/${parent}")
	file(RELATIVE_PATH href "${destination}/${parent}" "${snapshot}/${route}")

	# Keep the historical document, including its translated text and fragment
	# IDs, at the bookmarked URL. Resolve its links, search and theme assets in
	# the immutable snapshot. This also works offline with scripting disabled.
	file(READ "${snapshot}/${route}" html)
	string(REGEX REPLACE [[<base href="[^"]*">]] "" html "${html}")

	string(REPLACE "<head>" "<head><base href=\"${href}\">" html "${html}")
	write_text("${destination}/${route}" "${html}")
endfunction()


function(check_fragments route old current)
	file(READ "${old}/${route}" previous_page)
	file(READ "${current}/${route}" current_page)
	string(REGEX MATCHALL [[<h[2-4] id="[A-Za-z0-9_-]+"]] headings "${previous_page}")

	foreach (heading IN LISTS headings)
		string(REGEX REPLACE "^<h[2-4] " "" id "${heading}")
		string(FIND "${current_page}" " ${id}>" found)

		if (found EQUAL -1)
			message(FATAL_ERROR "${route} no longer provides published fragment ${id}")
		endif ()
	endforeach ()
endfunction()


function(assemble)
	set(site "${work}/site")
	set(archives "${site}/versions")
	file(MAKE_DIRECTORY "${archives}")

	if (EXISTS "${OUTPUT}")
		file(GLOB contents "${OUTPUT}/*")

		if (contents OR NOT IS_DIRECTORY "${OUTPUT}")
			import_publication("${OUTPUT}")
		endif ()
	endif ()

	if (PREVIOUS AND NOT PREVIOUS STREQUAL OUTPUT)
		import_publication("${PREVIOUS}")
	endif ()

	file(READ "${SOURCE}/shared/page-map.json" map)
	string(JSON version GET "${map}" version)

	check_version("${version}")

	set(generated "${work}/${version}")
	set(args --repo-root "${REPO}" --source "${SOURCE}" --output "${generated}"
		--inventory-dir "${INVENTORY_DIR}"
		--base-url "${BASE_URL}versions/${version}/" --published-only
	)
	foreach (command build check)
		execute_process(COMMAND "${TOOL}" "${command}" ${args} COMMAND_ERROR_IS_FATAL ANY)
	endforeach ()

	file(REMOVE "${generated}/.riwo-docs-site")
	link_directory("${generated}" "${generated}" "${archives}/${version}")
	fingerprint("${generated}" candidate)

	if (EXISTS "${archives}/${version}")
		fingerprint("${archives}/${version}" existing)

		if (NOT candidate STREQUAL existing)
			message(FATAL_ERROR "Conflicting content for immutable documentation version ${version}")
		endif ()
	else ()
		file(RENAME "${generated}" "${archives}/${version}")
	endif ()

	file(GLOB versions RELATIVE "${archives}" "${archives}/*")
	list(SORT versions COMPARE NATURAL ORDER DESCENDING)

	list(GET versions 0 latest)
	set(snapshot "${archives}/${latest}")

	make_alias("${snapshot}" "${site}" "${BASE_URL}")
	make_alias("${snapshot}" "${site}/latest" "${BASE_URL}latest/")

	set(index "<!doctype html><html lang=\"en\" data-theme=\"dark\"><head><meta charset=\"utf-8\"><meta name=\"viewport\" content=\"width=device-width,initial-scale=1\"><title>Riwo documentation versions</title><link rel=\"stylesheet\" href=\"../assets/docs.css\"><script src=\"../assets/theme.js\"></script></head><body><main class=\"landing\"><h1>Riwo documentation versions / <span lang=\"zh-CN\">文档版本</span></h1><label class=\"theme-control\" hidden><span class=\"visually-hidden\">Color theme / 颜色主题</span><select><option value=\"dark\">Dark / 深色</option><option value=\"light\">Light / 浅色</option></select></label><ul>\n")
	set(entries "{}")

	foreach (v IN LISTS versions)
		set(archive "${archives}/${v}")
		fingerprint("${archive}" sha)

		set(translations 0)
		set(links "")

		file(GLOB searches RELATIVE "${archive}/assets/search" "${archive}/assets/search/*.json")

		foreach (search IN LISTS searches)
			cmake_path(GET search STEM locale)

			file(READ "${archive}/assets/search/${search}" pages)

			string(JSON n LENGTH "${pages}")
			math(EXPR translations "${translations} + ${n}")

			string(APPEND links " <a hreflang=\"${locale}\" href=\"${v}/${locale}/index.html\">${locale}</a>")
		endforeach ()

		string(APPEND index "<li><a href=\"${v}/index.html\">Riwo ${v}</a>${links}</li>\n")
		string(JSON entries SET "${entries}" "${v}" "{\"sha256\":\"${sha}\",\"published_translations\":${translations}}")

		if (v STREQUAL latest)
			set(latest_count "${translations}")

		else ()
			file(GLOB_RECURSE routes RELATIVE "${archive}" "${archive}/*.html")

			foreach (route IN LISTS routes)
				if (EXISTS "${site}/${route}")
					check_fragments("${route}" "${archive}" "${site}")
				else ()
					restore_route("${route}" "${archive}" "${site}")
					restore_route("${route}" "${archive}" "${site}/latest")
				endif ()
			endforeach ()
		endif ()
	endforeach ()

	write_text("${archives}/index.html" "${index}</ul><p><a href=\"../latest/index.html\">Latest / 最新 · Riwo ${latest}</a></p></main></body></html>\n")
	fingerprint("${site}" sha)

	write_text("${site}/publication.json" "{\n  \"format\": \"riwo-docs-publication-v1\",\n  \"base_url\": \"${BASE_URL}\",\n  \"latest\": \"${latest}\",\n  \"published_translations\": ${latest_count},\n  \"tree_sha256\": \"${sha}\",\n  \"versions\": ${entries}\n}\n")
	message(STATUS "Prepared Riwo documentation ${version}; latest ${latest} has ${latest_count} published translations")
endfunction()


# Hold the lock through the final replacement. Run generation separately so a
# failed renderer, inventory check or copy can be cleaned up before returning.
if (DEFINED _RIWO_DOCS_WORK)
	set(work "${_RIWO_DOCS_WORK}")
	assemble()
	return()
endif ()

cmake_path(GET OUTPUT PARENT_PATH parent)
file(MAKE_DIRECTORY "${parent}")

if (IS_SYMLINK "${OUTPUT}.lock" OR IS_DIRECTORY "${OUTPUT}.lock")
	message(FATAL_ERROR "Invalid publication lock path: ${OUTPUT}.lock")

elseif (EXISTS "${OUTPUT}.lock")
	file(SIZE "${OUTPUT}.lock" lock_size)

	if (NOT lock_size EQUAL 0)
		message(FATAL_ERROR "Publication lock path contains unrelated data: ${OUTPUT}.lock")
	endif ()
endif ()

file(LOCK "${OUTPUT}.lock" GUARD PROCESS TIMEOUT 0)
string(RANDOM LENGTH 16 ALPHABET 0123456789abcdef nonce)
set(work "${OUTPUT}.pack-${nonce}")

if (EXISTS "${work}" OR IS_SYMLINK "${work}")
	message(FATAL_ERROR "Publication staging directory already exists: ${work}")
endif ()

file(MAKE_DIRECTORY "${work}")

execute_process(COMMAND "${CMAKE_COMMAND}" "-DTOOL=${TOOL}" "-DREPO=${REPO}" "-DSOURCE=${SOURCE}"
	"-DINVENTORY_DIR=${INVENTORY_DIR}"
	"-DOUTPUT=${OUTPUT}" "-DBASE_URL=${BASE_URL}" "-DPREVIOUS=${PREVIOUS}" "-D_RIWO_DOCS_WORK=${work}"
	-P "${CMAKE_CURRENT_LIST_FILE}" RESULT_VARIABLE result
)
if (NOT result STREQUAL "0")
	file(REMOVE_RECURSE "${work}")
	message(FATAL_ERROR "Failed to assemble Riwo documentation")
endif ()

if (EXISTS "${OUTPUT}")
	file(RENAME "${OUTPUT}" "${work}/previous" RESULT result)

	if (NOT result STREQUAL "0")
		file(REMOVE_RECURSE "${work}")
		message(FATAL_ERROR "Could not replace ${OUTPUT}: ${result}")
	endif ()
endif ()

file(RENAME "${work}/site" "${OUTPUT}" RESULT result)

if (NOT result STREQUAL "0")
	if (EXISTS "${work}/previous")
		file(RENAME "${work}/previous" "${OUTPUT}")
	endif ()

	file(REMOVE_RECURSE "${work}")
	message(FATAL_ERROR "Could not install assembled publication: ${result}")
endif ()

file(REMOVE_RECURSE "${work}")
