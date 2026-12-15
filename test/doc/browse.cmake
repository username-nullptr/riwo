# SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
# SPDX-License-Identifier: MIT

cmake_minimum_required(VERSION 3.23)

string(RANDOM LENGTH 16 ALPHABET 0123456789abcdef nonce)

set(run "${WORK}/browse-${nonce}")
set(browse "${run}/browse")

cmake_path(GET REPO ROOT_NAME repo_root)
cmake_path(GET browse ROOT_NAME browse_root)


function(invoke command directory should_succeed)
	execute_process(COMMAND "${TOOL}" "${command}" --source "${SOURCE}"
		--repo-root "${REPO}" --inventory-dir "${INVENTORY_DIR}" --output "${directory}"
		RESULT_VARIABLE code OUTPUT_VARIABLE stdout ERROR_VARIABLE stderr
	)
	if (should_succeed AND NOT "${code}" STREQUAL "0")
		message(FATAL_ERROR "${command} failed: ${stdout}${stderr}")

	elseif (NOT should_succeed AND "${code}" STREQUAL "0")
		message(FATAL_ERROR "${command} unexpectedly accepted ${directory}")
	endif ()
endfunction()


function(require_text file needle)
	file(READ "${file}" content)
	string(FIND "${content}" "${needle}" found)

	if (found EQUAL -1)
		message(FATAL_ERROR "${file} is missing '${needle}'")
	endif ()
endfunction()


function(reject_text file needle)
	file(READ "${file}" content)
	string(FIND "${content}" "${needle}" found)

	if (NOT found EQUAL -1)
		message(FATAL_ERROR "${file} unexpectedly includes '${needle}'")
	endif ()
endfunction()


function(require_example_link file)
	get_filename_component(directory "${file}" DIRECTORY)

	if (repo_root STREQUAL browse_root)
		file(RELATIVE_PATH link "${directory}" "${REPO}/examples/core/execution.cpp")
		string(REPLACE " " "%20" link "${link}")
		require_text("${file}" "](${link})")
	else ()
		require_text("${file}" "](file://")
		require_text("${file}" "/examples/core/execution.cpp)")
	endif ()
endfunction()


invoke(browse "${browse}" TRUE)
invoke(check-browse "${browse}" TRUE)

file(READ "${SOURCE}/shared/page-map.json" page_map)
string(JSON count LENGTH "${page_map}" pages)

math(EXPR last "${count} - 1")

