# SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
# SPDX-License-Identifier: MIT

cmake_minimum_required(VERSION 3.23)

string(RANDOM LENGTH 16 ALPHABET 0123456789abcdef nonce)

set(run "${WORK}/inventory-${nonce}")
set(shared "${run}/doc/source/shared")
set(inventory_dir "${run}/output/doc/api")

file(MAKE_DIRECTORY "${shared}" "${inventory_dir}" "${run}/riwo/core")

file(WRITE "${shared}/page-map.json"
	[[{"pages":[{"id":"module.core","module":"Core"}]}]]
)
file(WRITE "${inventory_dir}/api-headers.json" [[{
	"headers":[{"path":"riwo/core/example.h","source":"riwo/core/example.h","component":"core","classification":"public"}]
}]])

file(WRITE "${shared}/api-manifest.json" [[{"entities":[]}]])
file(WRITE "${shared}/api-review.json" [[{
	"contract_version":1,"compatibility_aliases":[],
	"groups":[{"id":"sample","module":"Core","page_id":"module.core","reason":"Verify both overloads."}],
	"headers":{"riwo/core/example.h":"sample"}
}]])

set(header "${run}/riwo/core/example.h")

file(WRITE "${header}" [[
namespace riwo {
class sample {
	void hidden();
public:
	int value() const;
#if RIWO_OPTION
	int value(int fallback) const;
#endif
};
}
]])


function(inventory expect)
	execute_process(COMMAND "${TOOL}" inventory --repo-root "${run}" --inventory-dir "${inventory_dir}" ${ARGN}
		RESULT_VARIABLE result OUTPUT_VARIABLE out ERROR_VARIABLE err
	)
	if (expect STREQUAL "pass")
		if (NOT result STREQUAL "0")
			message(FATAL_ERROR "Inventory failed: ${out}${err}")
		endif ()

	elseif (result STREQUAL "0" OR NOT err MATCHES "${expect}")
		message(FATAL_ERROR "Expected ${expect}: ${out}${err}")
	endif ()
endfunction()


inventory(pass)
if (EXISTS "${inventory_dir}/api-candidates" OR EXISTS "${shared}/api-candidates")
	message(FATAL_ERROR "Read-only inventory unexpectedly wrote candidate snapshots")
endif ()

inventory(pass --write-inventory)
file(READ "${inventory_dir}/api-candidates/core.json" snapshot)

string(JSON count LENGTH "${snapshot}" headers 0 declarations)
string(JSON feature GET "${snapshot}" headers 0 declarations 2 conditions 0)

if (NOT count EQUAL 3 OR NOT feature STREQUAL "RIWO_OPTION" OR snapshot MATCHES "hidden")
	message(FATAL_ERROR "Inventory lost access, overload or feature information")
endif ()

file(APPEND "${header}" "\nnamespace riwo { void another(); }\n")

inventory("candidates changed for core" --check-inventory)
inventory(pass --write-inventory)

inventory(pass --check-inventory)
inventory("complete coverage required" --require-complete-coverage)

file(READ "${shared}/api-review.json" policy)
string(JSON missing_group REMOVE "${policy}" headers riwo/core/example.h)

file(WRITE "${shared}/api-review.json" "${missing_group}")
inventory("assign a review group")

string(JSON policy SET "${policy}" disposition_batches [=[["core.json"]]=])
file(WRITE "${shared}/api-review.json" "${policy}")

inventory("missing disposition batch")
file(WRITE "${shared}/api-manifest.json" [[{"entities":[
	{"entity_id":"sample","header":"riwo/core/example.h","qualified_name":"riwo::sample","kind":"type","signature":"class sample"},
	{"entity_id":"sample.value","header":"riwo/core/example.h","qualified_name":"riwo::sample::value","kind":"function","signature":"int value() const;"}
]}]])

set(dispositions "${shared}/api-dispositions/core.json")

file(WRITE "${dispositions}" [[{
	"contract_version":1,
	"component":"core",
	"reviewed_headers":["riwo/core/example.h"],
	"candidate_count":4,
	"dispositions":[
		{"header":"riwo/core/example.h","kind":"class","scope":"riwo","name":"sample",
		 "signature":"class sample","disposition":"indexed","entity_id":"sample"},
		{"header":"riwo/core/example.h","kind":"function","scope":"riwo::sample","name":"value",
		 "signature":"int value(int fallback) const;","conditions":["RIWO_OPTION"],"disposition":"documented-under",
		 "parent_entity_id":"sample.value","reason":"The value reference covers the optional fallback overload."},
		{"header":"riwo/core/example.h","kind":"function","scope":"riwo","name":"another",
		 "signature":"void another();","disposition":"excluded","reason":"Implementation hook for the fixture."}
	]
}]])

file(READ "${dispositions}" coverage)
inventory(pass --write-inventory)
inventory(pass --require-complete-coverage)

string(JSON stale SET "${coverage}" dispositions 0 name [["renamed"]])
file(WRITE "${dispositions}" "${stale}")

inventory("stale disposition")
string(JSON wrong_parent SET "${coverage}" dispositions 1 parent_entity_id [["missing"]])

file(WRITE "${dispositions}" "${wrong_parent}")
inventory("unknown parent entity")

string(JSON blank_reason SET "${coverage}" dispositions 2 reason [[" "]])
file(WRITE "${dispositions}" "${blank_reason}")

inventory("missing disposition reason")
string(JSON missing_decision REMOVE "${coverage}" dispositions 2)

file(WRITE "${dispositions}" "${missing_decision}")
inventory("missing disposition")

file(WRITE "${dispositions}" "${coverage}")
file(READ "${header}" updated_header)

string(REPLACE "RIWO_OPTION" "RIWO_OTHER_OPTION" updated_header "${updated_header}")
file(WRITE "${header}" "${updated_header}")

inventory(pass --write-inventory)
inventory("missing disposition")

# Use the real page map to exercise overload grouping and count the indexed
# declarations independently of the report's classification logic.
file(COPY "${INVENTORY_DIR}/api-headers.json" DESTINATION "${inventory_dir}")
execute_process(COMMAND "${TOOL}" inventory --coverage-report --require-complete-coverage
	--repo-root "${REPO}" --source "${SOURCE}" --inventory-dir "${inventory_dir}"
	COMMAND_ERROR_IS_FATAL ANY
)
file(READ "${inventory_dir}/API_COVERAGE.md" report)
file(READ "${SOURCE}/shared/api-manifest.json" manifest)

string(JSON indexed LENGTH "${manifest}" entities)

if (NOT report MATCHES [[\| Total \| [0-9]+ \| ([0-9]+) \| ([0-9]+) \| ([0-9]+) \| ([0-9]+) \| ([0-9]+) \| 0 \| ([0-9]+) \|]])
	message(FATAL_ERROR "Missing complete coverage totals in ${report}")
endif ()

math(EXPR classified "${CMAKE_MATCH_2} + ${CMAKE_MATCH_3} + ${CMAKE_MATCH_4} + ${CMAKE_MATCH_5}")

if (NOT classified EQUAL CMAKE_MATCH_1 OR NOT indexed EQUAL CMAKE_MATCH_2
		OR CMAKE_MATCH_6 GREATER indexed OR CMAKE_MATCH_6 EQUAL 0)
	message(FATAL_ERROR "Inconsistent API coverage totals: ${CMAKE_MATCH_0}")
endif ()

file(REMOVE_RECURSE "${run}")
