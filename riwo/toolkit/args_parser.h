// SPDX-FileCopyrightText: 2024-2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_TOOLKIT_ARGS_PARSER_H
#define RIWO_TOOLKIT_ARGS_PARSER_H

#include <riwo/toolkit/global.h>
#include <riwo/core/string_vector.h>
#include <riwo/core/value.h>
#include <map>

namespace riwo::toolkit
{

class RIWO_TOOLKIT_API args_parser
{
	RIWO_DISABLE_COPY_MOVE(args_parser)

public:
	using arguments_t = std::map<std::string, value>;

	enum class parse_status {
		success, help, version, error
	};
	struct parse_result
	{
		parse_status status = parse_status::success;
		arguments_t options {};

		string_vector positional {};
		std::string command {};
		std::string message {};
	};

	explicit args_parser(std::string help_title = {});
	~args_parser();

public:
	args_parser &set_help_title(std::string text);

	// ./a.out -f filename
	// ./a.out --file=filename
	args_parser &add_group (
		std::string_view rule, std::string_view description, std::string_view identification = {}
	);

	// ./a.out -abc
	// ./a.out -a -b -c
	args_parser &add_flag (
		std::string_view rule, std::string_view description, std::string_view identification = {}
	);

public:
	args_parser &set_version(std::string d);
	args_parser &set_v(std::string d);

public:
	args_parser &enable_h();
	args_parser &disable_h();
	args_parser &set_help_extension(std::string d);

	// Returns the owned parser for the command's own options and help.
	args_parser &add_command(std::string name, std::string description = {});

	// The first argument is the program name. Help and errors are returned as data.
	[[nodiscard]] parse_result parse(int argc, const char *const argv[]) const;
	[[nodiscard]] parse_result parse(const string_vector &args) const;

public:
	[[nodiscard]] arguments_t parsing(int argc, const char *argv[], string_vector &other) const;
	[[nodiscard]] arguments_t parsing(const string_vector &args, string_vector &other) const;

	// exit if other.
	[[nodiscard]] arguments_t parsing(int argc, const char *argv[]) const;
	[[nodiscard]] arguments_t parsing(const string_vector &args) const;

private:
	class impl;
	std::unique_ptr<impl> m_impl;
};

RIWO_TOOLKIT_API bool operator&(const args_parser::arguments_t &args_hash, const std::string &key);
RIWO_TOOLKIT_API bool operator&(const std::string &key, const args_parser::arguments_t &args_hash);

} //namespace riwo::toolkit


#endif //RIWO_TOOLKIT_ARGS_PARSER_H
