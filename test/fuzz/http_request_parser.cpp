// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "http_head_parser.h"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
	if( size > RIWO_FUZZ_MAX_LENGTH )
		return 0;

	riwo::http::v1::request_parser contiguous;
	riwo::http::v1::request_parser fragmented;
	riwo::test::verify_head_fragmentation(contiguous, fragmented, data, size,
		[](const riwo::http::request_head &lhs, const riwo::http::request_head &rhs) {
			return lhs.method == rhs.method and lhs.url.to_string() == rhs.url.to_string() and
				lhs.scheme == rhs.scheme and lhs.authority == rhs.authority and
				lhs.target == rhs.target and lhs.connect_protocol == rhs.connect_protocol;
		});
	return 0;
}
