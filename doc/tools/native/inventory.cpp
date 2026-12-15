// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "inventory.h"
#include "api_review.h"

#include <riwo/core/cxx/exception.h>
#include <iostream>
#include <cctype>
#include <cstdint>
#include <string>
#include <string_view>

namespace docs { namespace
{

using tokens_t = std::vector<std::string>;
using conditions_t = std::vector<std::string>;

[[nodiscard]] bool word(char c) {
	return std::isalnum(static_cast<std::uint8_t>(c)) or c == '_';
}

[[nodiscard]] bool identifier(const std::string &s) {
	return not s.empty() and not std::isdigit(static_cast<std::uint8_t>(s[0])) and word(s[0]);
}

[[nodiscard]] bool whitespace(char c) {
	return std::isspace(static_cast<std::uint8_t>(c)) != 0;
}

[[nodiscard]] std::string join(const tokens_t &words, size_t first, size_t last)
{
	std::string out {};
	for(size_t i=first; i<last; ++i)
	{
		auto &t = words[i];
		if( i > first )
		{
			auto &p = words[i - 1];

			bool separated =
				(word(p.back()) and word(t.front())) or p == "," or
				((p == ">" or p == ")" or p == "]]" or p == "&" or p == "&&" or p == "*") and identifier(t)) or
				t == "=" or p == "=" or t == ":" or p == ":" or t == "{" or (p == "}" and identifier(t));

			if( separated )
				out += ' ';
		}
		out += t;
	}
	return out;
}

[[nodiscard]] size_t after_group
(const tokens_t &tokens, size_t start, const std::string &open, const std::string &close)
{
	int depth = 0;
	for(size_t i=start; i<tokens.size(); ++i)
	{
		if( tokens[i] == open )
			++depth;

		if( tokens[i] == close and --depth == 0 )
			return i + 1;
	}
	return tokens.size();
}

struct scope_frame
{
	enum scope_kind {
		root, names, type, enumeration
	} kind {};

	std::string scope {};
	bool visible = false;

	std::string access {};
	size_t enum_row = std::string::npos;
	size_t declaration_start = 0;
};

struct conditional_branch
{
	std::string current {};
	std::string previous {};
	bool guard = false;
};

struct declaration_scanner
{
	std::string header {};
	std::string_view source {};
	json::array_t &output;

	std::vector<scope_frame> scopes {{
		.kind = scope_frame::root,
		.scope = "",
		.visible = true,
		.access = "public"
	}};
	std::vector<conditional_branch> branches {};
	tokens_t decl {};

	conditions_t declaration_conditions {};
	tokens_t inline_directives {};
	std::string guard {};

	int parens = 0, brackets = 0, init = 0, body = 0;
	size_t declaration_start = 0, previous_end = 0, token_end = 0;
	size_t synopsis_end = std::string::npos;

	declaration_scanner(std::string path, json::array_t &declarations, std::string_view raw_source) :
		header(std::move(path)), source(raw_source), output(declarations) {}

	// Preserve the header's line breaks, tabs, spacing and attributes. Remove
	// only the enclosing scope's indentation when lifting a declaration out.
	[[nodiscard]] std::string spelling(size_t start, size_t end) const
	{
		auto newline = source.rfind('\n', start);
		auto line = newline == std::string_view::npos ? 0 : newline + 1;

		auto indent = source.substr(line, start - line);
		auto result = std::string(source.substr(start, end - start));

		if( not indent.empty() and indent.find_first_not_of(" \t") == std::string_view::npos )
		{
			auto prefix = "\n" + std::string(indent);
			for(size_t i=0; (i = result.find(prefix, i)) != std::string::npos; ++i)
				result.erase(i + 1, indent.size());
		}
		return result;
	}

	[[nodiscard]] conditions_t conditions() const
	{
		conditions_t result {};
		for(auto &b : branches)
		{
			if( not b.guard )
				result.push_back(b.current);
		}
		return result;
	}

