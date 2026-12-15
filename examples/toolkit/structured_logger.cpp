// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/core/asio.h>
#include <riwo/toolkit/logger.h>
#include <iostream>

int main(int argc, const char *const argv[])
{
	// docs:begin toolkit.structured-logger.context
	using riwo::toolkit::logger;
	auto &log = logger::instance("requests");

	logger::config_t config;
	config.output_format = logger::output_format_t::json_lines;

	if( argc > 1 )
		config.path = argv[1];

	if( auto result = log.set_config(config); not result )
	{
		std::cerr << "Could not configure logger: " << result.error().message() << '\n';
		return 1;
	}
	logger::fields_t context {
		{"request_id", "req-42"},
		{"module", "api"}
	};
	log.write_fields(logger::level_t::info,
		{__FILE__, __func__, __LINE__}, "Request accepted", context
	);
	asio::io_context io;
	asio::post(io, [&log, context]() mutable
	{
		context.emplace("duration_ms", 8);
		context.emplace("cache_hit", true);

		log.write_fields(logger::level_t::info,
			{__FILE__, __func__, __LINE__}, "Request complete", context
		);
	});
	io.run();
	log.flush();
	// docs:end toolkit.structured-logger.context
	return 0;
}