foreach (locale IN ITEMS en zh-CN)
	set(home "${browse}/${locale}/README.md")

	foreach (i RANGE 0 ${last})
		string(JSON slug GET "${page_map}" pages ${i} slug)
		require_text("${home}" "](${slug}.md)")

		if (slug MATCHES "^modules/")
			string(JSON module GET "${page_map}" pages ${i} module)
			set(link "[${module}](../${slug}.md)")

			require_text("${browse}/${locale}/getting-started/introduction.md" "${link}")
			require_text("${browse}/${locale}/examples/catalog.md" "### ${link}")
		endif ()

		string(JSON source_path GET "${page_map}" pages ${i} localizations ${locale} source)

		foreach (path IN ITEMS "${SOURCE}/${source_path}" "${browse}/${locale}/${slug}.md")
			file(READ "${path}" content)

			if (content MATCHES [=[\{\{(page|api|repo|snippet|signature|api-index|anchor):|\{#[A-Za-z0-9_.-]+\}]=])
				message(FATAL_ERROR "Unexpanded authoring syntax in ${path}")
			endif ()
		endforeach ()
	endforeach ()

	set(source_guide "${SOURCE}/${locale}/getting-started/first-core-application.md")

	require_text("${source_guide}" "](build-install.md)")
	require_text("${source_guide}" "](../core/exit.md#exit)")

	require_text("${source_guide}" "](../../../../examples/core/execution.cpp)")
	require_text("${source_guide}" [[<a name="verify"></a>]])

	set(guide "${browse}/${locale}/getting-started/first-core-application.md")
	require_text("${guide}" "](build-install.md)")

	require_example_link("${guide}")
	require_text("${guide}" "](../core/exit.md)")

	# Source filenames, published slugs and split overload pages can differ.
	require_text("${SOURCE}/${locale}/examples/catalog.md" "](../toolkit/args-parser.md)")
	require_text("${browse}/${locale}/examples/catalog.md" "](../toolkit/args-parser-example.md)")

	require_text("${SOURCE}/${locale}/crypto/hash-encode-verify.md" "](base64-api.md#encode-text)")
	require_text("${browse}/${locale}/crypto/hash-encode-verify.md" "](symbols/riwo-crypto-base64-encode.md#encode-text)")

	set(example "${browse}/${locale}/core/execution.md")
	require_text("${example}" "```cpp")

	require_text("${example}" "riwo::dispatch([] {")
	require_example_link("${example}")

	set(index_root "${browse}/${locale}/reference/api-index")
	set(index "${index_root}.md")

	foreach (component IN ITEMS core system coro crypto http websocket msgbus toolkit)
		require_text("${index}" "<a name=\"${component}\"></a>")
		require_text("${index}" "](api-index-${component}.md)")

		require_text("${index_root}-${component}.md" "](api-index.md)")
		file(READ "${index_root}-${component}.md" module_index)

		if (module_index MATCHES [=[- \[`[^`]+`\]\([^)]*#]=])
			message(FATAL_ERROR "The ${locale} ${component} index must open symbols at the top of the page")
		endif ()
	endforeach ()

	reject_text("${index}" "](../core/exec.md")
	require_text("${index_root}-core.md" "- [`riwo::exec`](../core/exec.md)")

	require_text("${index_root}-core.md" "- [`riwo::as_expected_t`](../core/as-expected.md)")
	set(concurrency "${browse}/${locale}/core/concurrency-primitives-api.md")

	foreach (name IN ITEMS lock_free_queue lock_free_queue_base basic_atomic_mutex basic_atomic_shared_mutex)
		string(REPLACE "_" "-" slug "${name}")
		require_text("${index_root}-core.md" "- [`riwo::${name}`](../core/${slug}.md)")
		require_text("${concurrency}" "[`riwo::${name}`](${slug}.md)")
	endforeach ()

	set(queue "${browse}/${locale}/core/lock-free-queue.md")
	set(mutex "${browse}/${locale}/core/basic-atomic-mutex.md")

	require_text("${queue}" "](#queue-enqueue-copy)")
	require_text("${mutex}" "](#atomic-mutex-lock)")

	reject_text("${queue}" [[<a name="atomic-mutex-lock"></a>]])
	reject_text("${mutex}" [[<a name="queue-enqueue-copy"></a>]])

	reject_text("${concurrency}" "](#queue-enqueue-copy)")
	reject_text("${concurrency}" "](#atomic-mutex-lock)")

	reject_text("${index_root}-core.md" "riwo::as_expected_t::")
	reject_text("${index_root}-msgbus.md" "riwo::msgbus::topic_state::store::")

	require_text("${browse}/${locale}/core/as-expected.md"
		[[<a name="as-expected-forwarding-constructor"></a>]]
	)
	require_text("${index_root}-system.md"
		"- [`riwo::system::app_paths`](../system/symbols/riwo-system-app-paths.md)"
	)
	require_text("${index_root}-websocket.md"
		"- [`riwo::websocket::frame_parser`](../websocket/symbols/riwo-websocket-frame-parser.md)"
	)
	require_text("${index_root}-msgbus.md"
		"- [`riwo::msgbus::domain`](../msgbus/symbols/riwo-msgbus-domain.md)"
	)
	require_text("${index_root}-toolkit.md" "- [`riwo::toolkit::logger`](../toolkit/logging-api.md)")
	set(logger "${browse}/${locale}/toolkit/logging-api.md")

	require_text("${logger}" [[<a name="ref-logger"></a>]])
	require_text("${logger}" [[<a name="toolkit-field-logger-config-path"></a>]])

	require_text("${logger}" "](#toolkit-field-logger-config-path)")

	foreach (entry IN ITEMS
			"- [`riwo::http::basic_client`](../http/basic-client.md)"
			"- [`riwo::http::request`](../http/request.md)"
			"- [`riwo::http::basic_reply`](../http/basic-reply.md)")
		require_text("${index_root}-http.md" "${entry}")
	endforeach ()

	foreach (destination IN ITEMS "basic-client.md#client-fetch" "basic-client.md#client-open-with-method"
								 "request.md#set-borrowed-body" "basic-reply.md#save-file-stream")
		reject_text("${index_root}-http.md" "](../http/${destination})")
	endforeach ()

	reject_text("${index_root}-http.md" "[`riwo::http::basic_client::executor_type`]")
	reject_text("${index_root}-http.md" "[`riwo::http::basic_client::basic_client`]")

	reject_text("${index_root}-http.md" "[`riwo::http::proxy_type::automatic`]")
	reject_text("${index_root}-http.md" "[`riwo::http::proxy_policy::forward_proxy`]")

	file(READ "${index_root}-crypto.md" crypto_index)
	string(REGEX MATCHALL
		[=[\[`riwo::crypto::base64_encode`\]\(\.\./crypto/symbols/riwo-crypto-base64-encode\.md\)]=]
		base64_links "${crypto_index}"
	)
	list(LENGTH base64_links base64_count)

	if (NOT base64_count EQUAL 1)
		message(FATAL_ERROR "Expected one base64_encode index entry in ${locale}, got ${base64_count}")
	endif ()

	set(base64 "${browse}/${locale}/crypto/symbols/riwo-crypto-base64-encode.md")
	require_text("${base64}" "# riwo::crypto::base64_encode")

	foreach (anchor IN ITEMS encode-bytes encode-text)
		require_text("${base64}" "<a name=\"${anchor}\"></a>")
	endforeach ()

	set(client_overview "${browse}/${locale}/http/client-api.md")
	require_text("${client_overview}" [[<a name="client-send"></a>]])
	require_text("${client_overview}" "](basic-client.md#client-send)")

	set(client_reference "${browse}/${locale}/http/basic-client.md")
	require_text("${client_reference}" "](#client-constructor-default)")
	require_text("${client_reference}" "](#client-fetch)")

	require_text("${client_reference}" [[<a name="client-open-with-method"></a>]])
	require_text("${browse}/${locale}/http/request.md" [[<a name="set-borrowed-body"></a>]])

	require_text("${browse}/${locale}/http/basic-reply.md" [[<a name="save-file-stream"></a>]])
	require_text("${index_root}-coro.md" "- [`riwo::coro::basic_semaphore`](../coro/semaphore-api.md)")

	foreach (anchor IN ITEMS try-acquire-for try-acquire-for-on)
		reject_text("${index_root}-coro.md" "](../coro/semaphore-api.md#${anchor})")
	endforeach ()

	set(semaphore "${browse}/${locale}/coro/semaphore-api.md")
	file(READ "${semaphore}" reference)

	string(FIND "${reference}" [[<a name="basic-semaphore"></a>]] first_declaration)
	if (first_declaration EQUAL -1)
		message(FATAL_ERROR "Missing basic_semaphore declaration in ${locale}")
	endif ()

	string(SUBSTRING "${reference}" 0 ${first_declaration} synopsis)
	if (locale STREQUAL "en")
		set(category "Member functions")
	else ()
		set(category "成员函数")
	endif ()

	foreach (needle "**${category}**" "[`try_acquire_for(timeout)`](#try-acquire-for)"
				   "[`try_acquire_for(exec, timeout)`](#try-acquire-for-on)")
		string(FIND "${synopsis}" "${needle}" position)

		if (position EQUAL -1)
			message(FATAL_ERROR "Missing ${locale} member synopsis entry: ${needle}")
		endif ()
	endforeach ()

	require_text("${semaphore}"
		"[[nodiscard]] awaitable<bool> try_acquire_for (\n\tconst duration<Rep,Period> &timeout\n);"
	)
endforeach ()

# Repository links resolve from the chosen build output. A bad source edit
# must preserve the last good output.
file(COPY "${SOURCE}" DESTINATION "${run}")

set(SOURCE "${run}/source")
set(article "en/getting-started/introduction.md")

set(fixture "${SOURCE}/${article}")
file(APPEND "${fixture}" [=[

`[inline example](missing-code-example.md)`

```cpp
// [source example](missing-code-example.cpp)
```

[This section](#overview) · [Another guide](build%2dinstall.md#%6Fverview) · [Chinese introduction](../../zh-CN/getting-started/introduction.md#overview) · [Example source](../../../../examples/core/execution.cpp) · [External resource](https://example.org/#intro)
]=])

invoke(browse "${browse}" TRUE)
invoke(check-browse "${browse}" TRUE)

file(READ "${fixture}" valid_source)
file(SHA256 "${browse}/${article}" expected_digest)

set(broken_links "missing-topic.md" "../core/exec.md#missing-anchor"
	"../../../../examples/core/missing-example.cpp" "../../../../../outside.md"
)
foreach (broken IN LISTS broken_links)
	file(WRITE "${fixture}" "${valid_source}\n[Broken link](${broken})\n")

	foreach (command IN ITEMS browse check-browse)
		execute_process(COMMAND "${TOOL}" "${command}" --source "${SOURCE}" --repo-root "${REPO}"
			--inventory-dir "${INVENTORY_DIR}" --output "${browse}"
			RESULT_VARIABLE code ERROR_VARIABLE error OUTPUT_QUIET
		)
		string(FIND "${error}" "${article}" location)
		string(FIND "${error}" "${broken}" destination)

		if ("${code}" STREQUAL "0" OR location EQUAL -1 OR destination EQUAL -1)
			message(FATAL_ERROR "${command} did not diagnose ${article} -> ${broken}: ${error}")
		endif ()
	endforeach ()
endforeach ()

foreach (escape IN ITEMS "%0" "%GG" "%00")
	file(WRITE "${fixture}" "${valid_source}\n[Broken link](#${escape})\n")

	execute_process(COMMAND "${TOOL}" browse --source "${SOURCE}" --repo-root "${REPO}"
		--inventory-dir "${INVENTORY_DIR}" --output "${browse}"
		RESULT_VARIABLE code ERROR_VARIABLE error OUTPUT_QUIET
	)
	if ("${code}" STREQUAL "0" OR NOT error MATCHES "percent escape in ${escape}")
		message(FATAL_ERROR "Expected a percent escape error for ${escape}: ${error}")
	endif ()
endforeach ()

file(SHA256 "${browse}/${article}" actual_digest)

if (NOT expected_digest STREQUAL actual_digest)
	message(FATAL_ERROR "A failed refresh modified the previously generated article")
endif ()

file(WRITE "${fixture}" "${valid_source}")

# A failed check only reports drift. Refresh regenerates the entire owned tree.
set(probe "${browse}/en/README.md")

file(READ "${probe}" original)
file(APPEND "${probe}" "\nchanged text\n")

invoke(check-browse "${browse}" FALSE)
require_text("${probe}" "changed text")

file(REMOVE "${probe}")
invoke(check-browse "${browse}" FALSE)

file(WRITE "${probe}" "${original}")
file(COPY_FILE "${probe}" "${browse}/removed-topic.md")

invoke(check-browse "${browse}" FALSE)
invoke(browse "${browse}" TRUE)
invoke(check-browse "${browse}" TRUE)

if (EXISTS "${browse}/removed-topic.md")
	message(FATAL_ERROR "Refresh retained a stale article")
endif ()

file(WRITE "${browse}/my-notes.md" "local notes")

invoke(browse "${browse}" FALSE)
require_text("${browse}/my-notes.md" "local notes")

file(MAKE_DIRECTORY "${run}/unmanaged")
file(WRITE "${run}/unmanaged/README.md" "local notes")

invoke(browse "${run}/unmanaged" FALSE)
require_text("${run}/unmanaged/README.md" "local notes")

file(REMOVE_RECURSE "${run}")
