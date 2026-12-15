# SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
# SPDX-License-Identifier: MIT

cmake_minimum_required(VERSION 3.23)

foreach (required TOOL REPO WORK INVENTORY_DIR)
	if (NOT DEFINED ${required} OR "${${required}}" STREQUAL "")
		message(FATAL_ERROR "Missing -D${required}")
	endif ()
endforeach ()

# Mutate an isolated copy so parallel test runs never alter authoring sources.
string(RANDOM LENGTH 16 ALPHABET 0123456789abcdef nonce)
set(scratch "${WORK}/contract-${nonce}")

set(source "${scratch}/source")
file(COPY "${REPO}/doc/source" DESTINATION "${scratch}")


function(check_contract expected)
	execute_process(COMMAND "${TOOL}" validate --source "${source}" --repo-root "${REPO}"
		--inventory-dir "${INVENTORY_DIR}" ${ARGN}
		RESULT_VARIABLE code OUTPUT_VARIABLE output ERROR_VARIABLE error
	)
	if (expected STREQUAL "")
		if (NOT "${code}" STREQUAL "0")
			message(FATAL_ERROR "Unexpected validation failure: ${output}${error}")
		endif ()

	elseif ("${code}" STREQUAL "0" OR NOT "${output}${error}" MATCHES "${expected}")
		message(FATAL_ERROR "Expected '${expected}', got ${code}: ${output}${error}")
	endif ()
endfunction()


function(check_edit file content diagnostic)
	file(READ "${source}/${file}" original)
	file(WRITE "${source}/${file}" "${content}")

	check_contract("${diagnostic}" ${ARGN})
	file(WRITE "${source}/${file}" "${original}")
endfunction()


check_contract("")

set(map_file "shared/page-map.json")
set(api_file "shared/api-manifest.json")

file(READ "${source}/${map_file}" pages)
file(READ "${source}/${api_file}" api)

# Exercise the native JSON reader separately from CMake's normalization.
set(glossary "shared/glossary.json")

check_edit("${glossary}" [=[{"contract_version":1,"terms":[],"terms":[]}]=] "duplicate JSON key")
check_edit("${glossary}" [=[{"contract_version":1,"terms":[],"note":"\u4e2d\ud83d\ude00"}]=] "")

check_edit("${glossary}" [=[{"contract_version":1,"terms":[],"note":"\ud800"}]=] "surrogate")
check_edit("${glossary}" [=[{"contract_version":1.5,"terms":[]}]=] "integer")

string(JSON count LENGTH "${pages}" pages)
math(EXPR last "${count} - 1")

foreach (index RANGE 0 ${last})
	string(JSON type GET "${pages}" pages ${index} type)
	set(${type}_index ${index})
endforeach ()

string(JSON article GET "${pages}" pages ${article_index})

string(JSON broken SET "${pages}" pages ${count} "${article}")
check_edit("${map_file}" "${broken}" "duplicate page ID")

string(JSON broken REMOVE "${pages}" pages ${article_index} localizations zh-CN)
check_edit("${map_file}" "${broken}" "locale pairing mismatch")

string(JSON broken SET "${pages}" pages ${article_index} localizations en status [["invalid"]])
check_edit("${map_file}" "${broken}" "invalid status")

string(JSON broken REMOVE "${pages}" pages ${article_index} topic)
check_edit("${map_file}" "${broken}" "missing required field 'topic'")

string(JSON broken SET "${pages}" pages ${article_index} localizations en source [["../../README.md"]])
check_edit("${map_file}" "${broken}" "must stay inside")

string(JSON broken SET "${pages}" pages ${tutorial_index} prerequisites [=[["core.does-not-exist"]]=])
check_edit("${map_file}" "${broken}" "unknown prerequisite page")

string(JSON broken SET "${api}" entities 0 anchor [["unmapped-function"]])
check_edit("${api_file}" "${broken}" "anchor is missing")

string(JSON broken SET "${pages}" pages 0 version [["0.1"]])
check_edit("${map_file}" "${broken}" "version differs from page-map")

