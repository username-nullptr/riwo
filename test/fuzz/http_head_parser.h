// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_TEST_FUZZ_HTTP_HEAD_PARSER_H
#define RIWO_TEST_FUZZ_HTTP_HEAD_PARSER_H

#include <riwo/http/protocol/v1/codec.h>
#include <algorithm>
#include <cstdlib>

namespace riwo::test
{

template <typename Parser>
void verify_head_fragmentation(Parser &contiguous, Parser &fragmented,
	const uint8_t *data, size_t size, auto same_head)
{
	const auto whole = contiguous.ingest(riwo::const_buffer(data, size));
	if( whole )
	{
		const bool complete = whole->head.has_value();
		if( contiguous.complete() != complete or whole->needs_input == complete or
			whole->consumed > size or (not complete and whole->consumed != size) )
			std::abort();
	}
	for(size_t offset = 0; offset < size; ++offset)
	{
		const auto part = fragmented.ingest(riwo::const_buffer(data + offset, 1));
		if( not part )
		{
			if( whole )
				std::abort();
			return;
		}
		const bool complete = part->head.has_value();
		if( part->consumed != 1 or fragmented.complete() != complete or
			part->needs_input == complete )
			std::abort();

		if( complete )
		{
			if( not whole or not whole->head or whole->consumed != offset + 1 )
				std::abort();
			const auto &lhs = *whole->head;
			const auto &rhs = *part->head;
			if( lhs.version != rhs.version or lhs.framing != rhs.framing or
				lhs.content_length != rhs.content_length or
				lhs.close_after_message != rhs.close_after_message or
				lhs.head.upgrade_protocol != rhs.head.upgrade_protocol or
				not std::ranges::equal(lhs.head.headers, rhs.head.headers) or
				not same_head(lhs.head, rhs.head) )
				std::abort();
			return;
		}
	}
	if( not whole or whole->head )
		std::abort();
}

} //namespace riwo::test

#endif //RIWO_TEST_FUZZ_HTTP_HEAD_PARSER_H
