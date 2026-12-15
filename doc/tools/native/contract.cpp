// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "contract.h"
#include "declarations.h"
#include "inventory.h"
#include "check.h"

#include <riwo/core/global.h>
#include <ranges>
#include <regex>

#if defined(__MINGW32__)
# include <windows.h>
#endif //__MINGW32__

namespace docs { namespace
{

using string_set_t = std::set<std::string>;
using by_id_t = std::map<std::string, const json*>;
using anchors_t = std::vector<std::string>;

const std::regex g_id_pattern (
	"[a-z0-9][a-z0-9._-]*"
);
const std::regex g_slug_pattern (
	"[a-z0-9][a-z0-9-]*(/[a-z0-9][a-z0-9-]*)*"
);
const std::regex g_locale_pattern (
	"[a-zA-Z][a-zA-Z0-9]*(-[a-zA-Z0-9]+)*"
);
const std::regex g_heading_pattern (
	R"(^#{2,4}[ \t]+.+?[ \t]+\{#([A-Za-z0-9][A-Za-z0-9_.-]*)\}\s*$)"
);
const std::regex g_reference_pattern (
	R"(\{\{(page|api|snippet|signature|repo):([^{}#]+)(?:#([A-Za-z0-9_.-]+))?\}\})"
);

void require
(bool condition, const std::string &message, const std::source_location &loc = std::source_location::current())
{
	if( not condition )
		riwo::runtime_error::loc_throw(message, loc);
}

const json &field(const json &record, const std::string &key, const std::string &label)
{
	require(record.contains(key),
		std::string(label).append(" missing required field '").append(key).append("'")
	);
	return record.at(key);
}

const std::string &string_field(const json &record, const std::string &key, const std::string &label)
{
	auto &value = field(record, key, label);
	require(value.is_string() and value.string().find_first_not_of(" \n\t\r") != std::string::npos,
		std::string(label).append(".").append(key).append(" must be a nonempty string")
	);
	return value.string();
}

string_set_t string_set(const json &values, const std::string &label)
{
	string_set_t result {};
	for(auto &item : values.array())
	{
		require(item.is_string() and item.string().find_first_not_of(" \r\n\t") != std::string::npos,
			label + " must contain nonempty strings"
		);
		require(result.insert(item.string()).second,
			label + " contains duplicate " + item.string()
		);
	}
	return result;
}

[[nodiscard]] string_set_t keys(const json &record)
{
	string_set_t result {};
	for(auto &key : record.object() | std::views::keys)
		result.insert(key);
	return result;
}

[[nodiscard]] json manifest(const fs::path &shared, const std::string &filename)
{
	auto data = read_json(shared / filename);
	auto &version = field(data, "contract_version", filename);

	require(version.is_number() and version.integer() == 1,
		filename + ": unsupported contract_version"
	);
	return data;
}

fs::path resolve_existing(const fs::path &path)
{
#if defined(__MINGW32__)
	// Some MinGW distributions report ENOENT from canonical() for ordinary
	// existing directories. Resolve the underlying file, including junctions.
	struct file_handle {
		HANDLE value;
		~file_handle() { if( value != INVALID_HANDLE_VALUE ) CloseHandle(value); }
	};
	file_handle file {
		CreateFileW(path.c_str(), 0, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
			nullptr, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, nullptr
		)
	};
	require(file.value != INVALID_HANDLE_VALUE, "cannot open " + path.generic_string());

	DWORD size = GetFinalPathNameByHandleW(file.value, nullptr, 0, FILE_NAME_NORMALIZED);
	require(size != 0, "cannot resolve " + path.generic_string());

	std::wstring name(size, L'\0');
	DWORD length = GetFinalPathNameByHandleW (
		file.value, name.data(), size, FILE_NAME_NORMALIZED
	);
	require(length > 0 and length < size, "cannot resolve " + path.generic_string());
	name.resize(length);

	if( name.starts_with(L"\\\\?\\UNC\\") )
		name.replace(0, 8, L"\\\\");

	else if( name.starts_with(L"\\\\?\\") )
		name.erase(0, 4);

	return fs::path(std::move(name));

#else //__MINGW32__
	return fs::canonical(path);
#endif //__MINGW32__
}

[[nodiscard]] fs::path source_path
(const fs::path &root, const std::string &relative, const std::string &label)
{
	fs::path path(std::u8string(relative.begin(), relative.end()));
	require (
		not path.has_root_path() and std::ranges::find(path, "..") == path.end() and
		relative.find('\\') == std::string::npos and relative.find(':') == std::string::npos and
		relative.find('\0') == std::string::npos, label + " must stay inside its source root"
	);
	auto resolved = resolve_existing(root / path);
	auto local = resolved.lexically_relative(root);

	require(not local.empty() and local != "." and *local.begin() != "..",
		label + " must stay inside its source root"
	);
	return resolved;
}

fs::path source_file
(const fs::path &root, const std::string &relative, const std::string &label)
{
	auto resolved = source_path(root, relative, label);
	require(fs::is_regular_file(resolved),
		std::string(label).append(" source was not found: ").append(relative)
	);
	return resolved;
}

[[nodiscard]] by_id_t index_records
(const json &records, const std::string &key, const std::string &label)
{
	by_id_t result {};
	for(auto &record : records.array())
	{
		auto &id = string_field(record, key, label);
		require(std::regex_match(id, g_id_pattern),
			std::string("invalid ").append(label).append(" ID: ").append(id)
		);
		require(result.emplace(id, &record).second,
			std::string("duplicate ").append(label).append(" ID: ").append(id)
		);
	}
	return result;
}

const json &lookup
(const by_id_t &index, const std::string &id, const std::string &label)
{
	auto it = index.find(id);
	require(it != index.end(), std::string(label).append(" ").append(id));
	return *it->second;
}

void require_fields(const json &record, const json &fields, const std::string &label)
{
	for(const auto &required : string_set(fields, label + " required fields"))
		field(record, required, label);
}

void validate_status
(const std::string &status, const string_set_t &statuses, const std::string &label)
{
	require(statuses.contains(status),
		std::string(label).append(" has invalid status ").append(status)
	);
}

[[nodiscard]] string_set_t enabled_locales(const json &manifest)
{
	string_set_t all {}, enabled {};
	for(auto &locale : manifest.at("locales").array())
	{
		auto &id = string_field(locale, "id", "locale");
		require(std::regex_match(id, g_locale_pattern), "invalid locale ID: " + id);
		require(all.insert(id).second, "duplicate locale ID: " + id);

		string_field(locale, "label", id);
		string_field(locale, "html_lang", id);

		if( field(locale, "enabled", id).boolean() )
			enabled.insert(id);
	}
	require(enabled.contains(manifest.at("default_locale").string()),
		"default_locale must identify an enabled locale"
	);
	return enabled;
}

const json &localizations
(const json &record, const string_set_t &locales, const string_set_t &statuses, const std::string &label)
{
	auto &localized = field(record, "localizations", label);
	require(keys(localized) == locales, label + " locale pairing mismatch");

	for(auto &[locale, item] : localized.object())
	{
		std::string localized_label = label;
		localized_label.append(".").append(locale);
		validate_status(string_field(item, "status", localized_label), statuses, localized_label);
	}
	return localized;
}

struct reference
{
	std::string
	kind {}, target {}, anchor {}, heading {};
};

struct page_content
{
	std::string body {};
	anchors_t anchors {};
	std::vector<reference> references {};
};

// Resolve links before splitting topics into symbol pages. HTML and the
// Markdown manual may both move a declaration away from its source file.
struct source_links
{
	struct page_target {
		std::string id {}, locale {};
	};
	std::map<std::string, page_target> pages {};
	by_id_t symbols {};