# Keep consumers' module, include, imported target and C++ declaration in sync.
string(JSON broken SET "${api}" entities 0 signature [["long riwo::exec();"]])
check_edit("${api_file}" "${broken}" "declaration does not match")

string(JSON broken SET "${api}" entities 0 qualified_name [["riwo::internal::exec"]])
check_edit("${api_file}" "${broken}" "declaration does not match")

string(JSON broken SET "${api}" entities 0 header [["riwo/core/detail/execution.h"]])
check_edit("${api_file}" "${broken}" "header is not classified as public")

string(JSON broken SET "${api}" entities 0 header [["riwo/core/executable.h"]])
check_edit("${api_file}" "${broken}" "declaration does not match")

string(JSON broken SET "${api}" entities 0 target [["Riwo::crypto"]])
check_edit("${api_file}" "${broken}" "component or target disagrees")

string(JSON broken SET "${api}" entities 0 module [["Crypto"]])
check_edit("${api_file}" "${broken}" "component/module mismatch")

# Locate fixture IDs in one pass. A string(JSON GET) for every entity reparses
# the entire manifest thousands of times. Verify each selected index with JSON.
string(REGEX MATCHALL "\"entity_id\"[ \t\r\n]*:[ \t\r\n]*\"[^\"]+\"" id_fields "${api}")
list(TRANSFORM id_fields REPLACE [[^"entity_id"[^"]*"([^"]+)"$]] "\\1")


function(find_fixture output id)
	list(FIND id_fields "${id}" index)

	if (index LESS 0)
		message(FATAL_ERROR "Missing API fixture: ${id}")
	endif ()

	string(JSON actual GET "${api}" entities ${index} entity_id)
	if (NOT actual STREQUAL id)
		message(FATAL_ERROR "API fixture index mismatch for ${id}")
	endif ()

	set(${output} ${index} PARENT_SCOPE)
endfunction()


find_fixture(encode_bytes "riwo.crypto.base64-encode.bytes")
find_fixture(encode_text "riwo.crypto.base64-encode.text")

find_fixture(request_type "riwo.http.request")
find_fixture(config_type "riwo.toolkit.config-type")
find_fixture(const_buffer_type "riwo.core.asio.const-buffer")

string(JSON text_anchor GET "${api}" entities ${encode_text} anchor)
string(JSON broken SET "${api}" entities ${encode_bytes} anchor "\"${text_anchor}\"")

check_edit("${api_file}" "${broken}" "shares an API anchor")
set(encoding_page "en/crypto/base64-api.md")

file(READ "${source}/${encoding_page}" original)

string(REPLACE "<!-- signature:riwo.crypto.base64-encode.bytes -->"
	"<!-- signature:riwo.crypto.base64-encode.text -->" misplaced "${original}"
)
check_edit("${encoding_page}" "${misplaced}" "signature outside its API anchor")

string(JSON text_signature GET "${api}" entities ${encode_text} signature)
string(JSON broken SET "${api}" entities ${encode_bytes} signature "\"${text_signature}\"")
check_edit("${api_file}" "${broken}" "duplicates another declaration")

string(JSON broken SET "${api}" entities ${config_type} signature [["enum class config_type { text, boolean };"]])
check_edit("${api_file}" "${broken}" "declaration does not match")

string(JSON broken SET "${api}" entities ${request_type} qualified_name [["riwo::http::request::set_connect_protocol_impl"]])
string(JSON broken SET "${broken}" entities ${request_type} kind [["function"]])

string(JSON broken SET "${broken}" entities ${request_type} signature [["request& set_connect_protocol_impl(std::string protocol);"]])
check_edit("${api_file}" "${broken}" "declaration does not match")

# A synopsis may state or abbreviate base classes and omit the header's export macro.
string(JSON inherited SET "${api}" entities ${const_buffer_type} signature [["class const_buffer : public asio::const_buffer;"]])
check_edit("${api_file}" "${inherited}" "")

string(JSON inherited SET "${inherited}" entities ${const_buffer_type} signature [["class const_buffer;"]])
check_edit("${api_file}" "${inherited}" "")

string(JSON translation GET "${pages}" pages ${tutorial_index} localizations zh-CN source)
file(READ "${source}/${translation}" original)

string(REPLACE [[name="verify"]] [[name="temp"]] swapped "${original}")
string(REPLACE [[name="steps"]] [[name="verify"]] swapped "${swapped}")

string(REPLACE [[name="temp"]] [[name="steps"]] swapped "${swapped}")
check_edit("${translation}" "${swapped}" "different heading anchors or order")

# Check what repository readers actually follow, including content that is
# replaced during generation. A valid generated manual alone cannot catch this.
set(index_page "zh-CN/reference/api-index-core.md")
file(READ "${source}/${index_page}" original)

string(REPLACE "../core/exec.md" "../core/missing.md" broken "${original}")
check_edit("${index_page}" "${broken}" "missing Markdown page")

string(REPLACE "<!-- /api-index -->" "" broken "${original}")
check_edit("${index_page}" "${broken}" "missing <!-- /api-index -->")

set(guide "zh-CN/getting-started/first-core-application.md")

file(READ "${source}/${guide}" original)
string(REPLACE "](build-install.md)" "]({{page:getting-started.build-install}})" broken "${original}")

check_edit("${guide}" "${broken}" "invalid Markdown URL")
check_edit("${guide}" "${original}\n[Missing](#missing)\n" "missing Markdown anchor")

string(JSON body GET "${pages}" pages ${article_index} localizations en source)
file(READ "${source}/${body}" original)

check_edit("${body}" "${original}\nundefined\n" "unresolved description")
check_edit("${body}" "${original}\n```text\nundefined\n```\n" "")

foreach (kind page api snippet)
	check_edit("${body}" "${original}\n{{${kind}:absent.from.contract}}\n" "references unknown")
endforeach ()

file(COPY "${source}/" DESTINATION "${scratch}/previous")
set(status_path pages ${article_index} localizations en status)

string(JSON before SET "${pages}" ${status_path} [["draft"]])
file(WRITE "${scratch}/previous/shared/page-map.json" "${before}")

string(JSON after SET "${pages}" ${status_path} [["published"]])
check_edit("${map_file}" "${after}" "cannot transition from draft to published"
		   --previous-source "${scratch}/previous")
string(JSON after SET "${pages}" ${status_path} [["review"]])
check_edit("${map_file}" "${after}" "" --previous-source "${scratch}/previous")

# Published URLs and translations are compared against real source files from the base revision.
string(JSON paired SET "${pages}" pages ${article_index} localizations en status [["published"]])
string(JSON paired SET "${paired}" pages ${article_index} localizations zh-CN status [["published"]])
file(WRITE "${scratch}/previous/shared/page-map.json" "${paired}")

string(JSON moved SET "${paired}" pages ${article_index} slug [["new-address"]])
check_edit("${map_file}" "${moved}" "changes a published documentation URL" --previous-source "${scratch}/previous")

string(JSON older SET "${paired}" version [["0.1"]])

foreach (index RANGE 0 ${last})
	string(JSON older SET "${older}" pages ${index} version [["0.1"]])
endforeach ()

file(WRITE "${scratch}/previous/shared/page-map.json" "${older}")
check_edit("${map_file}" "${moved}" "" --previous-source "${scratch}/previous")

file(WRITE "${scratch}/previous/shared/page-map.json" "${paired}")
file(WRITE "${source}/${map_file}" "${paired}")

file(READ "${source}/${body}" current)
check_edit("${body}" "${current}\nUpdated usage.\n" "needs translation review" --previous-source "${scratch}/previous")

file(APPEND "${scratch}/previous/${body}" "\n## Previous section {#old-link}\n")
check_contract("removes a published fragment" --previous-source "${scratch}/previous")

file(REMOVE_RECURSE "${scratch}")
