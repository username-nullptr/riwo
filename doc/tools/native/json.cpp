// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "json.h"
#include <riwo/core/cxx/exception.h>
#include <riwo/core/percent_encoding.h>

namespace docs { namespace
{

[[noreturn]] void invalid_utf8(std::size_t offset,
	const std::source_location &loc = std::source_location::current())
{
	riwo::runtime_error::loc_throw("invalid UTF-8 at byte " + std::to_string(offset), loc);
}

void check_utf8(std::string_view text)
{
	for(std::size_t i=0; i<text.size(); )
	{
		auto first = static_cast<std::uint8_t>(text[i]);
		if( first < 0x80 )
		{
			++i;
			continue;
		}
		if( first < 0xC2 or first > 0xF4 )
			invalid_utf8(i);

		std::size_t length = 4;
		if( first < 0xE0 )
			length = 2;

		else if( first < 0xF0 )
			length = 3;

		if( length > text.size() - i )
			invalid_utf8(i);

		auto second = static_cast<std::uint8_t>(text[i + 1]);
		if( (first == 0xE0 and second < 0xA0) or (first == 0xED and second >= 0xA0) or
			(first == 0xF0 and second < 0x90) or (first == 0xF4 and second >= 0x90) )
			invalid_utf8(i);

		for(std::size_t j=1; j<length; ++j)
		{
			if( (static_cast<std::uint8_t>(text[i+j]) & 0xC0) != 0x80 )
				invalid_utf8(i + j);
		}
		i += length;
	}
}

void append_code_point(std::string &output, std::uint32_t code)
{
	if( code < 0x80 )
	{
		output += static_cast<char>(code);
		return ;
	}
	if( code < 0x800 )
		output += static_cast<char>(0xC0 | (code >> 6));
	else
	{
		if( code < 0x10000 )
			output += static_cast<char>(0xE0 | (code >> 12));
		else
		{
			output += static_cast<char>(0xF0 | (code >> 18));
			output += static_cast<char>(0x80 | ((code >> 12) & 0x3F));
		}
		output += static_cast<char>(0x80 | ((code >> 6) & 0x3F));
	}
	output += static_cast<char>(0x80 | (code & 0x3F));
}

void normalize_lines(std::string &text)
{
	auto start = text.find('\r');
	if( start == std::string::npos )
		return ;

	auto write = start;
	for(auto read=start; read<text.size(); ++read)
	{
		if( text[read] == '\r' )
		{
			text[write++] = '\n';
			if( read + 1 < text.size() and text[read + 1] == '\n' )
				++read;
		}
		else
			text[write++] = text[read];
	}
	text.resize(write);
}

[[nodiscard]] bool digit(char c) {
	return c >= '0' and c <= '9';
}

} // namespace

class json_parser
{
public:
	explicit json_parser(std::string_view input) :
		m_input(input) {}

	[[nodiscard]] json parse()
	{
		check_utf8(m_input);
		if( m_input.starts_with("\xEF\xBB\xBF") )
			m_pos = 3;

		json value = parse_value(0);
		whitespace();

		if( m_pos != m_input.size() )
			fail("unexpected trailing input");
		return value;
	}

private:
	std::string_view m_input {};
	std::size_t m_pos = 0;

	[[noreturn]] void fail
	(std::string_view reason, const std::source_location &loc = std::source_location::current()) const
	{
		riwo::runtime_error::loc_throw (
			"JSON at byte " + std::to_string(m_pos) + ": " + std::string(reason), loc
		);
	}

	[[nodiscard]] char peek() const {
		return m_pos < m_input.size() ? m_input[m_pos] : '\0';
	}

	bool take(char c)
	{
		if( m_pos == m_input.size() or m_input[m_pos] != c )
			return false;
		++m_pos;
		return true;
	}

	void expect(char c)
	{
		if( not take(c) )
			fail(std::string("expected '") + c + "'");
	}

	void whitespace() {
		while( take(' ') or take('\n') or take('\t') or take('\r') ) {}
	}

	[[nodiscard]] json literal(std::string_view word, const json &value)
	{
		if( m_input.substr(m_pos, word.size()) != word )
			fail("invalid literal");

		m_pos += word.size();
		return value;
	}

	[[nodiscard]] json parse_value(std::size_t depth)
	{
		if( depth > 256 )
			fail("too many nested containers");
		whitespace();

		switch( peek() )
		{
		case '{': return parse_object(depth);
		case '[': return parse_array(depth);
		case '"': return parse_string();
		case 't': return literal("true", true);
		case 'f': return literal("false", false);
		case 'n': return literal("null", json{});
		default : break;
		}
		if( peek() == '-' or digit(peek()) )
			return parse_number();
		fail("expected a value");
	}