	[[nodiscard]] std::string rewrite(const std::string &line, const std::string &file) const
	{
		// Leave inline code, local fragments and external URLs to the renderers.
		static const std::regex token (
			R"(`[^`]+`|\[([^\]]+)\]\(([A-Za-z0-9._~/-]+)(#[A-Za-z0-9_.-]+)?\))"
		);
		if( line.find("](") == std::string::npos )
			return line;

		std::string result {};
		size_t cursor = 0;

		for(std::sregex_iterator it(line.begin(), line.end(), token), end; it!=end; ++it)
		{
			auto &m = *it;
			if( not m[2].matched )
				continue;

			auto path = (fs::path(file).parent_path() / m[2].str())
				.lexically_normal().generic_string();

			std::string fragment = m[3];
			auto diagnostic = file + " invalid source link: " + m[2].str().append(fragment);

			std::string target {};
			bool default_label = false;

			if( auto page = pages.find(path); page != pages.end() )
			{
				auto &[id, lang] = page->second;
				if( lang != pages.at(file).locale )
					continue; // Explicit language links keep their destination.

				auto symbol = symbols.find(id + fragment);
				if( symbol == symbols.end() )
					target = "{{page:" + id + fragment.append("}}");
				else
				{
					target = "{{api:" + symbol->second->at("entity_id").string() + "}}";
					default_label = m[1].str() == "`" + symbol->second->at("qualified_name").string() + "`";
				}
			}
			else
			{
				require(path.starts_with("../") and fragment.empty(), diagnostic);
				auto repo_path = (fs::path("doc/source") / path).lexically_normal().generic_string();

				require(not repo_path.starts_with("../"), diagnostic);
				target = "{{repo:" + repo_path + "}}";
			}
			result.append(line, cursor, m.position() - cursor);

			if( default_label )
				result += target;
			else
				result.append("[").append(m[1].str()).append("](").append(target).append(")");

			cursor = m.position() + m.length();
		}
		return result.append(line, cursor);
	}
};

[[nodiscard]] page_content inspect_page
(const std::string &label, const std::string &markdown, const source_links *links = nullptr)
{
	static const std::regex named_anchor (
		R"re( <a name="([A-Za-z0-9][A-Za-z0-9_.-]*)"></a>\s*$)re"
	);
	static const std::regex directive (
		R"(^<!-- (signature|snippet|api-index):([A-Za-z0-9_.-]+) -->$)"
	);
	page_content content {};
	std::istringstream input(markdown);

	std::string fallback_end {};
	string_set_t seen {};
	bool fenced = false;

	for(std::string line; std::getline(input, line); )
	{
		// Source links in the fallback are checked separately. The manuals
		// replace the whole block with the current snippet or API index.
		if( not fallback_end.empty() )
		{
			if( line == fallback_end )
				fallback_end.clear();
			else
				require(not line.starts_with("<!--"), (label + " missing ").append(fallback_end));
			continue;
		}
		if( fenced or line.starts_with("```") )
		{
			if( line.starts_with("```") )
				fenced = not fenced;

			content.body.append(line).append("\n");
			continue;
		}
		if( line == "undefined" or line == "[object Object]" )
		{
			riwo::runtime_error::loc_throw (
				std::string(label).append(" contains an unresolved description: ").append(line)
			);
		}
		std::smatch heading {};
		if( line.starts_with("##") and std::regex_search(line, heading, named_anchor) )
			line.replace(heading.position(), heading.length(), " {#" + heading[1].str() + "}");

		if( line.starts_with("<!--") and std::regex_match(line, heading, directive) )
		{
			if( heading[1] != "signature" )
				fallback_end = "<!-- /" + heading[1].str() + " -->";
			line = "{{" + heading[1].str() + ":" + heading[2].str() + "}}";
		}
		if( links )
			line = links->rewrite(line, label);
		content.body.append(line).append("\n");

		if( std::regex_match(line, heading, g_heading_pattern) )
		{
			auto anchor = heading[1].str();
			require(seen.insert(anchor).second,
				std::string(label).append(" duplicate heading anchor: ").append(anchor)
			);
			content.anchors.push_back(anchor);
		}
		for(std::sregex_iterator match(line.begin(), line.end(), g_reference_pattern), end;
			match != end; ++match)
		{
			content.references.push_back ({
				.kind = (*match)[1].str(),
				.target = (*match)[2].str(),
				.anchor = (*match)[3].str(),
				.heading = content.anchors.empty() ? "" : content.anchors.back()
			});
		}
	}
	require(not fenced, label + " unclosed fenced code block");
	require(fallback_end.empty(), label + " missing " + fallback_end);
	return content;
}

struct contract_validator
{
	const documentation_contract &input;
	fs::path source {}, repo {};