	void emit(std::string kind, std::string name, const std::string &signature,
		const conditions_t &branch, bool global = false)
	{
		scope_frame *owner = &scopes.back();
		bool friend_function =
			kind == "function" and std::ranges::find(decl, "friend") != decl.end();

		if( not global and (not owner->visible or
			(owner->access == "private" and not friend_function)) )
			return ;

		json::object_t row {
			{"kind"     , kind     },
			{"signature", signature},
			{"name"     , name     }
		};
		if( friend_function )
		{
			row.emplace("declared_in", owner->scope);
			for(auto it=scopes.rbegin(); it!=scopes.rend(); ++it)
			{
				if( it->kind == scope_frame::names or it->kind == scope_frame::root )
				{
					owner = &*it;
					break;
				}
			}
		}
		if( not global and not owner->scope.empty() )
			row.emplace("scope", owner->scope);

		if( not source.empty() )
		{
			// A hidden friend belongs with its enclosing class in a browsing index,
			// even though its qualified name uses the surrounding namespace.
			auto lexical_scope = scopes.back().kind;

			row.emplace("top_level",
				global or lexical_scope == scope_frame::root or lexical_scope == scope_frame::names
			);
			std::string category = kind;

			if( not global and kind == "function" and owner->kind == scope_frame::type )
			{
				// A specialization may itself contain qualified template arguments.
				auto type = owner->scope.substr(0, owner->scope.find('<'));
				auto short_name = type.substr(type.find_last_of(':') + 1);

				if( name == short_name )
					category = "constructor";
				else if( name == "~" + short_name )
					category = "destructor";
				else
					category = "member-function";
			}
			row.emplace("category", category);
			if( global )
				row.emplace("spelling", signature);
			else
			{
				auto end = synopsis_end == std::string::npos ?
					previous_end : synopsis_end;

				row.emplace("spelling",
					spelling(declaration_start, end) + (kind == "enumerator" ? "" : ";")
				);
			}
		}
		if( not global and owner->access == "protected" )
			row.emplace("access", "protected");

		if( not branch.empty() )
		{
			json::array_t flags {};
			for(auto &flag : branch)
				flags.emplace_back(flag);
			row.emplace("conditions", std::move(flags));
		}
		if( not global and not inline_directives.empty() )
		{
			json::array_t directives {};
			for(auto &directive : inline_directives)
				directives.emplace_back(directive);
			row.emplace("inline_directives", std::move(directives));
		}
		output.emplace_back(std::move(row));
	}

	void directive(std::string line)
	{
		line.erase(0, line.find_first_not_of(" \t#"));

		auto split = line.find_first_of(" \t");
		auto op = line.substr(0, split);

		std::string text = split == std::string::npos ? "" : line.substr(split);
		auto comment = text.find("//");

		if( comment != std::string::npos )
			text.resize(comment);

		if( auto block = text.find("/*"); block != std::string::npos )
			text.resize(block);

		text.erase(0, text.find_first_not_of(" \t"));
		text.erase(text.find_last_not_of(" \t") + 1);

		if( (init or parens or brackets) and not decl.empty() and
			(op == "if" or op == "ifdef" or op == "ifndef" or op == "elif" or op == "else" or op == "endif") )
			inline_directives.push_back("#" + op + (text.empty() ? "" : " " + text));

		if( op == "if" or op == "ifndef" or op == "ifdef" )
		{
			bool is_guard = branches.empty() and guard.empty() and op == "ifndef" and text.ends_with("_H");
			if( is_guard )
				guard = text;

			std::string test {};
			if( op == "if" )
				test = text;
			else
			{
				test = op == "ifdef" ? "defined(" : "!defined(";
				test.append(text).append(")");
			}

			branches.push_back ({
				.current = test,
				.previous = test,
				.guard = is_guard
			});
		}
		else if( op == "elif" or op == "else" )
		{
			if( branches.empty() )
				riwo::runtime_error::loc_throw(header + ": unmatched #" + op);

			auto &b = branches.back();
			b.current = "!(" + b.previous + ")";

			if( op == "elif" )
			{
				b.current.append(" && (").append(text).append(")");
				b.previous = "(" + b.previous + ") || (" + text + ")";
			}
		}
		else if( op == "endif" )
		{
			if( branches.empty() )
				riwo::runtime_error::loc_throw(header + ": unmatched #endif");
			branches.pop_back();
		}
		else if( op == "cmakedefine01" and not text.empty() )
			emit("macro", text, "#cmakedefine01 " + text, conditions(), true);

		else if( op == "define" and not text.empty() and not body )
		{
			size_t end = 0;
			while( end < text.size() and word(text[end]) )
				++end;

			auto name = text.substr(0, end);
			if( name.empty() or name == guard )
				return ;

			if( end < text.size() and text[end] == '(' )
			{
				auto close = text.find(')', end + 1);
				if( close != std::string::npos )
					end = close + 1;
			}
			// Record parameters and object-like macro values. Function-like
			// replacement bodies are implementation and need no expansion.
			bool parameters = end > name.size();
			emit("macro", name,
				"#define " + (parameters ? text.substr(0, end) : text),
				conditions(), true
			);
		}
	}

