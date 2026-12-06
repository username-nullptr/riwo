// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "http_head_parser.h"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	if( size == 0 or size > RIWO_FUZZ_MAX_LENGTH )
		return 0;

	const bool head_request = (data[0] & 1U) != 0;
	riwo::http::v1::response_parser contiguous({}, head_request);
	riwo::http::v1::response_parser fragmented({}, head_request);
	riwo::test::verify_head_fragmentation(contiguous, fragmented, data + 1, size - 1,
		[](const riwo::http::response_head &lhs, const riwo::http::response_head &rhs) {
			return lhs.status == rhs.status and lhs.status.text() == rhs.status.text();
		});
	return 0;
}