	string_set_t locales {}, statuses {};
	by_id_t pages {}, entities {}, examples {};

	std::map<std::string, anchors_t> anchors {};
	std::map<std::string, std::vector<reference>> references {};

	contract_validator(const documentation_contract &contract, fs::path source_root, fs::path repo_root) :
		input(contract),
		source(std::move(source_root)),
		repo(std::move(repo_root)),
		locales(enabled_locales(input.locales)),
		statuses(string_set(input.schema.at("statuses"), "statuses")),
		pages(index_records(input.pages.at("pages"), "id", "page")),
		entities(index_records(input.api.at("entities"), "entity_id", "API")),
		examples(index_records(input.examples.at("examples"), "id", "example"))
	{}

	void validate_schema() const
	{
		auto &transitions = input.schema.at("status_transitions");
		require(not statuses.empty() and keys(transitions) == statuses,
			"status transitions must define every status"
		);
		for(auto &[status, next] : transitions.object())
		{
			for(auto &allowed : string_set(next, "transitions from " + status))
				validate_status(allowed, statuses, "transition from " + status);
		}
		require(keys(input.schema.at("page_types")) == string_set_t {"api", "article", "example", "tutorial"},
			"schema must define article, tutorial, example and api page types"
		);
	}

	void validate_pages(documentation_contract &data)
	{
		require(not pages.empty(), "page-map must define at least one page");
		source_links links;
		std::map<std::string, std::string> sources {};
		for(auto &[id, page] : pages)
		{
			for(auto &[lang, local] : localizations(*page, locales, statuses, id).object())
			{
				auto &file = string_field(local, "source", id);
				require(links.pages.emplace(file, source_links::page_target{id, lang}).second,
					"duplicate page source: " + file
				);
				sources.emplace(file, read_file(source_file(source, file, id)));
			}
		}
		// A standalone source copy has the same layout relative to the
		// checkout as doc/source, even when validating a staged translation.
		check_markdown_links(sources, repo, repo / "doc/source");
		for(auto &[id, entity] : entities)
		{
			auto key = string_field(*entity, "page_id", id) + "#" + string_field(*entity, "anchor", id);
			links.symbols.emplace(key, entity);
		}

		auto &version = string_field(input.pages, "version", "page-map");
		string_set_t routes {"index", "404"};

		for(auto &[id, page_ptr] : pages)
		{
			auto &page = *page_ptr;
			auto &slug = string_field(page, "slug", id);

			require(std::regex_match(slug, g_slug_pattern),
				std::string(id).append(" invalid page slug: ").append(slug)
			);
			require(routes.insert(slug).second, "duplicate or reserved page slug: " + slug);

			string_field(page, "module", id);
			require(string_field(page, "version", id) == version, id + " version differs from page-map");

			auto unused = field(page, "order", id).integer(); RIWO_UNUSED(unused);
			require(not string_set(field(page, "navigation", id), id + ".navigation").empty(),
				id + " has no navigation"
			);
			auto &type = string_field(page, "type", id);
			auto &definition = field(input.schema.at("page_types"), type, "page_types");

			require_fields(page, definition.at("required_fields"), id);
			if( type == "article" )
				string_field(page, "topic", id);

			if( type == "tutorial" )
			{
				require(not string_set(page.at("learning_objectives"), id).empty(), id + " has no learning objectives");
				for(const auto &prereq : string_set(page.at("prerequisites"), id))
					lookup(pages, prereq, id + " references unknown prerequisite page");
			}
			if( type == "example" )
			{
				auto &example = lookup(examples,
					string_field(page, "example_id", id), id + " references unknown example"
				);
				require(example.at("page_id").string() == id, id + " example points to a different page");
			}
			if( type == "api" )
			{
				for(const auto &entity_id : string_set(page.at("entities"), id + ".entities"))
				{
					auto &entity = lookup(entities, entity_id, id + " references unknown API");
					require(entity.at("page_id").string() == id,
						std::string(id).append(" lists misplaced entity ").append(entity_id)
					);
				}
			}
			bool first = true;
			auto required_sections = string_set(definition.at("required_sections"), type);

			for(auto &[locale, item] : page.at("localizations").object())
			{
				std::string label = id;
				label.append(".").append(locale);

				string_field(item, "title", label);
				string_field(item, "nav_label", label);

				auto &file = item.at("source").string();
				auto content = inspect_page(file, sources.at(file), &links);
				data.source_bodies.emplace(file, std::move(content.body));

				for(auto &reference : content.references)
				{
					if( reference.kind == "repo" )
						data.repository_links[file].insert(reference.target);
				}
				for(auto &section : required_sections)
				{
					require (
						std::ranges::find(content.anchors, section) != content.anchors.end(),
						std::string(label).append(" missing section ").append(section)
					);
				}
				if( first )
					anchors[id] = content.anchors;

				require(anchors.at(id) == content.anchors, label + " has different heading anchors or order");

				first = false;
				references[id].insert(references[id].end(), content.references.begin(), content.references.end());
			}
		}
	}

