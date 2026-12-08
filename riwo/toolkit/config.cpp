// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "config.h"
#include <charconv>
#include <cmath>
#include <locale>
#include <set>
#include <sstream>

namespace riwo::toolkit { namespace
{

template <typename Number>
[[nodiscard]] optional<Number> parse_number(std::string_view text)
{
	if( text.empty() )
		return std::nullopt;

	if( text.front() == '+' )
	{
		text.remove_prefix(1);
		if( text.empty() or text.front() == '-' or text.front() == '+' )
			return std::nullopt;
	}
	Number number {};
	const auto end = text.data() + text.size();

	if constexpr( requires { std::from_chars(text.data(), end, number); } )
	{
		if( auto result = std::from_chars(text.data(), end, number);
			result.ec != std::errc() or result.ptr != end )
			return std::nullopt;
	}
	else
	{
		if( text.find_first_not_of("0123456789.eE+-") != std::string_view::npos )
			return std::nullopt;

		std::istringstream stream{std::string(text)};
		stream.imbue(std::locale::classic());
		stream >> std::noskipws >> number;

		// libc++ can report ERANGE for a value that is representable as a subnormal.
		if( not stream.eof() or (stream.fail() and std::fpclassify(number) != FP_SUBNORMAL) )
			return std::nullopt;

		// Some standard libraries round an out-of-range decimal to zero without
		// setting failbit. A zero significand is still valid with any exponent.
		if( auto significand = text.substr(0, text.find_first_of("eE"));
			number == 0 and significand.find_first_of("123456789") != std::string_view::npos )
			return std::nullopt;
	}
	return number;
}

[[nodiscard]] optional<config_value_t> convert(config_type type, std::string text)
{
	switch(type)
	{
	case config_type::text:
		return config_value_t(std::move(text));

	case config_type::boolean:
		if( text == "true" or text == "1" )
			return config_value_t(true);

		if( text == "false" or text == "0" )
			return config_value_t(false);
		break;

	case config_type::integer:
		if( auto number = parse_number<int64_t>(text) )
			return config_value_t(*number);
		break;

	case config_type::real:
	default:
		if( auto number = parse_number<double>(text); number and std::isfinite(*number) )
			return config_value_t(*number);
		break;
	}
	return std::nullopt;
}

[[nodiscard]] bool valid_bound(config_type type, const optional<config_field::number> &bound)
{
	if( not bound )
		return true;

	return (type == config_type::integer and std::holds_alternative<int64_t>(*bound)) or (
		type == config_type::real and std::holds_alternative<double>(*bound) and
		std::isfinite(std::get<double>(*bound))
	);
}

[[nodiscard]] bool outside_bounds(const config_field &field, const config_value_t &value)
{
	return std::visit([&]<typename Item>(const Item &item)
	{
		using item_t = std::remove_cvref_t<Item>;
		if constexpr( std::same_as<item_t,int64_t> or std::same_as<item_t,double> )
		{
			return (field.minimum and item < std::get<item_t>(*field.minimum)) or
				   (field.maximum and item > std::get<item_t>(*field.maximum));
		}
		else
			return false;
	},
	value);
}

} //namespace

expected<config_snapshot_t, std::vector<config_error>>
resolve_config(std::span<const config_field> fields, const config_inputs &inputs)
{
	config_snapshot_t snapshot {};
	std::vector<config_error> errors {};
	std::set<std::string_view> keys {};

	for(auto &field : fields)
	{
		auto delimiter = field.key.find('/');
		if( delimiter == std::string::npos or delimiter == 0 or delimiter + 1 == field.key.size() or
			field.key.find('/', delimiter + 1) != std::string::npos or
			not keys.emplace(field.key).second or
			not valid_bound(field.type, field.minimum) or not valid_bound(field.type, field.maximum) or
			(field.minimum and field.maximum and *field.minimum > *field.maximum) )
		{
			errors.push_back({field.key, config_error_code::invalid_field, {}, {}, {}});
			continue;
		}
		optional<std::string> text {};

		auto source = config_source::default_value;
		std::string source_key = field.key;

		if( inputs.options and not field.option.empty() )
		{
			if( auto option = inputs.options->find(field.option); option != inputs.options->end() )
			{
				text = option->second.to_string();
				source = config_source::command_line;
				source_key = field.option;
			}
		}
		if( not text and inputs.environment and not field.environment.empty() )
		{
			auto setting = inputs.environment(field.environment);
			if( not setting )
			{
				errors.push_back ({
					.key = field.key,
					.code = config_error_code::source_error,
					.source = config_source::environment,
					.source_key = field.environment,
					.error = setting.error()
				});
				continue;
			}
			if( *setting )
			{
				text = std::move(**setting);
				source = config_source::environment;
				source_key = field.environment;
			}
		}
		if( not text and inputs.file )
		{
			const std::string_view key(field.key);
			if( auto setting = inputs.file->read (
					ini::group_key{ key.substr(0, delimiter), key.substr(delimiter + 1) }
				) )
			{
				text = setting->to_string();
				source = config_source::ini_file;
			}
		}
		if( not text )
			text = field.default_value;

		if( not text )
		{
			if( field.required )
			{
				errors.push_back ({
					.key = field.key,
					.code = config_error_code::missing,
					.source = {},
					.source_key = {},
					.error = {}
				});
			}
			continue;
		}
		if( auto value = convert(field.type, std::move(*text)); not value )
		{
			errors.push_back ({
				.key = field.key,
				.code = config_error_code::invalid_type,
				.source = source,
				.source_key = std::move(source_key),
				.error = {}
			});
		}
		else if( outside_bounds(field, *value) )
		{
			errors.push_back ({
				.key = field.key,
				.code = config_error_code::out_of_range,
				.source = source,
				.source_key = std::move(source_key),
				.error = {}
			});
		}
		else
		{
			snapshot.emplace(field.key, config_entry {
				.value = std::move(*value),
				.source = source,
				.source_key = std::move(source_key)
			});
		}
	}
	if( not errors.empty() )
		return unexpected(std::move(errors));
	return snapshot;
}

} //namespace riwo::toolkit
