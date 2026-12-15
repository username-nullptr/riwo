# SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
# SPDX-License-Identifier: MIT

cmake_minimum_required(VERSION 3.23)

string(RANDOM LENGTH 16 ALPHABET 0123456789abcdef nonce)

set(run "${WORK}/site-${nonce}")
file(COPY "${SOURCE}" DESTINATION "${run}")

set(src "${run}/source")
set(site "${run}/preview")
set(prefix /test/deep/docs/)
set(args --source "${src}" --repo-root "${REPO}" --inventory-dir "${INVENTORY_DIR}" --base-url "${prefix}")


function(invoke command output)
	execute_process(COMMAND "${TOOL}" "${command}" ${args} --output "${output}" ${ARGN}
		RESULT_VARIABLE code OUTPUT_VARIABLE stdout ERROR_VARIABLE stderr
	)
	if (NOT "${code}" STREQUAL "0")
		message(FATAL_ERROR "${command} failed: ${stdout}${stderr}")
	endif ()

	if (NOT "${stderr}" STREQUAL "")
		message(FATAL_ERROR "Unexpected stderr from ${command}: ${stderr}")
	endif ()

	if (NOT stdout MATCHES [[Checking HTML pages [0-9]+/[0-9]+ \(100%\)]]
		OR NOT stdout MATCHES [[Checking links and anchors [0-9]+/[0-9]+ \(100%\)]])
		message(FATAL_ERROR "Missing verification progress for ${command}: ${stdout}")
	endif ()

	set(progress "${stdout}" PARENT_SCOPE)
endfunction()


function(catalog_lists file result)
	file(READ "${file}" remaining)
	set(lists "")

	while(TRUE)
		string(FIND "${remaining}" [[<ul class="api-index">]] start)
		if (start EQUAL -1)
			break()
		endif ()

		string(SUBSTRING "${remaining}" ${start} -1 remaining)
		string(FIND "${remaining}" "</ul>" end)

		if (end EQUAL -1)
			message(FATAL_ERROR "Unclosed API index in ${file}")
		endif ()

		math(EXPR length "${end} + 5")
		string(SUBSTRING "${remaining}" 0 ${length} list)

		string(APPEND lists "${list}")
		string(SUBSTRING "${remaining}" ${length} -1 remaining)
	endwhile()

	if (lists STREQUAL "")
		message(FATAL_ERROR "Missing symbol lists in ${file}")
	endif ()

	set(${result} "${lists}" PARENT_SCOPE)
endfunction()


function(assert_contains content needle description)
	string(FIND "${content}" "${needle}" found)
	if (found EQUAL -1)
		message(FATAL_ERROR "${description}: missing ${needle}")
	endif ()
endfunction()


invoke(build "${site}")
invoke(check "${site}")

if (PYTHON)
	execute_process(COMMAND "${PYTHON}" -B "${CMAKE_CURRENT_LIST_DIR}/static_prefix.py"
		--site "${site}" --prefix "${prefix}"
		COMMAND_ERROR_IS_FATAL ANY
	)
endif ()

file(READ "${site}/en/modules/http-index.html" http_module)
file(READ "${site}/repo-files/examples/http/index.html" http_directory)
file(READ "${site}/repo-files/examples/http/client.cpp.html" http_source)

if (NOT http_module MATCHES [[href="../../repo-files/examples/http/index.html"]]
		OR NOT http_directory MATCHES [[href="client.cpp.html"]]
		OR NOT http_source MATCHES [[<code class="language-cpp">]])
	message(FATAL_ERROR "Expected offline source navigation from HTTP module to example directory and C++ source")
endif ()