	// Template parameters and attributes are part of the spelling, but do not
	// participate in locating the declaration's own name.
	[[nodiscard]] size_t start() const
	{
		size_t i = 0;
		while( i < decl.size() )
		{
			if( decl[i] == "[[" )
				i = after_group(decl, i, "[[", "]]");

			else if( decl[i] == "template" and i + 1 < decl.size() and decl[i + 1] == "<" )
				i = after_group(decl, i + 1, "<", ">");
			else
				break;
		}
		return i;
	}

	struct declaration_description {
		std::string kind {}, name {};
	};
	[[nodiscard]] declaration_description describe() const
	{
		size_t i = start(), n = decl.size();
		if( i == n )
			return {.kind = "review", .name = ""};

		if( decl[i] == "static_assert" or decl[i] == "return" )
			return {};

		if( decl[i] == "friend" and i + 1 < n and (decl[i + 1] == "class" or decl[i + 1] == "struct") )
			return {};

		if( decl[i] == "namespace" or decl[i] == "using" )
		{
			bool ns = decl[i] == "namespace";

			size_t end = std::find (
				decl.begin() + static_cast<tokens_t::difference_type>(i), decl.end(), "="
			) - decl.begin();

			auto first = i + 1;
			if( not ns and first < n and decl[first] == "namespace" )
			{
				return {
					.kind = "using-directive",
					.name = join(decl, first + 1, n)
				};
			}
			if( not ns and end == n and first < n )
			{
				// Inherited operators have compound names, e.g. using Base::operator[].
				auto op = std::find (
					decl.begin() + static_cast<tokens_t::difference_type>(first),
					decl.end(), "operator"
				);
				first = op == decl.end() ? n - 1 : static_cast<size_t>(op - decl.begin());
			}
			return {
				.kind = ns and end == n ? "namespace" : "alias",
				.name = join(decl, first, end)
			};
		}
		auto using_name = std::find (
			decl.begin() + static_cast<tokens_t::difference_type>(i),
			decl.end(), "using"
		);
		auto alias_equal = std::find (
			decl.begin() + static_cast<tokens_t::difference_type>(i),
			decl.end(), "="
		);
		if( using_name != decl.end() and (alias_equal == decl.end() or using_name < alias_equal) and
			using_name + 1 != decl.end() )
			return {"alias", *(using_name + 1)};

		// An anonymous inline aggregate is a data member when its closing
		// brace is followed by the member name, for example
		// `struct { int value; } limits;`. The opening brace is collected as
		// an initializer while scanning, so this case is recognized when the
		// complete declaration reaches finish().
		for(size_t j=i; j+1 < n; ++j)
		{
			if( (decl[j] != "struct" and decl[j] != "class" and decl[j] != "union") or
				decl[j + 1] != "{" )
				continue;

			int depth = 0;
			size_t close = j + 1;

			for(; close < n; ++close)
			{
				if( decl[close] == "{" )
					++depth;

				else if( decl[close] == "}" and --depth == 0 )
					break;
			}
			if( close + 1 < n and identifier(decl[close + 1]) )
				return {.kind = "field", .name = decl[close + 1]};
		}
		// requires clauses may precede the type keyword in constrained specializations.
		for(size_t j=i; j<n; ++j)
		{
			auto &t = decl[j];
			if( t == "concept" and j + 1 < n )
			{
				return {
					.kind = "concept",
					.name = decl[j + 1]
				};
			}
			if( t != "class" and t != "struct" and t != "enum" and t != "union" )
				continue;

			size_t at = j + 1;
			if( t == "enum" and at < n and (decl[at] == "class" or decl[at] == "struct") )
				++at;

			while( at < n and decl[at].starts_with("RIWO_") )
				++at;

			if( at == n or not identifier(decl[at]) )
				break;

			auto end = at + 1;
			while( end + 1 < n and decl[end] == "::" and identifier(decl[end + 1]) )
				end += 2;

			return {
				.kind = t == "enum" ? "enum" : t,
				.name = join(decl, at, end)
			};
		}
		size_t equal = n;
		size_t operation = n;

		for(size_t j=i; j<n; ++j)
		{
			if( decl[j] == "operator" )
			{
				operation = j;
				break;
			}
			if( decl[j] == "=" )
			{
				equal = j;
				break;
			}
		}
		size_t initializer = equal;
		size_t initializer_angle = 0;

		for(size_t j=i; j<equal; ++j)
		{
			if( decl[j] == "<" )
				++initializer_angle;

			else if( decl[j] == ">" and initializer_angle )
				--initializer_angle;

			else if( decl[j] == "{" and initializer_angle == 0 )
			{
				initializer = j;
				break;
			}
		}
		if( operation >= initializer )
			operation = n;

		if( operation < n )
		{
			size_t p = operation + 1;
			if( p + 1 < n and decl[p] == "(" and decl[p + 1] == ")" )
				p += 2;

			while( p < n and decl[p] != "(" )
				++p;

			return {
				.kind = "function",
				.name = join(decl, operation, p)
			};
		}
		size_t angle = 0;
		for(size_t j=i; j<initializer; ++j)
		{
			auto &t = decl[j];
			if( t == "<" )
			{
				++angle;
				continue;
			}
			if( t == ">" and angle )
			{
				--angle;
				continue;
			}
			if( angle or t != "(" )
				continue;

			if( j == i or not identifier(decl[j - 1]) or decl[j - 1] == "explicit" or
				decl[j - 1] == "decltype" or decl[j - 1] == "noexcept" or decl[j - 1] == "requires" or
				decl[j - 1] == "sizeof" or decl[j - 1] == "alignas" )
			{
				j = after_group(decl, j, "(", ")") - 1;
				continue;
			}
			return {
				.kind = decl[j - 1].starts_with("RIWO_") ? "macro-use" : "function",
				.name = (j >= 2 and decl[j - 2] == "~" ? "~" : "") + decl[j - 1]
			};
		}
		size_t name_end = equal;
		for(size_t j=i; j<equal; ++j)
		{
			if( decl[j] == "{" or decl[j] == "[" )
			{
				name_end = j;
				break;
			}
		}
		while( name_end > i and not identifier(decl[name_end - 1]) )
			--name_end;

		if( name_end <= i )
		{
			return {
				.kind = "review",
				.name = ""
			};
		}
		bool constant = std::find (
			decl.begin() + static_cast<tokens_t::difference_type>(i),
			decl.begin() + static_cast<tokens_t::difference_type>(name_end), "constexpr"
		) !=
			decl.begin() + static_cast<tokens_t::difference_type>(name_end);

		const char *kind = "variable";
		if( constant )
			kind = "constant";
		else if( scopes.back().kind == scope_frame::type )
			kind = "field";

		return {
			.kind = kind,
			.name = decl[name_end - 1]
		};
	}

