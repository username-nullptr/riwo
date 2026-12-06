// SPDX-FileCopyrightText: 2024-2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "args_parser.h"
#include <unordered_map>
#include <unordered_set>
#include <iostream>

namespace riwo::toolkit { namespace
{

using arguments_t = args_parser::arguments_t;

struct arg_info
{
	size_t group;
	std::string iden;
};
using args_cache_t = std::unordered_map<std::string, arg_info>;

} //namespace

class RIWO_DECL_HIDDEN args_parser::impl
{
	RIWO_DISABLE_COPY_MOVE(impl)

public:
	explicit impl(std::string help_title) :
		m_help_title(std::move(help_title)) {}

	void add(args_cache_t &cache, std::string_view rule,
		std::string_view description, std::string_view identification)
	{
		const auto group = m_next_group++;
		for(auto aliases = string_vector::from_string(rule, ",");
			auto &alias : aliases)
		{
			alias = strtls::trimmed(alias);
			if( not check(alias) or alias == "-" or alias == "--" )
				continue;

			cache.emplace(alias, arg_info{
				group, identification.empty() ? alias : std::string(identification)
			});
		}
		m_help += "    ";
		m_help += rule;
		m_help += " :\n        ";
		m_help += description;
		m_help += "\n\n";
	}

	[[nodiscard]] std::string help(bool legacy) const
	{
		std::string text = "\n";
		if( not m_help_title.empty() )
			text += m_help_title + "\n\n";

		text += m_help;
		if( not m_commands.empty() )
		{
			text += "Commands:\n";
			for(const auto &[name, command] : m_commands)
				text += "    " + name + "    " + command.description + "\n";
			text += '\n';
		}
		if( legacy or not m_version.empty() or not m_v.empty() )
		{
			text += m_v.empty() ? "    --version:" : "    -v, --version:";
			text += "\n        Viewing version.\n\n";
		}
		text += m_h ? "    -h, --help:" : "    --help:";
		text += "\n        Viewing help.\n\n";

		if( not m_help_ex.empty() )
			text += m_help_ex + "\n\n";
		return text;
	}