foreach (locale en zh-CN)
	file(READ "${site}/${locale}/getting-started/first-core-application.html" tutorial)

	foreach (url IN ITEMS "build-install.html" "../core/exit.html" "../../repo-files/examples/core/execution.cpp.html")
		assert_contains("${tutorial}" "href=\"${url}\"" "${locale} first Core application")
	endforeach ()

	file(READ "${site}/${locale}/crypto/hash-encode-verify.html" crypto_guide)
	assert_contains("${crypto_guide}" [[href="symbols/riwo-crypto-base64-encode.html#encode-text"]] "${locale} overload link")

	set(index_root "${site}/${locale}/reference/api-index")
	file(READ "${index_root}.html" overview)

	string(FIND "${overview}" [[<main class="article"]] main_start)
	string(SUBSTRING "${overview}" ${main_start} -1 overview_main)

	string(FIND "${overview_main}" "</main>" main_end)
	string(SUBSTRING "${overview_main}" 0 ${main_end} overview_main)

	if (overview_main MATCHES [[class="api-index"]])
		message(FATAL_ERROR "The API overview contains an embedded catalog in ${locale}")
	endif ()

	foreach (component IN ITEMS core system coro crypto http websocket msgbus toolkit)
		assert_contains("${overview_main}" "href=\"api-index-${component}.html\"" "${locale} API overview")
		assert_contains("${overview_main}" "id=\"${component}\"" "${locale} API overview")

		catalog_lists("${index_root}-${component}.html" ${component}_catalog)
		if (${component}_catalog MATCHES [[href="[^"]*#]])
			message(FATAL_ERROR "The ${locale} ${component} index must open symbols at the top of the page")
		endif ()
	endforeach ()

	assert_contains("${core_catalog}"
		[[<li><a href="../core/exec.html"><code>riwo::exec</code></a></li>]] "${locale} Core API index"
	)
	assert_contains("${core_catalog}"
		[[<a href="../core/as-expected.html"><code>riwo::as_expected_t</code></a>]] "${locale} Core API index"
	)
	file(READ "${site}/${locale}/core/concurrency-primitives-api.html" concurrency)

	foreach (name IN ITEMS lock_free_queue lock_free_queue_base basic_atomic_mutex basic_atomic_shared_mutex)
		string(REPLACE "_" "-" slug "${name}")
		assert_contains("${core_catalog}" "href=\"../core/${slug}.html\"><code>riwo::${name}</code>" "${locale} Core API index")
		assert_contains("${concurrency}" "href=\"${slug}.html\">riwo::${name}</a>" "${locale} concurrency overview")
	endforeach ()

	file(READ "${site}/${locale}/core/lock-free-queue.html" queue)
	file(READ "${site}/${locale}/core/basic-atomic-mutex.html" mutex)

	assert_contains("${queue}" [[href="#queue-enqueue-copy"]] "${locale} queue member list")
	assert_contains("${mutex}" [[href="#atomic-mutex-lock"]] "${locale} mutex member list")

	if (queue MATCHES [[id="atomic-mutex-lock"]] OR mutex MATCHES [[id="queue-enqueue-copy"]]
		OR concurrency MATCHES [[class="api-signature"]])
		message(FATAL_ERROR "Queue and mutex declarations must appear only on their own ${locale} pages")
	endif ()

	# This nested field is authored separately from the logger class.
	file(READ "${site}/${locale}/toolkit/logging-api.html" logger)
	assert_contains("${logger}" [[id="ref-logger"]] "${locale} logger declaration")

	assert_contains("${logger}" [[id="toolkit-field-logger-config-path"]] "${locale} logger config member")
	assert_contains("${logger}" [[href="#toolkit-field-logger-config-path"]] "${locale} logger member list")

	if (core_catalog MATCHES "riwo::as_expected_t::" OR msgbus_catalog MATCHES "riwo::msgbus::topic_state::store::")
		message(FATAL_ERROR "A constructor, member or nested type leaked into the ${locale} API index")
	endif ()

	assert_contains("${system_catalog}" [[<code>riwo::system::app_paths</code>]] "${locale} System API index")
	assert_contains("${coro_catalog}" [[<code>riwo::coro::basic_semaphore</code>]] "${locale} Coroutine API index")

	assert_contains("${websocket_catalog}" [[<code>riwo::websocket::frame_parser</code>]] "${locale} WebSocket API index")
	assert_contains("${msgbus_catalog}" [[<code>riwo::msgbus::domain</code>]] "${locale} Msgbus API index")
	assert_contains("${toolkit_catalog}" [[<code>riwo::toolkit::logger</code>]] "${locale} Toolkit API index")

	foreach (needle IN ITEMS [[href="../http/basic-client.html"><code>riwo::http::basic_client</code>]]
							[[href="../http/request.html"><code>riwo::http::request</code>]]
							[[href="../http/basic-reply.html"><code>riwo::http::basic_reply</code>]])
		assert_contains("${http_catalog}" "${needle}" "${locale} HTTP API index")
	endforeach ()

	if (http_catalog MATCHES [[#(client-fetch|client-constructor-default|client-open-with-method|set-borrowed-body|save-file-stream)"]]
			OR http_catalog MATCHES [[<code>riwo::http::(basic_client::|proxy_type::automatic|proxy_policy::forward_proxy)]])
		message(FATAL_ERROR "Unexpected HTTP member in ${locale} module index")
	endif ()

	if (coro_catalog MATCHES [[#try-acquire-for(-on)?"]])
		message(FATAL_ERROR "Unexpected semaphore member in ${locale} module index")
	endif ()

	string(REGEX MATCHALL [[<li><a href="\.\./crypto/symbols/riwo-crypto-base64-encode\.html"><code>riwo::crypto::base64_encode</code></a></li>]]
		base64_links "${crypto_catalog}")
	list(LENGTH base64_links base64_count)

	if (NOT base64_count EQUAL 1)
		message(FATAL_ERROR "Expected one base64_encode index entry in ${locale}, got ${base64_count}")
	endif ()

	file(READ "${site}/${locale}/http/client-api.html" client_overview)

	foreach (needle [[id="client-send"]] [[href="basic-client.html#client-send"]])
		string(FIND "${client_overview}" "${needle}" found)

		if (found EQUAL -1)
			message(FATAL_ERROR "Missing legacy HTTP overview anchor or destination in ${locale}: ${needle}")
		endif ()
	endforeach ()

	file(READ "${site}/${locale}/http/basic-client.html" client_reference)

	foreach (needle [[class="api-synopsis"]] [[href="#client-constructor-default"]] [[href="#client-fetch"]])
		string(FIND "${client_reference}" "${needle}" found)

		if (found EQUAL -1)
			message(FATAL_ERROR "Missing client synopsis or member link in ${locale}: ${needle}")
		endif ()
	endforeach ()

	foreach (needle [=[<pre class="api-signature"><code class="language-cpp">template &lt;typename Token = use_sync_t&gt;
[[nodiscard]] auto fetch(request, Token &amp;&amp;token = {})
	requires core_concepts::dis_detached_tf_opt_token&lt;Token,error_code,reply_t&gt;;</code></pre>]=]
			[[id="client-fetch"]])
		string(FIND "${client_reference}" "${needle}" found)

		if (found EQUAL -1)
			message(FATAL_ERROR "Missing formatted API declaration or member anchor in ${locale}: ${needle}")
		endif ()
	endforeach ()

	file(READ "${site}/${locale}/crypto/symbols/riwo-crypto-base64-encode.html" base64)
	assert_contains("${base64}" [[<h1>riwo::crypto::base64_encode</h1>]] "${locale} Base64 reference")

	# Check the links in the breadcrumb itself, independent of the sidebar and related pages.
	file(READ "${site}/${locale}/core/symbols/riwo-strtls-is-alpha.html" alpha)
	string(REGEX MATCH [[<nav class="breadcrumbs".*</nav><h1>]] trail "${alpha}")

	foreach (target IN ITEMS ../../index.html ../../modules/core-index.html ../../reference/api-index-core.html ../string-tools-api.html)
		assert_contains("${trail}" "<a href=\"${target}\">" "${locale} is_alpha breadcrumb")
	endforeach ()

	assert_contains("${alpha}" [[<code>&lt;riwo/core/string_tools.h&gt;</code> · CMake <code>Riwo::core</code></p>]]
		"${locale} reference header without a separate introduction version")

	foreach (anchor encode-bytes encode-text)
		assert_contains("${base64}" "id=\"${anchor}\"" "${locale} Base64 reference")
	endforeach ()

	assert_contains("${client_reference}" [[id="client-open-with-method"]] "${locale} HTTP client reference")
	file(READ "${site}/${locale}/http/request.html" request)

	assert_contains("${request}" [[id="set-borrowed-body"]] "${locale} HTTP request reference")
	file(READ "${site}/${locale}/http/basic-reply.html" reply)

	assert_contains("${reply}" [[id="save-file-stream"]] "${locale} HTTP reply reference")
	set(semaphore_template "template &lt;typename Rep, typename Period&gt;\n[[nodiscard]] awaitable&lt;bool&gt; try_acquire_for (\n\tconst duration&lt;Rep,Period&gt; &amp;timeout\n);")

	file(READ "${site}/${locale}/coro/semaphore-api.html" semaphore)

	foreach (needle "${semaphore_template}</code>" [[class="api-synopsis"]] [[class="api-kind"]]
			[[href="#try-acquire-for"><code>try_acquire_for(timeout)]] [[href="#try-acquire-for-on"><code>try_acquire_for(exec, timeout)]])
		string(FIND "${semaphore}" "${needle}" found)

		if (found EQUAL -1)
			message(FATAL_ERROR "Missing API member presentation in ${locale}: ${needle}")
		endif ()
	endforeach ()
endforeach ()

# The main entry should let readers open a document directly, even without JS.
file(READ "${src}/shared/locales.json" locales)
file(READ "${src}/shared/page-map.json" page_map)

string(JSON default_locale GET "${locales}" default_locale)
string(JSON first_slug GET "${page_map}" pages 0 slug)

file(READ "${site}/index.html" home)
string(FIND "${home}" "href=\"${default_locale}/${first_slug}.html\"" first_link)

if (first_link EQUAL -1 OR NOT home MATCHES [[data-theme="dark"]])
	message(FATAL_ERROR "Expected a dark homepage with a direct link to a default-language document")
endif ()

# Task entries and topic disclosures together cover the complete locale index.
foreach (locale en zh-CN)
	assert_contains("${home}" "<link rel=\"alternate\" hreflang=\"${locale}\" href=\"${locale}/index.html\">"
		"Homepage language preference"
	)
	file(READ "${site}/${locale}/index.html" landing)

	if (landing MATCHES [[<link rel="alternate"]])
		message(FATAL_ERROR "The explicit ${locale} homepage must open in its URL language")
	endif ()

	# Check the article itself. The sidebar already links to every module.
	set(module_guides getting-started/introduction getting-started/build-install cmake/options-reference)
	foreach (guide IN LISTS module_guides)
		file(READ "${site}/${locale}/${guide}.html" article)

		string(FIND "${article}" [[<h2 id="overview">]] start)
		string(FIND "${article}" [[<h2 id="behavior">]] end)

		math(EXPR length "${end} - ${start}")
		string(SUBSTRING "${article}" ${start} ${length} "${guide}_overview")
	endforeach ()

	file(READ "${site}/${locale}/examples/catalog.html" examples)
	string(FIND "${landing}" [[<section id="websocket">]] socket_start)
	string(SUBSTRING "${landing}" ${socket_start} -1 socket_help)

	string(JSON page_count LENGTH "${page_map}" pages)
	math(EXPR last_page "${page_count} - 1")

	foreach (i RANGE 0 ${last_page})
		string(JSON slug GET "${page_map}" pages ${i} slug)
		string(FIND "${landing}" "href=\"${slug}.html\"" linked)

		if (linked EQUAL -1)
			message(FATAL_ERROR "Missing homepage entry for ${locale}/${slug}")
		endif ()

		if (slug MATCHES "^modules/")
			string(JSON module GET "${page_map}" pages ${i} module)
			set(link "<a href=\"../${slug}.html\">${module}</a>")

			foreach (guide IN LISTS module_guides)
				assert_contains("${${guide}_overview}" "${link}" "${locale}/${guide} overview")
			endforeach ()

			assert_contains("${examples}" "${link}</h3>" "${locale} example catalog")

			if (module STREQUAL "HTTP" OR module STREQUAL "WebSocket")
				assert_contains("${socket_help}"
					"<a href=\"${slug}.html\">${module}</a>" "${locale} WebSocket setup"
				)
			endif ()
		endif ()
	endforeach ()
endforeach ()

# The API index opens as a nested reference branch even with scripts disabled.
foreach (locale en zh-CN)
	file(READ "${site}/${locale}/reference/api-index.html" reference)

	if (locale STREQUAL "en")
		set(index_label "API index")
		set(overview_label "Overview")
	else ()
		set(index_label "API 索引")
		set(overview_label "概览")
	endif ()

	assert_contains("${reference}" [[<details data-branch="&quot;API Reference&quot;/" open>]] "${locale} API reference branch")
	assert_contains("${reference}" [[href="../cmake/options-reference.html"]] "${locale} API reference branch")

	assert_contains("${reference}"
		"<details data-branch=\"&quot;API Reference&quot;/&quot;API Index&quot;/\" open><summary>${index_label}</summary><ul><li><a href=\"api-index.html\" aria-current=\"page\">${overview_label}"
		"${locale} API index branch"
	)
	file(READ "${site}/${locale}/reference/api-index-core.html" core_index)
	assert_contains("${core_index}" [[href="api-index-core.html" aria-current="page"]] "${locale} Core API index navigation")

	# A topic remains a link and exposes all its symbols before any child is visited.
	set(branch "topic:api.core.cxx-container-concepts")
	file(READ "${site}/${locale}/core/cxx-container-concepts-api.html" topic)
	file(READ "${site}/${locale}/core/symbols/riwo-is-iterator.html" symbol)
	assert_contains("${topic}"
		"<details data-branch=\"${branch}\"><summary><a href=\"cxx-container-concepts-api.html\" aria-current=\"page\">"
		"${locale} expandable topic")
	assert_contains("${symbol}"
		"<details data-branch=\"${branch}\" open><summary><a href=\"../cxx-container-concepts-api.html\">"
		"${locale} expanded symbol topic")
	assert_contains("${symbol}" [[<li><a href="riwo-is-iterator.html" aria-current="page">is_iterator</a></li>]]
		"${locale} current symbol")

	# Other articles share the same links, relative to the topic's URL.
	assert_contains("${core_index}" "src=\"../../assets/navigation/${locale}.js\"" "${locale} sidebar script")
	assert_contains("${core_index}" "<li data-branch=\"${branch}\"><a href=\"../core/cxx-container-concepts-api.html\">"
		"${locale} sidebar topic")
	file(READ "${site}/assets/navigation/${locale}.js" navigation)
	string(REPLACE "window.riwoReferenceIndex = " "" navigation "${navigation}")
	string(REGEX REPLACE ";[\r\n]*$" "" navigation "${navigation}")
	string(JSON count LENGTH "${navigation}" "${branch}")
	if (count LESS 2)
		message(FATAL_ERROR "Missing ${locale} iterator siblings")
	endif ()
	math(EXPR last "${count} - 1")
	foreach (i RANGE 0 ${last})
		string(JSON url GET "${navigation}" "${branch}" ${i} 0)
		string(JSON label GET "${navigation}" "${branch}" ${i} 1)
		assert_contains("${topic}" "<li><a href=\"${url}\">${label}</a></li>" "${locale} topic child")
		if (NOT label STREQUAL "is_iterator")
			get_filename_component(filename "${url}" NAME)
			assert_contains("${symbol}" "<li><a href=\"${filename}\">${label}</a></li>" "${locale} symbol sibling")
		endif ()
	endforeach ()
endforeach ()

invoke(build "${run}/second")

file(GLOB_RECURSE files LIST_DIRECTORIES false RELATIVE "${site}" "${site}/*")
file(GLOB_RECURSE second LIST_DIRECTORIES false RELATIVE "${run}/second" "${run}/second/*")

if (NOT files STREQUAL second)
	message(FATAL_ERROR "Two builds produced different sets of files")
endif ()

foreach (file IN LISTS files)
	file(SHA256 "${site}/${file}" first_hash)
	file(SHA256 "${run}/second/${file}" second_hash)

	if (NOT first_hash STREQUAL second_hash)
		message(FATAL_ERROR "Two builds differ at ${file}")
	endif ()
endforeach ()

# A stale symbol anchor breaks the search jump even if the page URL is valid.
foreach (locale en zh-CN)
	file(READ "${site}/assets/search/${locale}.json" offline_search)

	assert_contains("${offline_search}" [["name":"riwo::lock_free_queue","primary":true]] "${locale} queue page search")
	assert_contains("${offline_search}" [["name":"riwo::http::basic_client::fetch","primary":false]] "${locale} client member search")

	assert_contains("${offline_search}" [["anchor":"client-fetch","id":"riwo.http.client.fetch"]] "${locale} offline member search")
	assert_contains("${offline_search}" [["anchor":"encode-bytes","id":"riwo.crypto.base64-encode.bytes"]] "${locale} offline overload search")

	assert_contains("${offline_search}" [["anchor":"encode-text","id":"riwo.crypto.base64-encode.text"]] "${locale} offline overload search")
endforeach ()

set(search_path "${site}/assets/search/en.json")
file(READ "${search_path}" search)

string(REPLACE "\"anchor\":\"exec\"" "\"anchor\":\"missing-symbol-anchor\"" stale_search "${search}")
file(WRITE "${search_path}" "${stale_search}")

execute_process(COMMAND "${TOOL}" check ${args} --output "${site}"
	RESULT_VARIABLE code ERROR_VARIABLE error
)
if ("${code}" STREQUAL "0" OR NOT error MATCHES "stale symbol riwo.core.exec")
	message(FATAL_ERROR "Broken search symbol anchor passed inspection: ${error}")
endif ()

file(WRITE "${search_path}" "${search}")
set(catalog_path "${site}/en/reference/api-index-core.html")

file(READ "${catalog_path}" catalog)
string(REPLACE [[href="../core/exec.html"><code>riwo::exec]] [[href="../core/exec.html#exec"><code>riwo::exec]] fragment "${catalog}")

file(WRITE "${catalog_path}" "${fragment}")
execute_process(COMMAND "${TOOL}" check ${args} --output "${site}" RESULT_VARIABLE code ERROR_VARIABLE error)

if (code EQUAL 0 OR NOT error MATCHES "must link to the top of the symbol page")
	message(FATAL_ERROR "A valid anchor on a symbol page passed index inspection: ${error}")
endif ()

string(REPLACE [[<li><a href="../core/exec.html"><code>riwo::exec</code></a></li>]] "" orphan "${catalog}")
file(WRITE "${catalog_path}" "${orphan}")

execute_process(COMMAND "${TOOL}" check ${args} --output "${site}" RESULT_VARIABLE code ERROR_VARIABLE error)

if (code EQUAL 0 OR NOT error MATCHES "missing the API catalog link for riwo.core.exec")
	message(FATAL_ERROR "Orphaned symbol passed site inspection: ${error}")
endif ()

file(WRITE "${catalog_path}" "${catalog}")
string(REPLACE "</main>" "</article>" malformed "${home}")

file(WRITE "${site}/index.html" "${malformed}")
execute_process(COMMAND "${TOOL}" check ${args} --output "${site}" RESULT_VARIABLE code ERROR_VARIABLE error)

if (code EQUAL 0 OR NOT error MATCHES "unexpected HTML closing tag")
	message(FATAL_ERROR "Malformed HTML passed site inspection: ${error}")
endif ()

file(WRITE "${site}/index.html" "${home}")

# Set review states in the fixture so the test also works after real pages ship.
foreach (manifest page-map api-manifest examples)
	set(path "${src}/shared/${manifest}.json")
	file(READ "${path}" contents)

	string(REGEX REPLACE "\"status\"[ \t\r\n]*:[ \t\r\n]*\"[^\"]+\"" [["status":"draft"]] contents "${contents}")
	file(WRITE "${path}" "${contents}")
endforeach ()

# Publish the English Core index and rebuild into the same preview directory.
# Draft references must disappear from the files, symbol index and language menu.
file(READ "${src}/shared/page-map.json" pages)
string(JSON total LENGTH "${pages}" pages)

math(EXPR last "${total} - 1")
set(slug "reference/api-index-core")

foreach (i RANGE 0 ${last})
	string(JSON current_slug GET "${pages}" pages ${i} slug)

	if (current_slug STREQUAL slug)
		string(JSON pages SET "${pages}" pages ${i} localizations en status "\"published\"")
		break()
	endif ()
endforeach ()

file(WRITE "${src}/shared/page-map.json" "${pages}")
invoke(build "${site}" --published-only)

assert_contains("${progress}" "Rendering en articles 1/1 (100%)" "Published article count")
assert_contains("${progress}" "Rendering zh-CN articles (none)" "Empty translation count")
invoke(check "${site}" --published-only)

if (EXISTS "${site}/repo-files/examples/http/client.cpp.html")
	message(FATAL_ERROR "Published-only build retained a source view from a draft walkthrough")
endif ()

if (NOT EXISTS "${site}/en/${slug}.html" OR EXISTS "${site}/zh-CN/${slug}.html")
	message(FATAL_ERROR "Published output includes the wrong translations")
endif ()

file(READ "${site}/en/${slug}.html" article)
if (NOT article MATCHES "zh-CN/index.html")
	message(FATAL_ERROR "Missing language fallback on partially translated page")
endif ()

if (article MATCHES [[href="\.\./core/exec\.html]] OR EXISTS "${site}/en/crypto/symbols/riwo-crypto-base64-encode.html")
	message(FATAL_ERROR "Published API index leaks a draft symbol")
endif ()

file(READ "${site}/assets/search/en.json" published_search)
string(JSON symbol_count LENGTH "${published_search}" 0 symbols)

if (NOT symbol_count EQUAL 0)
	message(FATAL_ERROR "Published search includes draft symbols")
endif ()

# Check an actual generated artifact, including fragment targets, independently
# of the build command and of the source-manifest validator.
file(APPEND "${site}/index.html" "<a href=\"#missing-site-anchor\">broken link</a>")

execute_process(COMMAND "${TOOL}" check ${args} --output "${site}" --published-only
	RESULT_VARIABLE code ERROR_VARIABLE error
)
if ("${code}" STREQUAL "0" OR NOT error MATCHES "missing-site-anchor")
	message(FATAL_ERROR "Broken generated anchor passed inspection: ${error}")
endif ()

file(REMOVE_RECURSE "${run}")