	void finish()
	{
		if( not decl.empty() )
		{
			if( scopes.back().kind == scope_frame::enumeration )
				emit("enumerator", decl.front(), join(decl, 0, decl.size()), declaration_conditions);
			else
			{
				auto d = describe();
				if( not d.kind.empty() and d.kind != "namespace" )
					emit(d.kind, d.name, join(decl, 0, decl.size()) + ";", declaration_conditions);
			}
		}
		decl.clear();
		inline_directives.clear();
	}

	void token(std::string t)
	{
		if( body )
		{
			if( t == "{" )
				++body;
			else if( t == "}" )
				--body;
			return ;
		}
		if( decl.empty() )
			declaration_conditions = conditions();

		if( t == "(" )
			++parens;

		if( t == ")" and parens > 0 )
			--parens;

		if( t == "[" or t == "[[" )
			++brackets;

		if( (t == "]" or t == "]]") and brackets > 0 )
			--brackets;

		if( parens or brackets )
		{
			decl.push_back(std::move(t));
			return ;
		}
		// These class macros expand to deleted declarations with terminating
		// semicolons. The invocation in a public header has no semicolon.
		if( t == ")" and not decl.empty() and decl.front().starts_with("RIWO_DISABLE_") )
		{
			decl.push_back(std::move(t));
			finish();
			return ;
		}
		if( init )
		{
			if( t == "{" )
				++init;
			if( t == "}" )
				--init;

			decl.push_back(std::move(t));
			return ;
		}
		// Base classes, final and constructor initializers belong to a definition.
		// The standalone declaration shown in a synopsis ends before them.
		if( not source.empty() and synopsis_end == std::string::npos and (t == ":" or t == "final") )
		{
			auto d = describe();

			if( d.kind == "class" or d.kind == "struct" or
				(t == ":" and d.kind == "function" and scopes.back().kind == scope_frame::type and
				 (scopes.back().scope.ends_with("::" + d.name) or scopes.back().scope == d.name) and
				 std::ranges::find(decl, "?") == decl.end()) )
				synopsis_end = previous_end;
		}
		if( t == ":" and decl.size() == 1 and
			(decl[0] == "public" or decl[0] == "private" or decl[0] == "protected") )
		{
			scopes.back().access = decl[0];
			decl.clear();
		}
		else if( t == ";" or (t == "," and scopes.back().kind == scope_frame::enumeration) )
			finish();

		else if( t == "}" )
		{
			finish();
			if( scopes.size() <= 1 )
				riwo::runtime_error::loc_throw(header + ": unmatched scope brace");

			if( scopes.back().enum_row != std::string::npos )
			{
				auto &frame = scopes.back();
				auto row = output[frame.enum_row].object();

				row.emplace("definition", spelling(frame.declaration_start, token_end) + ";");
				output[frame.enum_row] = json(std::move(row));
			}
			scopes.pop_back();
		}
		else if( t == "{" )
		{
			auto d = describe();

			const bool class_type = d.kind == "struct" or d.kind == "class" or d.kind == "union";
			const bool anonymous_member_aggregate =
				class_type and d.name.empty() and scopes.back().kind == scope_frame::type;
			const bool scope_declaration = class_type or d.kind == "namespace" or d.kind == "enum";
			const bool function_or_linkage_body =
				d.kind == "function" or (decl.size() == 2 and decl[0] == "extern");

			if( anonymous_member_aggregate or (not scope_declaration and not function_or_linkage_body) )
			{
				init = 1;
				decl.push_back(std::move(t));
			}
			else if( scope_declaration )
			{
				auto &parent = scopes.back();

				bool visible =
					parent.visible and parent.access != "private" and not d.name.empty() and
					d.name != "detail" and not d.name.starts_with("detail::") and
					not d.name.ends_with("::detail") and d.name.find("::detail::") == std::string::npos;

				auto old_size = output.size();
				if( d.kind != "namespace" and visible )
					emit(d.kind, d.name, join(decl, 0, decl.size()), declaration_conditions);

				std::string scope = parent.scope.empty() ? d.name : parent.scope + "::" + d.name;

				// A partial or full class specialization owns its own members.
				// Include the template arguments in that lexical scope.
				for(size_t i=start(); i+1 < decl.size(); ++i)
				{
					if( decl[i] == ":" )
						break;

					if( decl[i] == d.name and decl[i + 1] == "<" )
					{
						scope += join(decl, i + 1, after_group(decl, i + 1, "<", ">"));
						break;
					}
				}
				auto kind = scope_frame::type;
				if( d.kind == "namespace" )
					kind = scope_frame::names;
				else if( d.kind == "enum" )
					kind = scope_frame::enumeration;

				scopes.push_back ({
					.kind = kind,
					.scope = std::move(scope),
					.visible = visible,
					.access = d.kind == "class" ? "private" : "public"
				});
				if( not source.empty() and kind == scope_frame::enumeration and output.size() != old_size )
				{
					scopes.back().enum_row = old_size;
					scopes.back().declaration_start = declaration_start;
				}
				decl.clear();
			}
			else
			{
				// A constructor's member-initializer list belongs to its definition.
				if( d.kind == "function" and scopes.back().kind == scope_frame::type and
					(scopes.back().scope.ends_with("::" + d.name) or scopes.back().scope == d.name) )
				{
					auto colon = std::ranges::find(decl, ":");
					if( colon != decl.end() and std::find(decl.begin(), colon, "?") == colon )
						decl.erase(colon, decl.end());
				}
				finish();
				body = 1;
			}
		}
		else
			decl.push_back(std::move(t));
	}