	void validate_glossary() const
	{
		auto terms = index_records(input.glossary.at("terms"), "id", "glossary term");
		for(auto &[id, term] : terms)
		{
			for(auto key : {"en", "kind", "notes"})
				string_field(*term, key, id);

			for(auto &locale : locales)
				string_field(*term, locale, id);

			require(field(*term, "do_not_translate", id).is_bool(),
				id + ".do_not_translate must be boolean"
			);
		}
	}

	[[nodiscard]] const json &paired_page
	(const json &record, const std::string &id, const std::string &type) const
	{
		auto &page = lookup(pages,
			string_field(record, "page_id", id), id + " references unknown page"
		);
		require(page.at("type").string() == type,
			std::string(id).append(" requires a page of type ").append(type)
		);

		auto &localized = localizations(record, locales, statuses, id);
		for(auto &[locale, item] : localized.object())
		{
			require(item.at("status").string() == page.at("localizations").at(locale).at("status").string(),
				std::string(id).append(" status differs from its ").append(locale).append(" page status")
			);
		}
		return page;
	}

	[[nodiscard]] string_set_t validate_examples() const
	{
		auto kinds = string_set(input.schema.at("example_kinds"), "example_kinds");
		string_set_t targets {};

		for(auto &[id, ptr] : examples)
		{
			auto &example = *ptr;
			require_fields(example, input.schema.at("example_required_fields"), id);

			auto &page = paired_page(example, id, "example");
			require(page.at("example_id").string() == id, id + " is not paired with its page");

			string_field(example, "module", id);
			require(kinds.contains(string_field(example, "kind", id)), id + " unknown example kind");

			auto &target = string_field(example, "target", id);
			require(targets.insert(target).second, "duplicate example target: " + target);
			source_file(repo, string_field(example, "source", id), id);

			for(auto key : {"dependencies", "platforms"})
				string_set(example.at(key), id + "." + key);

			for(auto &related : string_set(example.at("related_api"), id))
				lookup(entities, related, id + " references unknown API");

			for(auto &related : string_set(example.at("related_pages"), id))
				lookup(pages, related, id + " references unknown page");
		}
		return targets;
	}

