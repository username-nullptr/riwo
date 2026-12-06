// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "test.h"

#include <riwo/toolkit/logger.h>

#include <fstream>
#include <limits>

namespace
{

void logger_configuration()
{
	using logger = riwo::toolkit::logger;
	auto &instance = logger::instance("riwo-test-runtime");
	logger::config_t config;
	config.level.console = logger::level_t::off;
	config.level.daily = logger::level_t::off;
	config.time_mode = logger::time_mode_t::utc;
	config.line_break = true;
	RIWO_TEST_CHECK(instance.set_config(config));

	const auto restored = instance.config();
	RIWO_TEST_CHECK_EQ(restored.level.console, logger::level_t::off);
	RIWO_TEST_CHECK_EQ(restored.level.daily, logger::level_t::off);
	RIWO_TEST_CHECK_EQ(restored.time_mode, logger::time_mode_t::utc);
	RIWO_TEST_CHECK(restored.line_break);
	RIWO_TEST_CHECK_EQ(instance.name(), "riwo-test-runtime");
	instance.info(logger::source_loc(__FILE__, __func__, __LINE__), "suppressed message");
	const auto names = logger::names();
	RIWO_TEST_CHECK(std::ranges::find(names, "riwo-test-runtime") != names.end());
}

void logger_file_flush()
{
	using logger = riwo::toolkit::logger;
	riwo::test::temporary_directory directory;
	auto &instance = logger::instance("riwo-test-runtime-file");
	logger::config_t config;
	config.path = directory.path();
	config.level.console = logger::level_t::off;
	config.level.daily = logger::level_t::info;
	RIWO_TEST_CHECK(instance.set_config(config));
	instance.info(
		logger::source_loc(__FILE__, __func__, __LINE__), "  queued message  "
	).flush();

	auto invalid = config;
	invalid.max_file_size.warning = 0;
	auto result = instance.set_config(invalid);
	RIWO_TEST_CHECK(not result);
	RIWO_TEST_CHECK_EQ(result.error(), riwo::make_system_error_code(std::errc::invalid_argument));

	const auto file_in_path = directory.path() / "regular-file";
	std::ofstream{file_in_path}.put('x');
	invalid = config;
	invalid.path = file_in_path / "logs";
	result = instance.set_config(invalid);
	RIWO_TEST_CHECK(not result);
	RIWO_TEST_CHECK(result.error());

	// The daily sink opens successfully before the rotating warning sink fails.
	const auto replacement = directory.path() / "replacement";
	const auto blocked_file = replacement / "warning.log";
	std::filesystem::create_directories(blocked_file);
	invalid.path = replacement;
	invalid.level.daily = logger::level_t::off;
	result = instance.set_config(invalid);
	RIWO_TEST_CHECK(not result);
	RIWO_TEST_CHECK_EQ(result.error(), riwo::make_system_error_code(std::errc::io_error));
	RIWO_TEST_CHECK_EQ(instance.config().path, config.path);
	RIWO_TEST_CHECK_EQ(instance.config().level.daily, config.level.daily);
	instance.info(riwo::toolkit::logger::source_loc(__FILE__, __func__, __LINE__),
		"message after failed configuration").flush();

	std::filesystem::remove(blocked_file);
	config.path = replacement;
	RIWO_TEST_CHECK(instance.set_config(config));
	RIWO_TEST_CHECK_EQ(instance.config().path, replacement);

	config.path.clear();
	RIWO_TEST_CHECK(instance.set_config(config));
	std::string output;
	for(const auto &entry : std::filesystem::recursive_directory_iterator(directory.path()))
	{
		if( not entry.is_regular_file() )
			continue;
		std::ifstream stream(entry.path());
		output.append(
			std::istreambuf_iterator<char>(stream), std::istreambuf_iterator<char>()
		);
	}
	RIWO_TEST_CHECK(output.find(": queued message") != std::string::npos);
	RIWO_TEST_CHECK(output.find(": message after failed configuration") != std::string::npos);
}

void logger_structured_output()
{
	using logger = riwo::toolkit::logger;
	riwo::test::temporary_directory directory;
	auto &instance = logger::instance("riwo-test-structured");
	logger::config_t config;
	config.path = directory.path();
	config.level.console = logger::level_t::off;
	config.output_format = logger::output_format_t::json_lines;
	config.line_break = true;
	RIWO_TEST_CHECK(instance.set_config(config));
	const logger::source_loc location("source.cpp", "operation", 12);
	logger::fields_t context{
		{"request_id", "req-42"}, {"duration_ms", int64_t(8)}, {"cached", false},
		{"bytes", uint64_t(10)}, {"ratio", 0.5}, {"invalid", std::numeric_limits<double>::infinity()},
		{"field\nname", "中文"},
	};
	std::string message = " \"path\\\"\n";
	message.push_back('\0');
	message.push_back(static_cast<char>(0xff));
	instance.write_fields(logger::level_t::warning, location, message, context);
	instance.info(location, "ordinary message");
	context.clear();

	// Reconfiguring the existing sinks waits for queued JSON records.
	config.output_format = logger::output_format_t::text;
	config.line_break = false;
	RIWO_TEST_CHECK(instance.set_config(config));
	instance.write_fields(logger::level_t::info, location, "text message", {{"id", "Req"}}).flush();
	config.path.clear();
	RIWO_TEST_CHECK(instance.set_config(config));

	std::ifstream warnings(directory.path() / "warning.log");
	std::string line;
	RIWO_TEST_CHECK(static_cast<bool>(std::getline(warnings, line)));
	RIWO_TEST_CHECK(line.starts_with("{\"timestamp\":\""));
	RIWO_TEST_CHECK(line.find("Z\",\"logger\":\"riwo-test-structured\"") != std::string::npos);
	RIWO_TEST_CHECK(line.find("\"level\":\"warning\"") != std::string::npos);
	RIWO_TEST_CHECK(line.find("\"file\":\"source.cpp\",\"line\":12,\"function\":\"operation\"") != std::string::npos);
	RIWO_TEST_CHECK(line.find("\\u000a\\u0000\\ufffd") != std::string::npos);
	RIWO_TEST_CHECK(line.find("\"cached\":false,\"duration_ms\":8") != std::string::npos);
	RIWO_TEST_CHECK(line.find("\"field\\u000aname\":\"中文\"") != std::string::npos);
	RIWO_TEST_CHECK(line.find("\"invalid\":null,\"ratio\":0.5,\"request_id\":\"req-42\"") != std::string::npos);
	RIWO_TEST_CHECK(line.ends_with("}}"));
	RIWO_TEST_CHECK(not std::getline(warnings, line));

	std::string daily;
	for(const auto &entry : std::filesystem::directory_iterator(directory.path() / "daily"))
	{
		std::ifstream file(entry.path());
		daily.append(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
	}
	RIWO_TEST_CHECK(daily.find("\"message\":\"ordinary message\"") != std::string::npos);
	RIWO_TEST_CHECK(daily.find("\"fields\":{}") != std::string::npos);
	RIWO_TEST_CHECK(daily.find("text message {\"id\":\"Req\"}") != std::string::npos);
}

} //namespace

int main(int argc, const char *const argv[])
{
	return riwo::test::run(argc, argv, {
		{"logger configuration", logger_configuration},
		{"logger file flush", logger_file_flush},
		{"logger structured output", logger_structured_output},
	});
}
