// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "test.h"

#include <riwo/toolkit/args_parser.h>
#include <riwo/toolkit/config.h>
#include <riwo/toolkit/ini.h>
#include <fstream>
#include <future>
#include <limits>

namespace
{

static_assert(riwo::test::canonical_executor_type<riwo::toolkit::ini>);

struct ini_char_traits : std::char_traits<char> {};

using ini_traits_string = std::basic_string<char,ini_char_traits>;
using ini_traits_view = std::basic_string_view<char,ini_char_traits>;
using ini_keys_t = riwo::toolkit::ini::ini_keys_t;

using expected_sync_t = decltype(riwo::as_expected(riwo::use_sync));

static_assert(std::same_as <
	decltype(std::declval<riwo::toolkit::ini&>().load(expected_sync_t {})),
	riwo::sys_expected<>
>);

static_assert(std::same_as<
	decltype(std::declval<riwo::toolkit::ini&>()["group"]), ini_keys_t&
>);
static_assert(std::same_as<
	decltype(std::declval<const riwo::toolkit::ini&>()["group"]), const ini_keys_t&
>);
static_assert(std::same_as<
	decltype(std::declval<ini_keys_t&>()["key"]), riwo::value&
>);
static_assert(std::same_as<
	decltype(std::declval<const ini_keys_t&>()["key"]), riwo::optional<riwo::value>
>);

void command_line_parsing()
{
	using riwo::toolkit::operator&;

	riwo::string_vector positional;
	auto parsed = riwo::toolkit::args_parser("test")
		.add_group("-o,--output", "output path", "output")
		.add_flag("-v,--verbose", "verbose", "verbose")
		.add_flag("-q,--quiet", "quiet", "quiet")
		.parsing({"program", "--output=result.txt", "-vq", "input.dat"}, positional);

	RIWO_TEST_CHECK(parsed & "output");
	RIWO_TEST_CHECK(parsed & "verbose");
	RIWO_TEST_CHECK("quiet" & parsed);
	RIWO_TEST_CHECK_EQ(parsed.at("output").to_string(), "result.txt");
	RIWO_TEST_CHECK_EQ(positional.size(), 1U);
	RIWO_TEST_CHECK_EQ(positional.front(), "input.dat");
}

void embedded_command_line()
{
	using parser = riwo::toolkit::args_parser;
	parser cli("app");
	cli.set_version("1.2.3").add_flag("-v,--verbose", "show progress", "verbose");
	cli.add_command("serve", "start the service")
		.add_group("-p,--port", "listen port", "port")
		.add_flag("-q,--quiet", "quiet mode", "quiet");
	cli.add_command("check-config", "validate settings");
	cli.add_command("admin", "administration")
		.add_command("status", "show service status")
		.add_flag("-j,--json", "emit JSON", "json");

	const char *argv[] = {"app", "-v", "serve", "-qp", "8080", "--", "--help", "a", "a"};
	auto result = cli.parse(static_cast<int>(std::size(argv)), argv);
	RIWO_TEST_CHECK_EQ(result.status, parser::parse_status::success);
	RIWO_TEST_CHECK_EQ(result.command, "serve");
	RIWO_TEST_CHECK_EQ(result.options.at("port").to_string(), "8080");
	RIWO_TEST_CHECK_EQ(result.options.at("verbose").to_string(), "true");
	RIWO_TEST_CHECK_EQ(result.options.at("quiet").to_string(), "true");
	RIWO_TEST_CHECK_EQ(result.positional, (riwo::string_vector{"--help", "a", "a"}));

	const auto help = cli.parse({"app", "--help"});
	RIWO_TEST_CHECK_EQ(help.status, parser::parse_status::help);
	RIWO_TEST_CHECK(help.message.find("check-config") != std::string::npos);
	const auto command_help = cli.parse({"app", "serve", "--help"});
	RIWO_TEST_CHECK_EQ(command_help.status, parser::parse_status::help);
	RIWO_TEST_CHECK_EQ(command_help.command, "serve");
	RIWO_TEST_CHECK(command_help.message.find("--port") != std::string::npos);
	const auto version = cli.parse({"app", "--version"});
	RIWO_TEST_CHECK_EQ(version.status, parser::parse_status::version);
	RIWO_TEST_CHECK(version.message.find("1.2.3") != std::string::npos);
	for(const auto &args : {riwo::string_vector{"app", "serve", "-p", "--"},
		riwo::string_vector{"app", "serve", "-p", "80", "--port=90"},
		riwo::string_vector{"app", "serve", "-qx"}, riwo::string_vector{"app", "--unknown"}})
	{
		const auto error = cli.parse(args);
		RIWO_TEST_CHECK_EQ(error.status, parser::parse_status::error);
		RIWO_TEST_CHECK(not error.message.empty());
		RIWO_TEST_CHECK(error.options.empty());
		RIWO_TEST_CHECK(error.positional.empty());
	}
	RIWO_TEST_CHECK_EQ(cli.parse({"app", "serve", "-p", "-1"}).options.at("port").to_string(), "-1");

	const auto nested = cli.parse({"app", "--verbose", "admin", "status", "-j", "-"});
	RIWO_TEST_CHECK_EQ(nested.status, parser::parse_status::success);
	RIWO_TEST_CHECK_EQ(nested.command, "admin status");
	RIWO_TEST_CHECK_EQ(nested.options.size(), 2U);
	RIWO_TEST_CHECK_EQ(nested.options.at("verbose").to_string(), "true");
	RIWO_TEST_CHECK_EQ(nested.options.at("json").to_string(), "true");
	RIWO_TEST_CHECK_EQ(nested.positional, riwo::string_vector{"-"});
	const auto nested_help = cli.parse({"app", "admin", "status", "--help"});
	RIWO_TEST_CHECK_EQ(nested_help.status, parser::parse_status::help);
	RIWO_TEST_CHECK_EQ(nested_help.command, "admin status");
	RIWO_TEST_CHECK(nested_help.message.find("--json") != std::string::npos);

	const auto escaped = cli.parse({"app", "--", "serve", "-v"});
	RIWO_TEST_CHECK_EQ(escaped.status, parser::parse_status::success);
	RIWO_TEST_CHECK(escaped.command.empty() and escaped.options.empty());
	RIWO_TEST_CHECK_EQ(escaped.positional, (riwo::string_vector{"serve", "-v"}));
	RIWO_TEST_CHECK_THROWS(cli.add_command("serve", ""), riwo::invalid_argument);
	RIWO_TEST_CHECK_THROWS(cli.add_command("two words", ""), riwo::invalid_argument);
}

void configuration_layers()
{
	using namespace riwo::toolkit;
	const config_field fields[] = {
		{.key = "server/port", .type = config_type::integer, .default_value = "8000",
			.environment = "APP_PORT", .option = "port", .minimum = int64_t(1), .maximum = int64_t(65535)},
		{.key = "server/host", .default_value = "localhost", .environment = "APP_HOST"},
		{.key = "server/ratio", .type = config_type::real, .default_value = "0.5", .maximum = 1.0},
		{.key = "server/verbose", .type = config_type::boolean, .default_value = "false", .option = "verbose"},
		{.key = "server/optional"},
	};
	ini file;
	file.write("server/port", 8001);
	file.write("server/host", "ini-host");
	args_parser parser;
	parser.add_group("--port", "listen port", "port").add_flag("--verbose", "verbose", "verbose");
	const auto parsed = parser.parse({"app", "--port=8003", "--verbose"});
	config_inputs inputs{
		.file = &file,
		.options = &parsed.options,
		.environment = [](std::string_view name) -> riwo::sys_expected<riwo::optional<std::string>> {
			if( name == "APP_PORT" )
				return riwo::optional<std::string>("8002");
			return riwo::optional<std::string>("");
		}
	};
	auto resolved = resolve_config(fields, inputs);
	RIWO_TEST_CHECK(resolved);
	RIWO_TEST_CHECK_EQ(std::get<int64_t>(resolved->at("server/port").value), 8003);
	RIWO_TEST_CHECK_EQ(resolved->at("server/port").source, config_source::command_line);
	RIWO_TEST_CHECK_EQ(resolved->at("server/port").source_key, "port");
	RIWO_TEST_CHECK_EQ(std::get<std::string>(resolved->at("server/host").value), "");
	RIWO_TEST_CHECK_EQ(resolved->at("server/host").source, config_source::environment);
	RIWO_TEST_CHECK_EQ(resolved->at("server/host").source_key, "APP_HOST");
	RIWO_TEST_CHECK_EQ(std::get<double>(resolved->at("server/ratio").value), 0.5);
	RIWO_TEST_CHECK(std::get<bool>(resolved->at("server/verbose").value));
	RIWO_TEST_CHECK(not resolved->contains("server/optional"));
	inputs.options = nullptr;
	resolved = resolve_config(fields, inputs);
	RIWO_TEST_CHECK(resolved);
	RIWO_TEST_CHECK_EQ(std::get<int64_t>(resolved->at("server/port").value), 8002);
	RIWO_TEST_CHECK_EQ(resolved->at("server/port").source, config_source::environment);
	RIWO_TEST_CHECK_EQ(resolved->at("server/port").source_key, "APP_PORT");
	inputs.environment = [](std::string_view) -> riwo::sys_expected<riwo::optional<std::string>> {
		return riwo::optional<std::string>{};
	};
	resolved = resolve_config(fields, inputs);
	RIWO_TEST_CHECK(resolved);
	RIWO_TEST_CHECK_EQ(std::get<int64_t>(resolved->at("server/port").value), 8001);
	RIWO_TEST_CHECK_EQ(resolved->at("server/port").source, config_source::ini_file);
	RIWO_TEST_CHECK_EQ(resolved->at("server/port").source_key, "server/port");
	inputs.file = nullptr;
	resolved = resolve_config(fields, inputs);
	RIWO_TEST_CHECK(resolved);
	RIWO_TEST_CHECK_EQ(std::get<int64_t>(resolved->at("server/port").value), 8000);
	RIWO_TEST_CHECK_EQ(resolved->at("server/port").source, config_source::default_value);
	RIWO_TEST_CHECK_EQ(resolved->at("server/port").source_key, "server/port");

	const config_field invalid[] = {
		{.key = "server/port", .type = config_type::integer, .default_value = "0", .minimum = int64_t(1)},
		{.key = "server/ratio", .type = config_type::real, .default_value = "NaN"},
		{.key = "server/token", .required = true},
		{.key = "server/too/many"},
		{.key = "server/secret", .environment = "APP_SECRET"},
	};
	inputs.environment = [](std::string_view) -> riwo::sys_expected<riwo::optional<std::string>> {
		return riwo::sys_unexpected(riwo::make_system_error_code(std::errc::permission_denied));
	};
	auto errors = resolve_config(invalid, inputs);
	RIWO_TEST_CHECK(not errors);
	RIWO_TEST_CHECK_EQ(errors.error().size(), 5U);
	RIWO_TEST_CHECK_EQ(errors.error()[0].code, config_error_code::out_of_range);
	RIWO_TEST_CHECK_EQ(errors.error()[1].code, config_error_code::invalid_type);
	RIWO_TEST_CHECK_EQ(errors.error()[2].code, config_error_code::missing);
	RIWO_TEST_CHECK_EQ(errors.error()[3].code, config_error_code::invalid_field);
	RIWO_TEST_CHECK_EQ(errors.error()[4].code, config_error_code::source_error);
	RIWO_TEST_CHECK_EQ(errors.error()[4].key, "server/secret");
	RIWO_TEST_CHECK_EQ(errors.error()[4].source, config_source::environment);
	RIWO_TEST_CHECK_EQ(errors.error()[4].source_key, "APP_SECRET");
	RIWO_TEST_CHECK_EQ(errors.error()[4].error, riwo::make_system_error_code(std::errc::permission_denied));
}

void configuration_boundaries()
{
	using namespace riwo::toolkit;
	config_field field{.key = "server/limit", .type = config_type::integer,
		.default_value = "1", .environment = "APP_LIMIT", .option = "limit",
		.minimum = int64_t(-1), .maximum = int64_t(3)};
	args_parser parser;
	parser.add_group("--limit", "limit", "limit");
	ini file;
	file.write("server/limit", 2);
	size_t environment_reads = 0;
	const config_inputs inputs{
		.file = &file,
		.environment = [&](std::string_view) -> riwo::sys_expected<riwo::optional<std::string>> {
			++environment_reads;
			return riwo::optional<std::string>("2");
		}
	};
	auto resolve_cli = [&](const char *arg) {
		const auto parsed = parser.parse({"app", arg});
		RIWO_TEST_CHECK_EQ(parsed.status, args_parser::parse_status::success);
		auto cli_inputs = inputs;
		cli_inputs.options = &parsed.options;
		return resolve_config(std::span(&field, 1), cli_inputs);
	};
	for(const auto &[arg, value] : {std::pair{"--limit=-1", -1}, std::pair{"--limit=+3", 3}})
	{
		const auto result = resolve_cli(arg);
		RIWO_TEST_CHECK(result);
		RIWO_TEST_CHECK_EQ(std::get<int64_t>(result->at(field.key).value), value);
	}
	for(const auto &[arg, code] : {
		std::pair{"--limit=4", config_error_code::out_of_range},
		std::pair{"--limit=-2", config_error_code::out_of_range},
		std::pair{"--limit=", config_error_code::invalid_type},
		std::pair{"--limit=3x", config_error_code::invalid_type},
		std::pair{"--limit=9223372036854775808", config_error_code::invalid_type},
	})
	{
		const auto result = resolve_cli(arg);
		RIWO_TEST_CHECK(not result);
		RIWO_TEST_CHECK_EQ(result.error().size(), 1U);
		const auto &error = result.error().front();
		RIWO_TEST_CHECK_EQ(error.key, field.key);
		RIWO_TEST_CHECK_EQ(error.code, code);
		RIWO_TEST_CHECK_EQ(error.source, config_source::command_line);
		RIWO_TEST_CHECK_EQ(error.source_key, "limit");
	}
	RIWO_TEST_CHECK_EQ(environment_reads, 0U);

	config_field real_field{.key = "limits/real", .type = config_type::real};
	for(const auto &[text, value] : {std::pair{"+1.25e2", 125.0}, std::pair{"-.5", -0.5},
		std::pair{"4.9406564584124654e-324", std::numeric_limits<double>::denorm_min()},
		std::pair{"0e-999", 0.0}})
	{
		real_field.default_value = text;
		const auto real = resolve_config(std::span(&real_field, 1));
		RIWO_TEST_CHECK(real);
		RIWO_TEST_CHECK_EQ(std::get<double>(real->at(real_field.key).value), value);
	}
	for(const char *text : {"++1", " 1", "1,5", "1.5 ", "1e+", "1e309", "1e-999", "0x1p2"})
	{
		real_field.default_value = text;
		const auto real = resolve_config(std::span(&real_field, 1));
		riwo::test::check(not real, text);
		RIWO_TEST_CHECK_EQ(real.error().front().code, config_error_code::invalid_type);
	}

	const config_field invalid_schema[] = {
		{.key = "limits/duplicate", .default_value = "first"},
		{.key = "limits/duplicate", .default_value = "second"},
		{.key = "limits/inverted", .type = config_type::integer, .minimum = int64_t(2), .maximum = int64_t(1)},
		{.key = "limits/wrong-type", .type = config_type::integer, .maximum = 2.0},
		{.key = "limits/non-finite", .type = config_type::real, .minimum = -std::numeric_limits<double>::infinity()},
	};
	const auto result = resolve_config(invalid_schema);
	RIWO_TEST_CHECK(not result);
	RIWO_TEST_CHECK_EQ(result.error().size(), std::size(invalid_schema) - 1);
	for(size_t i = 0; i < result.error().size(); ++i)
	{
		RIWO_TEST_CHECK_EQ(result.error()[i].key, invalid_schema[i + 1].key);
		RIWO_TEST_CHECK_EQ(result.error()[i].code, config_error_code::invalid_field);
		RIWO_TEST_CHECK(not result.error()[i].source);
	}
}

void ini_memory_and_file()
{
	riwo::test::temporary_directory directory;
	const auto file = directory.path() / "settings.ini";

	riwo::toolkit::ini config(file);
	config.write("server/host", "127.0.0.1");
	config.write({"server", "port"}, 8080);
	config["feature"]["enabled"] = true;

	const std::string unsafe_group = "unsafe[]#;=\"\\\ngroup";
	const std::string unsafe_key = "unsafe[]#;=\"\\\nkey";
	std::string unsafe_value = "中文 \"%2F\" # ; = \\\n\r\t";
	unsafe_value.push_back('\0');
	unsafe_value.push_back('\x01');
	unsafe_value.push_back('\x7f');
	unsafe_value += "\n[injected]\nowned=true";

	config.write({unsafe_group, unsafe_key}, unsafe_value);
	config.write({unsafe_group, "empty"}, "");
	config.write({"server", "signed"}, "+42");
	RIWO_TEST_CHECK_EQ(config.size(), 3U);
	RIWO_TEST_CHECK_EQ(config.group("server").size(), 3U);
	RIWO_TEST_CHECK_EQ(config.read("server/port")->to_int().value_or(0), 8080);

	std::error_code error;
	auto expected_sync_token = riwo::as_expected(riwo::use_sync);
	auto sync_result = config.sync(expected_sync_token);
	static_assert(std::same_as<decltype(sync_result),riwo::sys_expected<>>);
	RIWO_TEST_CHECK(sync_result);
	auto [tuple_sync_error] = config.sync(asio::as_tuple(riwo::use_sync));
	RIWO_TEST_CHECK(not tuple_sync_error);

	config.sync(error);
	RIWO_TEST_CHECK(not error);
	RIWO_TEST_CHECK(std::filesystem::is_regular_file(file));
	{
		std::ifstream stream(file, std::ios::binary);
		const std::string serialized(
			std::istreambuf_iterator<char>(stream), {}
		);
		RIWO_TEST_CHECK(serialized.find("中文") != std::string::npos);
		RIWO_TEST_CHECK(serialized.find("%2F") != std::string::npos);
		RIWO_TEST_CHECK(serialized.find("\\n[injected]\\nowned=true") !=
			std::string::npos);
		RIWO_TEST_CHECK(serialized.find("\\x00\\x01\\x7F") !=
			std::string::npos);
	}

	riwo::toolkit::ini restored(file);
	auto load_result = restored.load(riwo::as_expected(riwo::use_sync));
	static_assert(std::same_as<decltype(load_result),riwo::sys_expected<>>);
	RIWO_TEST_CHECK(load_result);

	restored.load(error);
	RIWO_TEST_CHECK(not error);
	RIWO_TEST_CHECK_EQ(restored.read("server/host")->to_string(), "127.0.0.1");
	RIWO_TEST_CHECK(restored.read("feature/enabled")->to_bool().value_or(false));
	RIWO_TEST_CHECK_EQ(restored.read({unsafe_group, unsafe_key})->to_string(),
		unsafe_value);
	RIWO_TEST_CHECK_EQ(restored.read({unsafe_group, "empty"})->to_string(), "");
	RIWO_TEST_CHECK_EQ(restored.read("server/signed")->to_string(), "+42");
	RIWO_TEST_CHECK(restored.find("injected") == restored.end());
	RIWO_TEST_CHECK_EQ(restored.file_name(), file);

	riwo::toolkit::ini moved(std::move(restored));
	RIWO_TEST_CHECK_EQ(moved.read("server/port")->to_int().value_or(0), 8080);
	riwo::toolkit::ini assigned;
	assigned = std::move(moved);
	RIWO_TEST_CHECK(assigned.read("feature/enabled")->to_bool().value_or(false));

	const auto invalid_file = directory.path() / "invalid-escape.ini";
	const auto rejects = [&](const std::string &contents)
	{
		{
			std::ofstream stream(invalid_file, std::ios::binary);
			stream << contents;
		}
		riwo::toolkit::ini invalid(invalid_file);
		riwo::error_code parse_error;
		invalid.load(parse_error);
		RIWO_TEST_CHECK(parse_error);
	};
	rejects("[group]\nvalue=\"bad\\q\"\n");
	rejects("[group]\nvalue=\"bad\\xGG\"\n");
	rejects("[group]\nvalue=\"unterminated\n");
	rejects("[bad]group]\nvalue=true\n");
}

void ini_text_parameters()
{
	riwo::toolkit::ini config;

	char group_buffer[] = "pointer group";
	char *group_pointer = group_buffer;
	const char key_array[] = "array key";
	config[group_pointer][key_array] = 11;

	std::string group_string = "string group";
	std::string_view key_view = "view key";
	config[group_string][key_view] = 12;

	ini_traits_string traits_group = "traits group";
	ini_traits_string traits_key = "traits key";
	config[traits_group][traits_key] = 13;

	config['g']['k'] = 14;

	ini_traits_view traits_group_view(traits_group.data(), traits_group.size());
	ini_traits_view traits_key_view(traits_key.data(), traits_key.size());
	RIWO_TEST_CHECK(config.find(traits_group_view) != config.end());
	RIWO_TEST_CHECK(config.group(traits_group_view).find(traits_key_view) !=
		config.group(traits_group_view).end());

	const auto &reader = config;
	RIWO_TEST_CHECK_EQ(reader[std::string_view("pointer group")][key_array]->to_int().value_or(0), 11);
	RIWO_TEST_CHECK_EQ(reader[group_string][key_view]->to_int().value_or(0), 12);
	RIWO_TEST_CHECK_EQ(reader[traits_group_view][traits_key_view]->to_int().value_or(0), 13);
	RIWO_TEST_CHECK_EQ(reader['g']['k']->to_int().value_or(0), 14);
}

void ini_asynchronous_file_io()
{
	riwo::test::temporary_directory directory;
	const auto file = directory.path() / "async-settings.ini";
	riwo::io_context_t context;

	riwo::toolkit::ini config(context, file);
	config.write("server/host", "127.0.0.1");
	config.write("server/port", 8080);
	auto sync_result = config.sync(riwo::use_future);

	context.run();
	sync_result.get();
	RIWO_TEST_CHECK(std::filesystem::is_regular_file(file));

	context.restart();
	auto expected_sync_result = config.sync(
		riwo::as_expected(riwo::use_future)
	);
	context.run();
	auto expected_sync = expected_sync_result.get();
	static_assert(std::same_as<decltype(expected_sync),riwo::sys_expected<>>);
	RIWO_TEST_CHECK(expected_sync);

	riwo::io_context_t completion_context;
	bool associated_completion = false;
	config.sync(asio::bind_executor(completion_context.get_executor(),
		[&](const riwo::error_code &error)
		{
			RIWO_TEST_CHECK(not error);
			associated_completion = true;
		}
	));
	completion_context.run();
	RIWO_TEST_CHECK(associated_completion);

	context.restart();
	riwo::toolkit::ini restored(context, file);
	auto load_result = restored.load(riwo::use_future);
	context.run();
	load_result.get();
	RIWO_TEST_CHECK_EQ(restored.read("server/host")->to_string(), "127.0.0.1");
	RIWO_TEST_CHECK_EQ(restored.read("server/port")->to_int().value_or(0), 8080);

	context.restart();
	riwo::toolkit::ini optional(context, directory.path() / "missing.ini");
	bool completed = false;
	const auto runner = std::this_thread::get_id();
	optional.load_or([&](const riwo::error_code &error)
	{
		RIWO_TEST_CHECK(not error);
		RIWO_TEST_CHECK(std::this_thread::get_id() == runner);
		completed = true;
	});
	context.run();
	RIWO_TEST_CHECK(completed);

	riwo::error_code stale_error = make_error_code(std::errc::io_error);
	optional.load_or(stale_error);
	RIWO_TEST_CHECK(not stale_error);

	std::promise<void> worker_entered;
	std::promise<void> release_worker;
	auto worker_ready = worker_entered.get_future();
	auto worker_release = release_worker.get_future();
	riwo::toolkit::detail::ini_commit_io_work([&]
	{
		worker_entered.set_value();
		worker_release.wait();
	});
	worker_ready.wait();

	context.restart();
	riwo::error_code cancellation_error;
	restored.load([&](const riwo::error_code &error)
	{
		cancellation_error = error;
	});
	restored.cancel();
	release_worker.set_value();
	context.run();
	RIWO_TEST_CHECK_EQ(cancellation_error,
		asio::error::make_error_code(asio::error::operation_aborted));

	const auto malformed_file = directory.path() / "malformed.ini";
	{
		std::ofstream stream(malformed_file);
		stream << "key-without-group=value\n";
	}
	context.restart();
	riwo::toolkit::ini malformed(context, malformed_file);
	malformed.write("preserved/value", 42);
	RIWO_TEST_CHECK_THROWS(malformed.load(riwo::use_sync), std::system_error);
	RIWO_TEST_CHECK_EQ(malformed.read("preserved/value")->to_int().value_or(0), 42);
	auto [tuple_malformed_error] = malformed.load(
		asio::as_tuple(riwo::use_sync)
	);
	RIWO_TEST_CHECK(tuple_malformed_error);
	RIWO_TEST_CHECK_EQ(malformed.read("preserved/value")->to_int().value_or(0), 42);

	auto expected_malformed_sync = malformed.load(
		riwo::as_expected(riwo::use_sync)
	);
	RIWO_TEST_CHECK(not expected_malformed_sync);
	RIWO_TEST_CHECK(expected_malformed_sync.error());
	RIWO_TEST_CHECK_EQ(malformed.read("preserved/value")->to_int().value_or(0), 42);

	auto malformed_result = malformed.load(riwo::use_future);
	context.run();
	RIWO_TEST_CHECK_THROWS(malformed_result.get(), std::system_error);
	RIWO_TEST_CHECK_EQ(malformed.read("preserved/value")->to_int().value_or(0), 42);

	context.restart();
	auto expected_malformed_result = malformed.load(
		riwo::as_expected(riwo::use_future)
	);
	context.run();
	auto expected_malformed = expected_malformed_result.get();
	RIWO_TEST_CHECK(not expected_malformed);
	RIWO_TEST_CHECK(expected_malformed.error());
	RIWO_TEST_CHECK_EQ(malformed.read("preserved/value")->to_int().value_or(0), 42);

	context.restart();
	auto expected_awaitable_result = asio::co_spawn(context,
	[&]() -> riwo::awaitable<riwo::sys_expected<>>
	{
		co_return co_await malformed.load(
			riwo::as_expected(riwo::use_awaitable)
		);
	}, riwo::use_future);
	context.run();
	auto expected_awaitable = expected_awaitable_result.get();
	RIWO_TEST_CHECK(not expected_awaitable);
	RIWO_TEST_CHECK(expected_awaitable.error());
	RIWO_TEST_CHECK_EQ(malformed.read("preserved/value")->to_int().value_or(0), 42);
}

} //namespace

int main(int argc, const char *const argv[])
{
	return riwo::test::run(argc, argv, {
		{"command line parsing", command_line_parsing},
		{"embedded command line", embedded_command_line},
		{"configuration layers", configuration_layers},
		{"configuration source and schema boundaries", configuration_boundaries},
		{"INI memory and file", ini_memory_and_file},
		{"INI text parameters", ini_text_parameters},
		{"INI asynchronous file I/O", ini_asynchronous_file_io},
	});
}
