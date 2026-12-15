// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <riwo/system/environment.h>
#include <riwo/toolkit/config.h>
#include <iostream>

namespace
{

using namespace riwo::toolkit;

[[nodiscard]] std::string_view source_name(config_source source)
{
	switch(source)
	{
	case config_source::default_value: return "default"    ;
	case config_source::ini_file     : return "INI"        ;
	case config_source::environment  : return "environment";
	case config_source::command_line : return "CLI"        ;
	}
	return "unknown source";
}

[[nodiscard]] std::string_view describe(config_error_code code)
{
	switch(code)
	{
	case config_error_code::invalid_field: return "invalid schema field"  ;
	case config_error_code::missing      : return "missing required value";
	case config_error_code::invalid_type : return "invalid value type"    ;
	case config_error_code::out_of_range : return "value out of range"    ;
	case config_error_code::source_error : return "source lookup failed"  ;
	}
	return "unknown error";
}

} //namespace

int main(int argc, const char *const argv[])
{
	// docs:begin toolkit.config.resolve
	using namespace riwo::toolkit;

	args_parser cli (
		"Usage: config [--file settings.ini] [--host address] [--port number] [--verbose]"
	);
	cli.add_group("--file", "Read an INI file", "file")
		.add_group("--host", "Server host", "host")
		.add_group("--port", "Server port", "port")
		.add_flag("-v,--verbose", "Enable verbose logging", "verbose")
		.enable_h();

	auto parsed = cli.parse(argc, argv);
	if( parsed.status == args_parser::parse_status::help )
	{
		std::cout << parsed.message;
		return 0;
	}
	if( parsed.status != args_parser::parse_status::success )
	{
		std::cerr << parsed.message << '\n';
		return 2;
	}
	if( not parsed.positional.empty() )
	{
		std::cerr << "Unexpected argument: " << parsed.positional.front() << '\n';
		return 2;
	}
	ini file;
	config_inputs inputs {
		.options = &parsed.options,
		.environment = riwo::system::environment::get
	};
	if( auto option = parsed.options.find("file");
		option != parsed.options.end() )
	{
		const std::filesystem::path path(option->second.to_string());
		std::error_code error {};

		auto absolute = std::filesystem::absolute(path, error);
		if( not error )
			file.load(absolute, error);

		if( error )
		{
			std::cerr << "Could not load " << path << ": " << error.message() << '\n';
			return 1;
		}
		inputs.file = &file;
	}
	const config_field fields[] = {
		{
			.key = "server/host",
			.default_value = "127.0.0.1",
			.environment = "RIWO_EXAMPLE_HOST",
			.option = "host"
		},
		{
			.key = "server/port",
			.type = config_type::integer,
			.default_value = "8080",
			.environment = "RIWO_EXAMPLE_PORT",
			.option = "port",
			.minimum = 1,
			.maximum = 65535
		},
		{
			.key = "logging/verbose",
			.type = config_type::boolean,
			.default_value = "false",
			.option = "verbose"
		}
	};
	auto configuration = resolve_config(fields, inputs);
	if( not configuration )
	{
		for(auto &[key, code, source, source_key, error] : configuration.error())
		{
			std::cerr << key << ": " << describe(code);
			if( source )
				std::cerr << " (" << source_name(*source) << ": " << source_key << ')';

			if( error )
				std::cerr << ": " << error.message();

			std::cerr << '\n';
		}
		return 1;
	}
	std::cout << std::boolalpha;

	for(auto &[key, entry] : *configuration)
	{
		std::cout << key << " = ";

		std::visit([](const auto &value) {
			std::cout << value;
		}, entry.value);

		std::cout << " (" << source_name(entry.source) << ": " << entry.source_key << ")\n";
	}
	// docs:end toolkit.config.resolve
	return 0;
}
