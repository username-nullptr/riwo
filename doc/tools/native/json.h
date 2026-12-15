// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#ifndef RIWO_DOC_TOOLS_NATIVE_JSON_H
#define RIWO_DOC_TOOLS_NATIVE_JSON_H

#include <filesystem>
#include <variant>
#include <string>
#include <vector>
#include <map>

namespace docs
{

class json
{
public:
	using object_t = std::map<std::string,json>;
	using array_t = std::vector<json>;

public:
	json() = default;
	~json() = default;

	json(bool value);
	json(int value);

	json(std::int64_t value);
	json(std::string value);

	json(const char *value);
	json(array_t value);
	json(object_t value);

public:
	[[nodiscard]] static json parse(const std::string &input);
	[[nodiscard]] std::string dump() const;

	[[nodiscard]] const json &at(const std::string &key) const;
	[[nodiscard]] bool contains(const std::string &key) const;

	[[nodiscard]] const object_t &object() const;
	[[nodiscard]] const array_t &array() const;

	[[nodiscard]] const std::string &string() const;
	[[nodiscard]] std::int64_t integer() const;

public:
	[[nodiscard]] bool boolean() const;
	[[nodiscard]] bool is_null() const;

	[[nodiscard]] bool is_object() const;
	[[nodiscard]] bool is_array() const;

	[[nodiscard]] bool is_string() const;
	[[nodiscard]] bool is_number() const;
	[[nodiscard]] bool is_bool() const;

private:
	friend class json_parser;

	// Keep JSON numbers exact, including decimals outside the host's float range.
	struct number {
		std::string text {};
	};
	explicit json(number value);

	std::variant<std::monostate,
		bool, number, std::string, array_t, object_t
	> m_value {};
};

[[nodiscard]] std::string json_quote(const std::string &value);
[[nodiscard]] json read_json(const std::filesystem::path &path);

[[nodiscard]] std::string read_file(const std::filesystem::path &path);
void write_file(const std::filesystem::path &path, const std::string &content);

} // namespace docs


#endif //RIWO_DOC_TOOLS_NATIVE_JSON_H
