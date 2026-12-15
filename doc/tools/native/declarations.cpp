// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "declarations.h"
#include <algorithm>

namespace docs::declarations
{

// Compare display spellings without formatting, export macros or standard
// attributes. Preserve identifiers, literals, qualifiers and default values.
tokens_t tokens(std::string_view text)
{
	tokens_t result {};
	for(std::size_t i=0; i<text.size(); )
	{
		auto start = i;
		auto c = static_cast<std::uint8_t>(text[i++]);

		if( std::isspace(c) )
			continue;

		if( text.substr(start, 2) == "[[" )
		{
			i = text.find("]]", i + 1);
			if( i == std::string_view::npos )
				return {};

			i += 2;
			continue;
		}
		if( std::isalnum(c) or c == '_' )
		{
			while( i < text.size() and (std::isalnum(static_cast<std::uint8_t>(text[i])) or text[i] == '_') )
				++i;
		}
		else if( c == '\'' or c == '"' )
		{
			while( i < text.size() )
			{
				if( text[i++] == c )
					break;

				if( text[i-1] == '\\' and i < text.size() )
					++i;
			}
		}
		else if( text.substr(start, 2) == "::" )
			++i;

		auto token = std::string(text.substr(start, i - start));

		if( token.starts_with("RIWO_") and
			(token.ends_with("_API") or token.ends_with("_TAPI") or token.ends_with("_VAPI")) )
			continue;

		result.push_back(std::move(token));
	}
	return result;
}

bool same_kind(const std::string &manifest, const std::string &candidate)
{
	if( manifest == "type" )
	{
		return candidate == "class" or candidate == "struct" or
			   candidate == "union" or candidate == "alias";
	}
	if( manifest == "enumeration" )
		return candidate == "enum";

	if( manifest == "constant" )
		return candidate == "constant" or candidate == "enumerator";

	return manifest == candidate;
}

std::string canonical_name(std::string name)
{
	for(std::size_t at = 0; (at = name.find("operator", at)) != std::string::npos;)
	{
		auto symbol = at + std::string_view("operator").size();
		while( symbol < name.size() and std::isspace(static_cast<uint8_t>(name[symbol])) )
			++symbol;

		if( symbol < name.size() and
			not std::isalnum(static_cast<uint8_t>(name[symbol])) and name[symbol] != '_' )
		{
			name.erase(at + std::string_view("operator").size(),
				symbol - at - std::string_view("operator").size()
			);
		}
		at = symbol;
	}
	return name;
}

// Return the scanner row identifying the matched overload, or std::string::npos.
std::size_t find
(const json::array_t &rows, const std::string &name, const std::string &kind, const std::string &signature)
{
	auto expected = tokens(signature);
	if( expected.empty() )
		return std::string::npos;

	auto synopsis = expected;
	if( bool terminated = synopsis.back() == ";"; terminated )
		synopsis.pop_back();

	auto qualified = tokens(name);
	auto split = std::find(qualified.rbegin(), qualified.rend(), "::").base();

	// A synopsis may qualify its declared name, e.g. "int riwo::exec();".
	if( qualified.empty() )
		return std::string::npos;

	for(auto at = synopsis.begin(); at != synopsis.end();)
	{
		auto full = std::search(at, synopsis.end(), qualified.begin(), qualified.end());
		if( full == synopsis.end() )
			break;

		at = full + static_cast<std::vector<std::string>::difference_type>(qualified.size());
		if( kind != "function" or (at != synopsis.end() and *at == "(") )
		{
			synopsis.erase(full, full + (split - qualified.begin()));
			break;
		}
	}
	for(std::size_t i = 0; i < rows.size(); ++i)
	{
		auto &row = rows[i];
		auto &candidate = row.at("kind").string();

		if( not same_kind(kind, candidate) )
			continue;

		auto scope = row.contains("scope") ? row.at("scope").string() + "::" : "";
		if( canonical_name(scope + row.at("name").string()) != canonical_name(name) )
			continue;

		auto found = tokens(row.at("signature").string());
		if( not found.empty() and found.back() == ";" )
			found.pop_back();

		if( found == expected or found == synopsis )
			return i;

		if( candidate == "enum" and
			(std::ranges::find(expected, "{") != expected.end() or
			 std::ranges::find(synopsis, "{") != synopsis.end()) )
		{
			// The scanner emits each enumerator separately in declaration order.
			found.emplace_back("{");
			for(auto &member : rows)
			{
				if( member.at("kind").string() != "enumerator" or member.at("scope").string() != name )
					continue;

				if( found.back() != "{" )
					found.emplace_back(",");

				auto value = tokens(member.at("signature").string());
				found.insert(found.end(), value.begin(), value.end());
			}
			found.emplace_back("}");
			if( found == expected or found == synopsis )
				return i;
		}
		// A compact type synopsis can omit its base classes and final specifier.
		auto is_type_synopsis = [&found](const tokens_t &tokens)
		{
			return tokens.size() < found.size() and
				std::equal(tokens.begin(), tokens.end(), found.begin()) and
				(found[tokens.size()] == ":" or found[tokens.size()] == "final");
		};
		if( kind == "type" and (is_type_synopsis(expected) or is_type_synopsis(synopsis)) )
			return i;
	}
	return std::string::npos;
}

} //namespace docs::declarations