	void validate_entities(const string_set_t &targets,
		std::map<std::string, api_declaration> &declarations_by_id, const json &inventory) const
	{
		auto &kinds = input.schema.at("api_kinds");
		by_id_t headers {}, components {};

		for(auto &header : inventory.at("headers").array())
		{
			require(headers.emplace(header.at("path").string(), &header).second,
				"duplicate installed API header"
			);
		}
		for(auto &component : inventory.at("component_targets").array())
		{
			require(components.emplace(component.at("component").string(), &component).second,
				"duplicate API component"
			);
		}
		std::map<std::string, json::array_t> parsed_headers {};
		std::map<std::string, std::set<std::size_t>> indexed_declarations {};

		std::map<std::string, string_set_t> indexed_anchors {};
		string_set_t type_names {};

		for(auto &[id, ptr] : entities)
		{
			auto &entity = *ptr;
			require_fields(entity, input.schema.at("api_required_fields"), id);
			require_fields(entity, field(kinds, string_field(entity, "kind", id), "api_kinds"), id);

			for(auto key : {
					"qualified_name", "module", "component", "target", "signature",
					"since", "threading", "ownership", "cancellation"
				})
				string_field(entity, key, id);

			auto &path = string_field(entity, "header", id);

			auto &header = lookup(headers, path,
				id + " references unknown installed header"
			);
			auto &component = lookup(components, entity.at("component").string(),
				id + " references unknown component"
			);
			auto &visibility = header.at("classification").string();

			require(visibility == "public" or visibility == "umbrella" or visibility == "generated",
				std::string(id).append(" header is not classified as public: ").append(path)
			);
			require (
				header.at("component").string() == entity.at("component").string() and
				component.at("target").string() == entity.at("target").string(),
				id + " component or target disagrees with the installed header inventory"
			);
			auto &module = lookup(pages,
				"module." + entity.at("component").string(), id + " references unknown module"
			);
			require(module.at("module").string() == entity.at("module").string(),
				id + " component/module mismatch"
			);
			if( not parsed_headers.contains(path) )
			{
				auto file = source_file(repo, header.at("source").string(), id + ".header");
				parsed_headers.emplace(path, scan_header_declarations(path, read_file(file), true));
			}
			auto &name = entity.at("qualified_name").string();
			auto &signature = entity.at("signature").string();

			auto offset = declarations::find (
				parsed_headers.at(path), name, entity.at("kind").string(), signature
			);
			require(offset != std::string::npos,
				std::string(id).append(" declaration does not match ")
					.append(path).append(": ").append(signature)
			);
			require(indexed_declarations[path].insert(offset).second,
				std::string(id).append(" duplicates another declaration of ").append(name)
			);
			auto &matched = parsed_headers.at(path)[offset];
			bool enum_body = matched.contains("definition") and signature.find('{') != std::string::npos;
			auto &category = matched.at("category").string();

			if( category == "class" or category == "struct" or category == "union" or category == "enum" )
				type_names.insert(name);

			declarations_by_id.emplace(id, api_declaration {
				.category = category,
				.spelling = matched.at(enum_body ? "definition" : "spelling").string(),
				.top_level = matched.at("top_level").boolean(),
				.declared_in = matched.contains("declared_in") ? matched.at("declared_in").string() : ""
			});
			require(targets.contains(string_field(entity, "probe", id)),
				id + " references unknown probe target"
			);
			string_set(entity.at("errors"), id + ".errors");

			for(auto &related : string_set(entity.at("related"), id + ".related"))
				lookup(entities, related, id + " references unknown related API");

			auto &page = paired_page(entity, id, "api");

			require(page.at("module").string() == entity.at("module").string(),
				id + " owning page/module mismatch"
			);
			require(string_set(page.at("entities"), id).contains(id),
				id + " is absent from its page"
			);
			auto &page_id = page.at("id").string();
			auto &page_anchors = anchors.at(page_id);
			auto &anchor = string_field(entity, "anchor", id);

			require(std::ranges::find(page_anchors, anchor) != page_anchors.end(),
				std::string(id).append(" anchor is missing: ").append(anchor)
			);
			require(indexed_anchors[page_id].insert(anchor).second,
				std::string(id).append(" shares an API anchor with another entity: ")
					.append(page_id).append("#").append(anchor)
			);
			validate_status(string_field(entity, "status", id), statuses, id);
		}
		// Out-of-line definitions such as class store::lease occur at namespace
		// scope but belong in the enclosing type's reference.
		for(auto &[id, declaration] : declarations_by_id)
		{
			if( not declaration.top_level )
				continue;

			auto &name = entities.at(id)->at("qualified_name").string();
			auto split = name.rfind("::");

			if( split != std::string::npos and type_names.contains(name.substr(0, split)) )
				declaration.top_level = false;
		}
	}