	[[nodiscard]] json parse_object(std::size_t depth)
	{
		++m_pos;
		whitespace();

		json::object_t entries {};
		if( take('}') )
			return entries;

		for(;;)
		{
			auto name = parse_string();
			whitespace();
			expect(':');

			auto value = parse_value(depth + 1);
			if( not entries.emplace(name, std::move(value)).second )
				fail("duplicate JSON key: " + name);

			whitespace();
			if( take('}') )
				return entries;

			expect(',');
			whitespace();
		}
	}

	[[nodiscard]] json parse_array(std::size_t depth)
	{
		++m_pos;
		whitespace();

		json::array_t entries;
		if( take(']') )
			return entries;

		for(;;)
		{
			entries.push_back(parse_value(depth + 1));
			whitespace();

			if( take(']') )
				return entries;
			expect(',');
		}
	}

	[[nodiscard]] std::uint32_t hex_quad()
	{
		std::uint32_t value = 0;
		for(int n=0; n<4; ++n)
		{
			const char c = peek();
			value *= 16;

			if( digit(c) )
				value += c - '0';

			else if( c >= 'a' and c <= 'f' )
				value += c - 'a' + 10;

			else if( c >= 'A' and c <= 'F' )
				value += c - 'A' + 10;
			else
				fail("invalid Unicode escape");
			++m_pos;
		}
		return value;
	}

	[[nodiscard]] std::uint32_t unicode_escape()
	{
		auto high = hex_quad();
		if( high < 0xD800 or high > 0xDFFF )
			return high;

		if( high >= 0xDC00 or not take('\\') or not take('u') )
			fail("unpaired Unicode surrogate");

		auto low = hex_quad();
		if( low < 0xDC00 or low > 0xDFFF )
			fail("invalid low Unicode surrogate");

		return 0x10000 + (high - 0xD800) * 0x400 + low - 0xDC00;
	}

	[[nodiscard]] std::string parse_string()
	{
		expect('"');
		std::string value {};

		while( m_pos < m_input.size() )
		{
			const char c = m_input[m_pos++];
			if( c == '"' )
				return value;

			if( static_cast<std::uint8_t>(c) < 0x20 )
				fail("control character in string");

			if( c != '\\' )
			{
				value += c;
				continue;
			}
			if( m_pos == m_input.size() )
				fail("incomplete escape");

			switch( m_input[m_pos++] )
			{
			case '"': value += '"'; break;
			case '\\': value += '\\'; break;
			case '/': value += '/'; break;
			case 'b': value += '\b'; break;
			case 'f': value += '\f'; break;
			case 'n': value += '\n'; break;
			case 'r': value += '\r'; break;
			case 't': value += '\t'; break;
			case 'u': append_code_point(value, unicode_escape()); break;
			default : fail("invalid string escape");
			}
		}
		fail("unterminated string");
	}

	void digits()
	{
		if( not digit(peek()) )
			fail("expected digit");
		do {
			++m_pos;
		}
		while( digit(peek()) );
	}