	void scan(const std::string &input)
	{
		bool first = true;
		for(size_t i=0; i<input.size(); )
		{
			char c = input[i];
			if( whitespace(c) )
			{
				if( c == '\n' )
					first = true;
				++i;
				continue;
			}
			if( input.compare(i, 2, "//") == 0 )
			{
				i = input.find('\n', i + 2);
				if( i == std::string::npos )
					break;
				continue;
			}
			if( input.compare(i, 2, "/*") == 0 )
			{
				auto end = input.find("*/", i + 2);
				if( end == std::string::npos )
					riwo::runtime_error::loc_throw(header + ": unclosed comment");

				if( input.find('\n', i + 2) < end )
					first = true;

				i = end + 2;
				continue;
			}
			if( first and c == '#' )
			{
				std::string logical;
				do {
					auto end = input.find('\n', i);
					if( end == std::string::npos )
						end = input.size();

					bool continued = end > i and input[end - 1] == '\\';
					logical += input.substr(i, end - i - (continued ? 1 : 0));

					i = end < input.size() ? end + 1 : end;
					if( not continued )
						break;

					logical += ' ';
				}
				while( i < input.size() );

				directive(std::move(logical));
				first = true;
				continue;
			}
			first = false;
			auto begin = i++;

			if( c == '"' or c == '\'' )
			{
				while( i < input.size() )
				{
					char x = input[i++];
					if( x == '\\' and i < input.size() )
						++i;

					else if( x == c )
						break;
				}
			}
			else if( word(c) )
			{
				bool numeric = std::isdigit(static_cast<std::uint8_t>(c)) != 0;

				while (
					i < input.size() and (
						word(input[i]) or (
							numeric and input[i] == '\'' and i + 1 < input.size() and word(input[i + 1])
						)
					)
				)
					++i;
			}
			else
			{
				constexpr std::string_view operators[] = {
					"<=>", "...", "::", "[[", "]]", "&&", "||",
					"==",  "!=",  "<=", ">=", "+=", "-=", "*=",
					"/=",  "&=",  "|=", "^=", "++", "--", "->"
				};
				for(auto op : operators)
				{
					if( input.compare(begin, op.size(), op) == 0 )
					{
						i = begin + op.size();
						break;
					}
				}
			}
			if( decl.empty() )
			{
				declaration_start = begin;
				synopsis_end = std::string::npos;
			}
			previous_end = token_end;
			token_end = i;
			token(input.substr(begin, i - begin));
		}
		if( scopes.size() != 1 or not branches.empty() or parens or brackets or init or body )
			riwo::runtime_error::loc_throw(header + ": unbalanced header structure during candidate scan");
		finish();
	}
};

} // namespace

json::array_t scan_header_declarations(const std::string &header, const std::string &source, bool include_source)
{
	json::array_t declarations {};
	declaration_scanner scanner(header, declarations,
		include_source ? std::string_view(source) : std::string_view()
	);
	scanner.scan(source);
	return declarations;
}

void api_inventory(const fs::path &repo, const fs::path &source,
	const fs::path &output, inventory_mode mode, bool require_complete)
{
	auto headers = read_json(output / "api-headers.json");
	bool write = mode == inventory_mode::write;

	api_review review(source, headers, not write);
	std::map<std::string, std::vector<std::string>> grouped;

	size_t count = 0;
	for(auto &entry : headers.at("headers").array())
	{
		if( entry.at("classification").string() == "internal" )
			continue;

		auto &path = entry.at("path").string();

		auto declarations = scan_header_declarations (
			path, read_file(repo / entry.at("source").string())
		);
		review.classify(entry, declarations);

		// The package-wide umbrella has no component of its own.
		if( entry.at("component").string().empty() and declarations.empty() )
			continue;

		count += declarations.size();
		auto &component = entry.at("component").string();
		auto &records = grouped[component.empty() ? "package" : component];
		if( mode == inventory_mode::review or mode == inventory_mode::coverage )
			continue;

		std::string record =
			"    {\"header\": " + json_quote(path) +
			", \"review_group\": " + json_quote(review.group(path)) + ", \"declarations\": [";

		for(size_t i=0; i<declarations.size(); ++i)
			record.append(i ? ",\n      " : "\n      ").append(declarations[i].dump());
		record += "\n    ]}";

		records.emplace_back(std::move(record));
	}
	review.verify(require_complete);
	std::cout << "Verified " << count << " declaration candidates in " << grouped.size() << " components\n";

	if( not write )
		std::cout << review.coverage_summary() << '\n';

	if( mode == inventory_mode::review )
		return ;

	if( mode == inventory_mode::coverage )
	{
		auto contract = load_contract(source, repo, output, {});
		prepare_references(contract, source, false);
		auto report = output / "API_COVERAGE.md";
		write_file(report, review.coverage_report(contract));
		std::cout << "Wrote API coverage to " << report << '\n';
		return ;
	}

	auto dir = output / "api-candidates";
	if( write )
		fs::create_directories(dir);

	std::set<fs::path> expected {};
	for(auto &[component, records] : grouped)
	{
		auto path = dir / (component + ".json");
		expected.insert(path.filename());

		std::string snapshot =
			"{\n  \"contract_version\": 1,\n  \"component\": " + json_quote(component) +
			",\n  \"classification\": \"review-candidates\",\n  \"headers\": [\n";

		for(size_t i=0; i<records.size(); ++i)
			snapshot.append(i ? ",\n" : "").append(records[i]);

		snapshot += "\n  ]\n}\n";
		if( write )
			write_file(path, snapshot);

		else if( not fs::is_regular_file(path) or read_file(path) != snapshot )
		{
			riwo::runtime_error::loc_throw (
				"API declaration candidates changed for " + component +
				". Regenerate with inventory --write-inventory and review the candidate diff."
			);
		}
	}
	for(auto &item : fs::directory_iterator(dir))
	{
		if( item.path().extension() == ".json" and
			not expected.contains(item.path().filename()) )
		{
			riwo::runtime_error::loc_throw (
				"Unexpected API candidate snapshot: " + item.path().generic_string()
			);
		}
	}
}

} // namespace docs