	void validate_references() const
	{
		for(auto &[id, page_refs] : references)
		{
			for(auto &ref : page_refs)
			{
				if( ref.kind == "page" )
				{
					lookup(pages, ref.target, id + " references unknown page");
					auto &target = anchors.at(ref.target);

					require (
						ref.anchor.empty() or std::ranges::find(target, ref.anchor) != target.end(),
						id + " references missing anchor " + ref.target + "#" + ref.anchor
					);
				}
				else if( ref.kind == "repo" )
				{
					static const std::regex url_path(R"([A-Za-z0-9._~/-]+)");

					require(ref.anchor.empty() and std::regex_match(ref.target, url_path),
						id + " invalid repository path: " + ref.target
					);
					auto path = source_path(repo, ref.target, id);

					require(ref.target.ends_with('/') ? fs::is_directory(path) : fs::is_regular_file(path),
						id + " repository link must name a file or end a directory path with '/': " + ref.target
					);
				}
				else if( ref.kind == "api" or ref.kind == "signature" )
				{
					require(ref.anchor.empty(), id + " unexpected fragment on API reference");
					auto &entity = lookup(entities, ref.target, id + " references unknown API");

					if( ref.kind == "signature" )
					{
						require(entity.at("page_id").string() == id,
							id + " contains a signature from another page"
						);
						require(entity.at("anchor").string() == ref.heading,
							id + " has a signature outside its API anchor: " + ref.target
						);
					}
				}
				else
				{
					require(ref.anchor.empty() and input.snippets.contains(ref.target),
						id + " references unknown snippet " + ref.target
					);
				}
			}
		}
	}
};

void transitions_from(const fs::path &previous, const char *filename,
	const char *items, const char *key, const by_id_t &current, const json &transitions)
{
	auto old = read_json(previous / "shared" / filename);
	for(auto &item : old.at(items).array())
	{
		auto &id = string_field(item, key, filename);
		auto &updated = lookup(current, id, std::string(filename) + " removed existing ID");

		for(auto &[locale, entry] : item.at("localizations").object())
		{
			auto &from = string_field(entry, "status", id);
			auto &to = updated.at("localizations").at(locale).at("status").string();

			if( from != to )
			{
				require(transitions.contains(from) and string_set(transitions.at(from), from).contains(to),
					std::string(id).append(".").append(locale).append(" cannot transition from ")
						.append(from).append(" to ").append(to)
				);
			}
		}
	}
}

// A published translation needs review when the source changes without a
// corresponding translation update. Compare normalized UTF-8 and display labels.
[[nodiscard]] bool translation_changed(const json &before, const json &after,
	const fs::path &previous, const fs::path &source, const std::string &label)
{
	return before.at("title").string() != after.at("title").string() or
		   before.at("nav_label").string() != after.at("nav_label").string() or
		   read_file(source_file(previous, before.at("source").string(), label)) !=
			   read_file(source_file(source, after.at("source").string(), label));
}

void compare_pages(const fs::path &previous, const fs::path &source,
	const by_id_t &pages, const std::string &original_locale, const std::string &version)
{
	auto old = read_json(previous / "shared/page-map.json");
	bool same_version = old.at("version").string() == version;
	auto previous_root = resolve_existing(previous);

	for(auto &before : old.at("pages").array())
	{
		auto &id = before.at("id").string();
		auto &after = lookup(pages, id, "removed page");

		auto &old_local = before.at("localizations");
		auto &new_local = after.at("localizations");

		for(auto &[lang, item] : new_local.object())
		{
			if( not old_local.contains(lang) or old_local.at(lang).at("status").string() != "published" )
				continue;

			bool same_url = before.at("slug").string() == after.at("slug").string();
			require(same_url or not same_version,
				id + " changes a published documentation URL: " + before.at("slug").string()
			);
			if( item.at("status").string() != "published" )
				continue;

			// For a renamed route in a new version the publication serves the
			// archived document (and its original fragments) at the old URL.
			if( same_url )
			{
				auto old_page = inspect_page(id, read_file(source_file (
					previous_root, old_local.at(lang).at("source").string(), id
				)));
				auto new_page = inspect_page(id, read_file(source_file (
					source, item.at("source").string(), id
				)));
				for(auto &anchor : old_page.anchors)
				{
					require (
						std::ranges::find(new_page.anchors, anchor) != new_page.anchors.end(),
						std::string(id).append(".").append(lang)
							.append(" removes a published fragment: #").append(anchor)
					);
				}
			}
			if( lang != original_locale and old_local.contains(original_locale) and
				translation_changed(old_local.at(original_locale),
					new_local.at(original_locale), previous_root, source, id
				) )
			{
				require(translation_changed(old_local.at(lang), item, previous_root, source, id),
					std::string(id).append(".").append(lang)
						.append(" needs translation review after a change to ")
						.append(original_locale)
				);
			}
		}
	}
}

void collect_snippets(const fs::path &path, std::map<std::string, std::string> &snippets)
{
	static const std::regex marker(R"(^\s*// docs:(begin|end) ([A-Za-z0-9_.-]+)\s*$)");
	auto contents = read_file(path);

	if( contents.find("// docs:") == std::string::npos )
		return ;

	std::istringstream input(contents);
	std::string active, body;

	int line_number = 0;
	for(std::string line; std::getline(input, line); )
	{
		++line_number;
		if( not line.empty() and line.back() == '\r' )
			line.pop_back();

		std::smatch match {};
		if( not std::regex_match(line, match, marker) )
		{
			if( not active.empty() )
				body.append(line).append(1, '\n');
			continue;
		}
		auto location = path.generic_string() + ":" + std::to_string(line_number);
		auto id = match[2].str();

		if( match[1] == "begin" )
		{
			require(active.empty(),
				std::string(location).append(" nested snippet ")
					.append(id).append(" within ").append(active)
			);
			require(not snippets.contains(id),
				std::string(location).append(" duplicate snippet ID: ").append(id)
			);
			active = id;
			body.clear();
		}
		else
		{
			require(active == id,
				std::string(location).append(" unmatched snippet end ").append(id)
			);
			body.erase(body.find_last_not_of(" \t\r\n") + 1);

			snippets.emplace(id, body + "\n");
			active.clear();
		}
	}
	require(active.empty(),
		path.generic_string() + " unterminated snippet: " + active
	);
}

} // namespace

std::map<std::string, std::string> extract_snippets(const fs::path &repo)
{
	std::map<std::string, std::string> result {};
	for(auto &directory : {repo / "examples", repo / "test"})
	{
		if( not fs::is_directory(directory) )
			continue;

		for(auto &entry : fs::recursive_directory_iterator(directory))
		{
			if( entry.path().extension() == ".cpp" and entry.is_regular_file() )
				collect_snippets(entry.path(), result);
		}
	}
	return result;
}

documentation_contract load_contract
(const fs::path &source, const fs::path &repo, const fs::path &inventory, const fs::path &previous)
{
	auto shared = source / "shared";

	documentation_contract data {
		.locales = manifest(shared, "locales.json"),
		.pages = manifest(shared, "page-map.json"),
		.glossary = manifest(shared, "glossary.json"),
		.api = manifest(shared, "api-manifest.json"),
		.examples = manifest(shared, "examples.json"),
		.schema = manifest(shared, "content-schema.json"),
		.snippets = extract_snippets(repo),
		.declarations = {},
		.repository_root = resolve_existing(repo),
		.repository_links = {}
	};
	contract_validator validator (
		data, resolve_existing(source), data.repository_root
	);
	validator.validate_schema();
	validator.validate_pages(data);
	validator.validate_glossary();

	validator.validate_entities(validator.validate_examples(),
		data.declarations, manifest(inventory, "api-headers.json")
	);
	validator.validate_references();

	if( not previous.empty() )
	{
		auto &transitions = data.schema.at("status_transitions");

		transitions_from(previous,
			"page-map.json", "pages", "id", validator.pages, transitions
		);
		transitions_from(previous,
			"examples.json", "examples", "id", validator.examples, transitions
		);
		transitions_from(previous,
			"api-manifest.json", "entities", "entity_id", validator.entities, transitions
		);
		compare_pages(previous, validator.source,
			validator.pages, data.locales.at("default_locale").string(),
			data.pages.at("version").string()
		);
	}
	return data;
}

} // namespace docs