	[[nodiscard]] parse_result parse(const string_vector &args, bool legacy) const
	{
		parse_result result {};
		std::unordered_set<size_t> used_options {};
		std::unordered_set<std::string> used_positionals {};

		auto error = [legacy](std::string_view message, const std::string &arg, bool duplicate = false)
		{
			parse_result failure;
			failure.status = parse_status::error;

			if( legacy )
				failure.message = duplicate ? "Too many parameters." : "Invalid arguments.";
			else
				failure.message = std::string(message) + ": " + arg;
			return failure;
		};
		auto add_positional = [&](const std::string &arg)
		{
			if( legacy and not used_positionals.emplace(arg).second )
				return false;

			result.positional.emplace_back(arg);
			return true;
		};
		auto add_option = [&](const arg_info &option, std::string_view text)
		{
			if( not used_options.emplace(option.group).second )
				return false;

			result.options.emplace(option.iden, text);
			return true;
		};
		auto add_flag = [&](const arg_info &option)
		{
			return add_option(option, legacy ?
				std::string_view(option.iden) : std::string_view("true")
			);
		};
		for(size_t i=1; i<args.size(); ++i)
		{
			const auto &arg = args[i];

			if( arg == "--" and not legacy )
			{
				const auto remaining = args.begin() + static_cast<std::ptrdiff_t>(i + 1);
				result.positional.insert(result.positional.end(), remaining, args.end());
				break;
			}
			if( legacy and (arg == "-" or arg == "--") )
				return error("Invalid argument", arg);

			bool is_help = arg == "--help" or (arg == "-h" and m_h);
			if( bool is_version = arg == "--version" or (arg == "-v" and not m_v.empty());
				is_help or is_version )
			{
				if( legacy and args.size() > 2 )
					return error("Unexpected argument", arg, true);

				if( is_help and (not legacy or arg == "-h" or not m_help.empty()) )
				{
					return {
						.status = parse_status::help,
						.options = {},
						.positional = {},
						.command = {},
						.message = help(legacy)
					};
				}
				const auto &version_text = arg == "--version" and not m_version.empty() ?
					m_version : m_v;

				if( is_version and not version_text.empty() )
				{
					return {
						.status = parse_status::version,
						.options = {},
						.positional = {},
						.command = {},
						.message = "\n" + version_text + "\n\n"
					};
				}
				return error("Unavailable option", arg);
			}
			auto consume_value = [&](const arg_info &option) -> std::optional<parse_result>
			{
				if( i + 1 == args.size() or m_group.contains(args[i+1]) or m_flag.contains(args[i+1]) or
					(not legacy and (args[i+1] == "--" or args[i+1].starts_with("--"))) )
					return error("Missing option value", arg);

				if( not add_option(option, args[++i]) )
					return error("Duplicate option", arg, true);

				return std::nullopt;
			};
			if( auto group = m_group.find(arg); group != m_group.end() )
			{
				if( auto failure = consume_value(group->second) )
					return std::move(*failure);
				continue;
			}
			if( auto flag = m_flag.find(arg); flag != m_flag.end() )
			{
				if( not add_flag(flag->second) )
					return error("Duplicate option", arg, true);
				continue;
			}
			if( arg.size() > 2 )
			{
				if( auto eq = arg.find('='); eq != std::string::npos )
				{
					if( auto group = m_group.find(arg.substr(0, eq)); group != m_group.end() )
					{
						if( not add_option(group->second, std::string_view(arg).substr(eq + 1)) )
							return error("Duplicate option", arg, true);
						continue;
					}
				}
				else if( arg.front() == '-' and std::ranges::all_of(std::string_view(arg).substr(1), [](char ch) {
						return (ch >= 'A' and ch <= 'Z') or (ch >= 'a' and ch <= 'z');
					}) )
				{
					for(size_t short_idx=1; short_idx<arg.size(); ++short_idx)
					{
						auto alias = std::string("-") + arg[short_idx];
						if( auto flag = m_flag.find(alias); flag != m_flag.end() )
						{
							if( not add_flag(flag->second) )
								return error("Duplicate option", arg, true);
							continue;
						}
						if( short_idx + 1 == arg.size() )
						{
							if( auto group = m_group.find(alias); group != m_group.end() )
							{
								if( auto failure = consume_value(group->second) )
									return std::move(*failure);
								continue;
							}
							if( legacy )
							{
								result.positional.emplace_back(arg);
								continue;
							}
						}
						if( not legacy )
							return error("Unknown option", alias);

						if( not add_positional(arg) )
							return error("Duplicate argument", arg, true);
					}
					continue;
				}
			}
			if( not legacy and arg.size() > 1 and arg.front() == '-' )
				return error("Unknown option", arg);

			if( not legacy and result.positional.empty() )
			{
				if( auto command = m_commands.find(arg); command != m_commands.end() )
				{
					const auto first = args.begin() + static_cast<std::ptrdiff_t>(i);
					auto child = command->second.parser->parse({first, args.end()});

					child.command = child.command.empty() ?
						arg : arg + " " + child.command;

					if( child.status == parse_status::success )
						child.options.merge(result.options);
					return child;
				}
			}
			if( not add_positional(arg) )
				return error("Duplicate argument", arg, true);
		}
		return result;
	}

private:
	static bool check(const std::string &str)
	{
		if( str.empty() )
			return false;

		for(size_t i=1; i<str.size()-1; i++)
		{
			if( str[i] < 33 or str[i] == 61 or str[i] == 92 or str[i] > 126 )
				return false;
		}
		return true;
	}

public:
	struct command
	{
		std::string description;
		std::unique_ptr<args_parser> parser;
	};
	args_cache_t m_group {};
	args_cache_t m_flag {};

