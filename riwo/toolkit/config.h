// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_TOOLKIT_CONFIG_H
#define RIWO_TOOLKIT_CONFIG_H

#include <riwo/toolkit/args_parser.h>
#include <riwo/toolkit/ini.h>

namespace riwo::toolkit
{

enum class config_type {
	text, boolean, integer, real
};

enum class config_source {
	default_value, ini_file, environment, command_line
};
using config_value_t = std::variant<std::string, bool, int64_t, double>;

struct config_field
{
	std::string key {}; // INI group/key and snapshot key
	config_type type = config_type::text;

	optional<std::string> default_value {};
	std::string environment {};
	std::string option {}; // args_parser identification

	bool required = false;

	// Bounds must match the numeric field type (int64_t or double).
	using number = std::variant<int64_t, double>;

	optional<number> minimum {};
	optional<number> maximum {};
};

struct config_entry
{
	config_value_t value {};
	config_source source {};
	std::string source_key {};
};
using config_snapshot_t = std::map<std::string, config_entry, std::less<>>;

enum class config_error_code {
	invalid_field, missing, invalid_type, out_of_range, source_error
};

struct config_error
{
	std::string key {};
	config_error_code code {};

	optional<config_source> source {};
	std::string source_key {};
	error_code error {};
};

struct config_inputs
{
	const ini *file = nullptr;
	const args_parser::arguments_t *options = nullptr;

	std::function <
		sys_expected<optional<std::string>>(std::string_view)
	> environment {};
};

// Publishes a snapshot only after all fields validate. Diagnostics omit values.
[[nodiscard]] RIWO_TOOLKIT_API expected<config_snapshot_t, std::vector<config_error>>
resolve_config(std::span<const config_field> fields, const config_inputs &inputs = {});

} //namespace riwo::toolkit


#endif //RIWO_TOOLKIT_CONFIG_H
