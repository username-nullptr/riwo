// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/toolkit/args_parser.h>
#include <iostream>

// docs:begin toolkit.args-parser.parse
int main(int argc, const char *const argv[])
{
	using parser_t = riwo::toolkit::args_parser;
	parser_t cli (
		"Usage: args_parser [global options] [convert [options]] [input ...]"
	);
	cli.add_group("-o,--output", "Output file", "path")
	   .add_flag("-v,--verbose", "Enable verbose output", "verbose")
	   .set_version("Riwo example 1.0")
	   .enable_h();

	cli.add_command("convert", "Inspect arguments for a conversion")
	   .add_group("-f,--format", "Output format", "format")
	   .enable_h();

	auto [status, options, positional, command, message] =
		cli.parse(argc, argv);

	switch( status )
	{
	case parser_t::parse_status::help:
	case parser_t::parse_status::version:
		std::cout << message;
		return 0;

	case parser_t::parse_status::error:
		std::cerr << message << '\n';
		return 2;

	case parser_t::parse_status::success:
		break;
	}
	if( not command.empty() )
		std::cout << "command = " << command << '\n';

	for(const auto &[name, value] : options)
		std::cout << name << " = " << value.to_string() << '\n';

	for(const auto &argument : positional)
		std::cout << "positional = " << argument << '\n';
	return 0;
}
// docs:end toolkit.args-parser.parse