	size_t m_next_group = 0;
	std::map<std::string, command, std::less<>> m_commands {};

	std::string m_version {};
	std::string m_v {};

	std::string m_help_title {};
	std::string m_help {};

	std::string m_help_ex {};
	bool m_h = false;
};

args_parser::args_parser(std::string help_title) :
	m_impl(new impl(std::move(help_title)))
{

}

args_parser::~args_parser() = default;

args_parser &args_parser::set_help_title(std::string text)
{
	m_impl->m_help_title = std::move(text);
	return *this;
}

args_parser &args_parser::add_group
(std::string_view rule, std::string_view description, std::string_view identification)
{
	m_impl->add(m_impl->m_group, rule, description, identification);
	return *this;
}

args_parser &args_parser::add_flag
(std::string_view rule, std::string_view description, std::string_view identification)
{
	m_impl->add(m_impl->m_flag, rule, description, identification);
	return *this;
}

args_parser &args_parser::set_version(std::string d)
{
	m_impl->m_version = std::move(d);
	return *this;
}

args_parser &args_parser::set_v(std::string d)
{
	m_impl->m_v = std::move(d);
	return *this;
}

args_parser &args_parser::enable_h()
{
	m_impl->m_h = true;
	return *this;
}

args_parser &args_parser::disable_h()
{
	m_impl->m_h = false;
	return *this;
}

args_parser &args_parser::set_help_extension(std::string d)
{
	m_impl->m_help_ex = std::move(d);
	return *this;
}

args_parser &args_parser::add_command(std::string name, std::string description)
{
	if( name.empty() or name.front() == '-' or name.find_first_of(" \t\r\n=") != std::string::npos )
		invalid_argument::loc_throw("Invalid command name: " + name);

	if( m_impl->m_commands.contains(name) )
		invalid_argument::loc_throw("Duplicate command: " + name);

	auto child = std::make_unique<args_parser>(name);

	return *m_impl->m_commands.emplace(std::move(name), impl::command {
		.description = std::move(description),
		.parser = std::move(child)
	})
	.first->second.parser;
}

args_parser::parse_result args_parser::parse(int argc, const char *const argv[]) const
{
	return argc <= 0 ? parse(string_vector{}) : parse(string_vector{argv, argv + argc});
}

args_parser::parse_result args_parser::parse(const string_vector &args) const
{
	return m_impl->parse(args, false);
}

arguments_t args_parser::parsing(int argc, const char *argv[], string_vector &other) const
{
	return argc <= 0 ? parsing(string_vector{}, other) : parsing({argv, argv + argc}, other);
}

arguments_t args_parser::parsing(const string_vector &args, string_vector &other) const
{
	auto result = m_impl->parse(args, true);
	if( result.status == parse_status::error )
	{
		std::cerr << result.message << std::endl;
		std::exit(-1);
	}
	if( result.status != parse_status::success )
	{
		std::cout << result.message << std::flush;
		std::exit(0);
	}
	for(auto &arg : result.positional)
		other.emplace_back(std::move(arg));

	return std::move(result.options);
}

arguments_t args_parser::parsing(int argc, const char *argv[]) const
{
	return argc <= 0 ? parsing(string_vector{}) : parsing({argv, argv + argc});
}

arguments_t args_parser::parsing(const string_vector &args) const
{
	string_vector other;
	auto res = parsing(args, other);

	if( not other.empty() )
	{
		std::cerr << "Invalid arguments." << std::endl;
		std::exit(-1);
	}
	return res;
}

bool operator&(const args_parser::arguments_t &args_hash, const std::string &key)
{
	return args_hash.contains(key);
}

bool operator&(const std::string &key, const args_parser::arguments_t &args_hash)
{
	return args_hash.contains(key);
}

} //namespace riwo::toolkit
