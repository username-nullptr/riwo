# SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
# SPDX-License-Identifier: MIT

cmake_minimum_required(VERSION 3.23)

string(RANDOM LENGTH 16 ALPHABET 0123456789abcdef nonce)

set(run "${WORK}/publication-${nonce}")
set(src "${run}/source")
set(prefix "/test/deep/docs/")

file(MAKE_DIRECTORY "${src}")
file(COPY "${SOURCE}/" DESTINATION "${src}")

# Publish only the fixture article in each test version.
foreach (manifest page-map api-manifest examples)
	set(path "${src}/shared/${manifest}.json")
	file(READ "${path}" contents)

	string(REGEX REPLACE "\"status\"[ \t\r\n]*:[ \t\r\n]*\"[^\"]+\"" [["status":"draft"]] contents "${contents}")
	file(WRITE "${path}" "${contents}")
endforeach ()


function(package output expected)
	execute_process(COMMAND "${CMAKE_COMMAND}" "-DTOOL=${TOOL}" "-DREPO=${REPO}"
		"-DSOURCE=${src}" "-DINVENTORY_DIR=${INVENTORY_DIR}" "-DOUTPUT=${output}" "-DBASE_URL=${prefix}" ${ARGN}
		-P "${REPO}/doc/tools/package-site.cmake"
		RESULT_VARIABLE code OUTPUT_VARIABLE stdout ERROR_VARIABLE stderr
	)
	if (expected STREQUAL "ok")
		if (NOT code STREQUAL "0")
			message(FATAL_ERROR "Packaging failed: ${stdout}${stderr}")
		endif ()

	elseif (code STREQUAL "0" OR NOT stderr MATCHES "${expected}")
		message(FATAL_ERROR "Expected '${expected}': ${stdout}${stderr}")
	endif ()
endfunction()


function(contains path needle)
	file(READ "${path}" contents)
	string(FIND "${contents}" "${needle}" found)

	if (found EQUAL -1)
		message(FATAL_ERROR "${path} is missing '${needle}'")
	endif ()
endfunction()


# Use deliberately distinct fixture versions even when the real project moves
# forward. Give a real article a route that is unique to each release.
file(READ "${src}/shared/page-map.json" original)
set(slug "getting-started/introduction")


function(fixture version slug_value)
	string(JSON map SET "${original}" version "\"${version}\"")
	string(JSON total LENGTH "${map}" pages)

	math(EXPR last "${total} - 1")
	foreach (i RANGE 0 ${last})
		string(JSON map SET "${map}" pages ${i} version "\"${version}\"")
		string(JSON match GET "${map}" pages ${i} id)

		if (match STREQUAL "getting-started.introduction")
			string(JSON map SET "${map}" pages ${i} slug "\"${slug_value}\"")

			foreach (lang en zh-CN)
				string(JSON map SET "${map}" pages ${i} localizations ${lang} status "\"published\"")
			endforeach ()
		endif ()
	endforeach ()

	file(WRITE "${src}/shared/page-map.json" "${map}")
endfunction()


set(first "${run}/nested/artifacts/first")
set(output "${run}/website")

foreach (lang en zh-CN)
	file(READ "${src}/${lang}/${slug}.md" body_${lang})
	file(APPEND "${src}/${lang}/${slug}.md" "\n## Historical topic {#historical-topic}\n")
endforeach ()

fixture(88.9 "${slug}")
package("${first}" ok)

file(SHA256 "${first}/publication.json" initial)
package("${first}" ok)

file(SHA256 "${first}/publication.json" repeated)
if (NOT initial STREQUAL repeated)
	message(FATAL_ERROR "A repeated release changed the artifact")
endif ()

fixture(88.10 getting-started/new-introduction)
package("${output}" ok "-DPREVIOUS=${first}")

file(READ "${output}/publication.json" manifest)
string(JSON latest GET "${manifest}" latest)
string(JSON count GET "${manifest}" versions 88.10 published_translations)

if (NOT latest STREQUAL "88.10" OR NOT count EQUAL 2)
	message(FATAL_ERROR "Incorrect latest version or translation count: ${manifest}")
endif ()

foreach (mount "" "latest/" "versions/88.9/" "versions/88.10/")
	foreach (lang en zh-CN)
		contains("${output}/${mount}${lang}/404.html" "<base href=\"${prefix}${mount}${lang}/404.html\">")
		contains("${output}/${mount}${lang}/index.html" [[id="versions"]])

		contains("${output}/${mount}assets/search/${lang}.json" [["id":"getting-started.introduction"]])
		contains("${output}/${mount}assets/search/${lang}.js" "window.riwoLocalSearch = ")
	endforeach ()

	foreach (home index.html zh-CN.html)
		contains("${output}/${mount}${home}" [[id="build"]])
		contains("${output}/${mount}${home}" [[id="websocket"]])

		file(RELATIVE_PATH archive_url "${output}/${mount}" "${output}/versions/index.html")
		contains("${output}/${mount}${home}" "href=\"${archive_url}\"")
	endforeach ()
endforeach ()

foreach (lang en zh-CN)
	foreach (mount "" "latest/")
		set(bookmark "${output}/${mount}${lang}/${slug}.html")
		contains("${bookmark}" "lang=\"${lang}\"")

		contains("${bookmark}" [[id="overview"]])
		contains("${bookmark}" [[id="historical-topic"]])

		file(RELATIVE_PATH href "${output}/${mount}${lang}/getting-started"
			"${output}/versions/88.9/${lang}/${slug}.html"
		)
		contains("${bookmark}" "<base href=\"${href}\">")
		contains("${output}/${mount}${lang}/getting-started/new-introduction.html" [[id="overview"]])
	endforeach ()

	contains("${output}/versions/88.9/${lang}/${slug}.html" [[id="overview"]])
	contains("${output}/versions/index.html" "href=\"88.9/${lang}/index.html\"")
	contains("${output}/versions/index.html" "href=\"88.10/${lang}/index.html\"")
endforeach ()

# Repack an earlier snapshot without regressing latest or changing any bytes.
fixture(88.9 "${slug}")
package("${output}" ok)

file(READ "${output}/publication.json" repeated)
if (NOT repeated STREQUAL manifest)
	message(FATAL_ERROR "Repacking an older release changed the publication")
endif ()

file(APPEND "${src}/en/${slug}.md" "\nDifferent release contents.\n")
package("${output}" "immutable documentation version")

file(READ "${output}/publication.json" repeated)
if (NOT repeated STREQUAL manifest)
	message(FATAL_ERROR "A failed release changed the existing artifact")
endif ()

fixture(88.11 getting-started/new-introduction)
foreach (lang en zh-CN)
	file(WRITE "${src}/${lang}/${slug}.md" "${body_${lang}}")
endforeach ()

package("${output}" "historical-topic")
contains("${output}/publication.json" [["latest": "88.10"]])

# Unrelated or damaged directories stay intact even when given as OUTPUT or
# explicitly requested as an archive source.
file(APPEND "${first}/versions/88.9/en/${slug}.html" "local edit")
package("${output}" "Publication contents changed" "-DPREVIOUS=${first}")
contains("${first}/versions/88.9/en/${slug}.html" "local edit")

file(MAKE_DIRECTORY "${run}/unrelated")
file(WRITE "${run}/unrelated/keep.txt" "user data")
package("${run}/unrelated" "Expected an existing Riwo publication")

contains("${run}/unrelated/keep.txt" "user data")
file(REMOVE_RECURSE "${run}")