	[[nodiscard]] json parse_number()
	{
		auto begin = m_pos;
		take('-');

		if( not take('0') )
			digits();

		if( take('.') )
			digits();

		if( take('e') or take('E') )
		{
			if( not take('+') )
				take('-');
			digits();
		}
		return json(json::number {
			std::string(m_input.substr(begin, m_pos - begin))
		});
	}
};

json::json(bool value) :
	m_value(value)
{

}

json::json(int value) :
	json(static_cast<std::int64_t>(value))
{

}

json::json(std::int64_t value) :
	m_value(number{std::to_string(value)})
{

}

json::json(number value) :
	m_value(std::move(value))
{

}

json::json(std::string value) :
	m_value(std::move(value))
{

}

json::json(const char *value) :
	m_value(std::string(value))
{

}

json::json(array_t value) :
	m_value(std::move(value))
{

}

json::json(object_t value) :
	m_value(std::move(value))
{

}

bool json::is_null() const
{
	return std::holds_alternative<std::monostate>(m_value);
}

bool json::is_object() const
{
	return std::holds_alternative<object_t>(m_value);
}

bool json::is_array() const
{
	return std::holds_alternative<array_t>(m_value);
}

bool json::is_string() const
{
	return std::holds_alternative<std::string>(m_value);
}

bool json::is_number() const
{
	return std::holds_alternative<number>(m_value);
}

bool json::is_bool() const
{
	return std::holds_alternative<bool>(m_value);
}

json json::parse(const std::string &input)
{
	return json_parser(input).parse();
}

const json::object_t &json::object() const
{
	if( not is_object() )
		riwo::runtime_error::loc_throw("expected a JSON object");
	return std::get<object_t>(m_value);
}

const json::array_t &json::array() const
{
	if( not is_array() )
		riwo::runtime_error::loc_throw("expected a JSON array");
	return std::get<array_t>(m_value);
}

const std::string &json::string() const
{
	if( not is_string() )
		riwo::runtime_error::loc_throw("expected a JSON string");
	return std::get<std::string>(m_value);
}

bool json::boolean() const
{
	if( not is_bool() )
		riwo::runtime_error::loc_throw("expected a JSON boolean");
	return std::get<bool>(m_value);
}

std::int64_t json::integer() const
{
	if( not is_number() )
		riwo::runtime_error::loc_throw("expected a JSON integer");

	auto &text = std::get<number>(m_value).text;
	std::int64_t value = 0;

	auto end = text.data() + text.size();
	auto result = std::from_chars(text.data(), end, value);

	if( result.ec != std::errc{} or result.ptr != end )
		riwo::runtime_error::loc_throw("expected a signed 64-bit JSON integer, got " + text);
	return value;
}

bool json::contains(const std::string &key) const
{
	return is_object() and object().contains(key);
}

const json &json::at(const std::string &key) const
{
	auto &entries = object();
	auto it = entries.find(key);

	if( it == entries.end() )
		riwo::runtime_error::loc_throw("missing JSON field '" + key + "'");
	return it->second;
}

std::string json_quote(const std::string &value)
{
	check_utf8(value);
	std::string out = "\"";

	for(std::uint8_t c : value)
	{
		switch( c )
		{
		case '"': out += "\\\""; break;
		case '\\': out += "\\\\"; break;
		case '\b': out += "\\b"; break;
		case '\f': out += "\\f"; break;
		case '\n': out += "\\n"; break;
		case '\r': out += "\\r"; break;
		case '\t': out += "\\t"; break;
		default:
			if( c < 0x20 )
			{
				out += "\\u00";
				out += riwo::to_hex_lower<char>(c >> 4);
				out += riwo::to_hex_lower<char>(c);
			}
			else
				out += static_cast<char>(c);
		}
	}
	out += '"';
	return out;
}

std::string json::dump() const
{
	if( is_null() )
		return "null";

	if( is_bool() )
		return boolean() ? "true" : "false";

	if( is_number() )
		return std::get<number>(m_value).text;

	if( is_string() )
		return json_quote(string());

	if( is_array() )
	{
		std::string array_output = "[";
		for(const auto &item : array())
		{
			if( array_output.size() != 1 )
				array_output += ',';
			array_output += item.dump();
		}
		return array_output + "]";
	}
	std::string output = "{";

	for(const auto &[key, value] : object())
	{
		if( output.size() != 1 )
			output += ',';

		output += json_quote(key);
		output += ':';
		output += value.dump();
	}
	return output + "}";
}

std::string read_file(const std::filesystem::path &path)
{
	std::ifstream file(path, std::ios::binary);
	if( not file )
		riwo::runtime_error::loc_throw("cannot open " + path.generic_string());

	std::ostringstream buffer;
	buffer << file.rdbuf();

	if( file.bad() or buffer.bad() )
		riwo::runtime_error::loc_throw("cannot read " + path.generic_string());

	auto text = std::move(buffer).str();
	try {
		check_utf8(text);
	}
	catch(const std::runtime_error &ex) {
		riwo::runtime_error::loc_throw(path.generic_string() + ": " + ex.what());
	}
	if( text.starts_with("\xEF\xBB\xBF") )
		text.erase(0, 3);

	normalize_lines(text);
	return text;
}

json read_json(const std::filesystem::path &path)
{
	const auto text = read_file(path);
	try {
		return json::parse(text);
	}
	catch(const std::runtime_error &e) {
		riwo::runtime_error::loc_throw(path.generic_string() + ": " + e.what());
	}
}

void write_file(const std::filesystem::path &path, const std::string &content)
{
	check_utf8(content);
	if( not path.parent_path().empty() )
		std::filesystem::create_directories(path.parent_path());

	std::ofstream file(path, std::ios::binary);
	if( not file )
		riwo::runtime_error::loc_throw("cannot create " + path.generic_string());

	if( content.find('\r') == std::string::npos )
		file << content;
	else
	{
		auto text = content;
		normalize_lines(text);
		file << text;
	}
	file.close();

	if( not file )
		riwo::runtime_error::loc_throw("cannot write " + path.generic_string());
}

} // namespace docs
