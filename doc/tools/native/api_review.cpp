// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "api_review.h"

#include <algorithm>
#include <array>
#include <ranges>
#include <sstream>

#include "declarations.h"
#include <riwo/core/cxx/exception.h>
#include <string>

namespace docs { namespace
{

void require
(bool condition, const std::string &message, const std::source_location &loc = std::source_location::current())
{
	if( not condition )
		riwo::runtime_error::loc_throw("API review: " + message, loc);
}

[[nodiscard]] std::string qualified_name(const json &row)
{
	const auto &name = row.at("name").string();
	return row.contains("scope") ? row.at("scope").string() + "::" + name : name;
}

[[nodiscard]] std::string describe_candidate(const std::string &path, const json &row) {
	return path + ": " + qualified_name(row) + " [" + row.at("signature").string() + "]";
}

} //namespace

api_review::api_review(const fs::path &source, const json &headers, bool check_coverage) :
	m_policy(read_json(source / "shared/api-review.json")),
	m_manifest(read_json(source / "shared/api-manifest.json")),
	m_check_coverage(check_coverage)
{
	require(m_policy.at("contract_version").integer() == 1,
		"unsupported policy version"
	);
	auto page_map = read_json(source / "shared/page-map.json");
	std::map<std::string, std::string> page_modules {};

	for(auto &page : page_map.at("pages").array())
		page_modules.emplace(page.at("id").string(), page.at("module").string());

	std::map<std::string, std::string> group_modules {};
	for(auto &item : m_policy.at("groups").array())
	{
		auto &id = item.at("id").string();
		auto &module = item.at("module").string();
		auto page = page_modules.find(item.at("page_id").string());

		require(page != page_modules.end() and page->second == module,
			"invalid workflow page for " + id
		);
		require(not item.at("reason").string().empty(),
			"missing review reason for " + id
		);
		require(group_modules.emplace(id, module).second,
			"duplicate group " + id
		);
	}
	std::map<std::string, std::string> public_headers {};
	for(auto &header : headers.at("headers").array())
	{
		if( header.at("classification").string() == "internal" )
			continue;

		auto &path = header.at("path").string();
		require(m_policy.at("headers").contains(path), "assign a review group to " + path);

		auto &id = group(path);
		auto &component = header.at("component").string();

		public_headers.emplace(path, component);
		auto module = page_modules.find (
			component.empty() ? "getting-started.package-discovery" : "module." + component
		);
		require(group_modules.contains(id) and module != page_modules.end() and
			group_modules.at(id) == module->second, "invalid review group for " + path
		);
	}
	for(auto &path: m_policy.at("headers").object() | std::views::keys)
		require(public_headers.contains(path), "stale header " + path);

	for(auto &item : m_policy.at("compatibility_aliases").array())
	{
		auto key = std::make_pair(item.at("header").string(), item.at("name").string());

		require(public_headers.contains(key.first) and not item.at("reason").string().empty(),
			"invalid compatibility alias " + key.second
		);
		require(m_aliases.emplace(key, &item).second,
			"duplicate compatibility alias " + key.second
		);
	}
	for(auto &item : m_manifest.at("entities").array())
	{
		m_entities_by_header[item.at("header").string()].push_back(&item);
		auto &id = item.at("entity_id").string();
		require(m_entities_by_id.emplace(id, &item).second, "duplicate entity " + id);
	}
	if( check_coverage )
		load_dispositions(source / "shared/api-dispositions", public_headers);
}

const std::string &api_review::group(const std::string &path) const
{
	return m_policy.at("headers").at(path).string();
}

void api_review::classify(const json &header, json::array_t &rows)
{
	auto &path = header.at("path").string();
	auto entities = m_entities_by_header.find(path);
	if( entities != m_entities_by_header.end() )
	{
		for(auto *entity : entities->second)
		{
			auto &id = entity->at("entity_id").string();
			auto index = declarations::find(rows, entity->at("qualified_name").string(),
				entity->at("kind").string(), entity->at("signature").string()
			);
			require(index != std::string::npos,
				std::string(id).append(" declaration does not match ").append(path)
			);
			auto row = rows[index].object();

			require(row.emplace("entity_id", id).second,
				"duplicate declaration for " + id
			);
			rows[index] = json(std::move(row));
		}
	}
	for(auto &candidate : rows)
	{
		auto name = qualified_name(candidate);
		auto key = std::make_pair(path, name);
		auto it = m_aliases.find(key);

		if( it == m_aliases.end() )
			continue;

		require(candidate.at("signature").string() == it->second->at("signature").string(),
			"compatibility alias changed: " + name
		);
		auto row = candidate.object();
		row.emplace("classification", "compatibility-alias");

		candidate = json(std::move(row));
		m_matched_aliases.insert(key);
	}
	if( m_check_coverage )
	{
		auto &component = header.at("component").string();
		check_dispositions(path, rows, m_coverage[component]);
	}
}

api_review::candidate_key_t api_review::candidate_key(const json &row)
{
	std::vector<std::string> conditions {};
	if( row.contains("conditions") )
	{
		for(auto &condition : row.at("conditions").array())
			conditions.push_back(condition.string());
	}
	return {
		row.at("kind").string(), row.contains("scope") ? row.at("scope").string() : "",
		row.at("name").string(), row.at("signature").string(), std::move(conditions)
	};
}

void api_review::load_dispositions
(const fs::path &directory, const std::map<std::string, std::string> &public_headers)
{
	std::set<std::string> files {};
	if( m_policy.contains("disposition_batches") )
	{
		for(auto &entry : m_policy.at("disposition_batches").array())
		{
			auto &file = entry.string();
			require(file.find_first_of("/\\:") == std::string::npos and file.ends_with(".json"),
				"invalid disposition batch filename " + file
			);
			require(files.insert(file).second,
				"duplicate disposition batch " + file
			);
			require(fs::is_regular_file(directory / file),
				"missing disposition batch " + file
			);
			auto batch = read_json(directory / file);
			require(batch.at("contract_version").integer() == 1, "unsupported disposition batch version in " + file);

			auto count = batch.at("candidate_count").integer();
			require(count >= 0, "negative disposition candidate count in " + file);

			auto index = m_batches.size();
			m_batches.push_back({file, static_cast<std::size_t>(count)});

			auto &component = batch.at("component").string();
			auto &headers = batch.at("reviewed_headers").array();
			require(not headers.empty(), "no reviewed headers in " + file);

			for(auto &header : headers)
			{
				auto &path = header.string();
				auto installed = public_headers.find(path);

				require(installed != public_headers.end() and installed->second == component,
					std::string("invalid reviewed header ").append(path).append(" in ").append(file)
				);
				require (
					m_reviewed_headers.emplace (
						path, reviewed_header{.batch = index, .decisions = {}}
					).second,
					"duplicate reviewed header " + path
				);
			}
			for(auto &row : batch.at("dispositions").array())
			{
				auto &path = row.at("header").string();
				auto header = m_reviewed_headers.find(path);

				require(header != m_reviewed_headers.end() and header->second.batch == index,
					std::string("disposition outside reviewed headers in ").append(file).append(": ").append(path)
				);
				require (
					header->second.decisions.emplace(candidate_key(row), decision{.record = row}).second,
					"duplicate disposition for " + describe_candidate(path, row)
				);
			}
		}
	}
	if( fs::is_directory(directory) )
	{
		for(auto &item : fs::directory_iterator(directory))
		{
			if( item.path().extension() == ".json" )
			{
				require(files.contains(item.path().filename().string()),
					"unregistered disposition batch " + item.path().filename().string()
				);
			}
		}
	}
}

void api_review::check_dispositions
(const std::string &path, const json::array_t &rows, component_coverage &coverage)
{
	if( not rows.empty() )
		++coverage.headers;
	coverage.candidates += rows.size();

	auto header = m_reviewed_headers.find(path);
	auto has_entry = [](const json &row) {
		return row.contains("entity_id") or row.contains("classification");
	};
	if( header == m_reviewed_headers.end() )
	{
		if( not rows.empty() )
			++m_pending_headers;

		m_pending_candidates += rows.size();
		coverage.pending += rows.size();

		m_pending_without_entry += std::ranges::count_if(rows, [&has_entry](const json &row) {
			return not has_entry(row);
		});
		return ;
	}
	m_batches[header->second.batch].counted += rows.size();
	auto &decisions = header->second.decisions;

	for(auto &row : rows)
	{
		auto it = decisions.find(candidate_key(row));
		if( it == decisions.end() )
		{
			require(has_entry(row),
				"missing disposition for " + describe_candidate(path, row)
			);
			if( row.contains("entity_id") )
				++coverage.indexed;
			else
				++coverage.aliases;
			continue;
		}
		auto &[record, matched] = it->second;
		matched = true;

		auto &kind = record.at("disposition").string();
		auto label = describe_candidate(path, row);

		if( kind == "indexed" )
		{
			require (
				row.contains("entity_id") and row.at("entity_id").string() == record.at("entity_id").string(),
				"indexed disposition does not match the manifest for " + label
			);
			++coverage.indexed;
			continue;
		}
		require(not row.contains("entity_id"),
			"disposition conflicts with indexed declaration for " + label
		);
		require (
			record.contains("reason") and
			record.at("reason").string().find_first_not_of(" \t\n\r") != std::string::npos,
			"missing disposition reason for " + label
		);
		if( kind == "documented-under" )
		{
			require(m_entities_by_id.contains(record.at("parent_entity_id").string()),
				"unknown parent entity for " + label
			);
			++coverage.documented_under;
		}
		else if( kind == "compatibility-alias" )
		{
			require(row.contains("classification") and row.at("classification").string() == kind,
				"compatibility alias is missing from the policy for " + label
			);
			++coverage.aliases;
		}
		else
		{
			require(kind == "excluded",
				std::string("unknown disposition ").append(kind).append(" for ").append(label)
			);
			require(not row.contains("classification"),
				"exclusion conflicts with compatibility-alias policy for " + label
			);
			++coverage.excluded;
		}
	}
	for(auto &disposition : decisions | std::views::values)
	{
		require(disposition.matched,
			"stale disposition for " + describe_candidate(path, disposition.record)
		);
	}
}

void api_review::verify(bool require_complete) const
{
	for(auto &key : m_aliases | std::views::keys)
	{
		require(m_matched_aliases.contains(key),
			"missing compatibility alias " + key.second
		);
	}
	for(auto &[file, expected, counted] : m_batches)
	{
		require(expected == counted, "candidate count mismatch in " + file +
			": expected " + std::to_string(expected) + ", found " + std::to_string(counted)
		);
	}
	require(not require_complete or m_pending_headers == 0,
		"complete coverage required. " + coverage_summary()
	);
}

std::string api_review::coverage_summary() const
{
	std::size_t reviewed_candidates = 0;
	for(auto &batch : m_batches)
		reviewed_candidates += batch.counted;

	return "Reviewed " + std::to_string(m_reviewed_headers.size()) + " API headers (" +
		   std::to_string(reviewed_candidates) + " declaration records). Pending review: " +
		   std::to_string(m_pending_headers) + " headers with declarations (" +
		   std::to_string(m_pending_candidates) + " records, including " + std::to_string(m_pending_without_entry) +
		   " without indexed entries or compatibility-alias policy).";
}

std::string api_review::coverage_report(const documentation_contract &contract) const
{
	// Count destinations after reference grouping so overloads and members share a page.
	std::map<std::string, std::set<std::string>> pages;
	for(auto &entity : contract.api.at("entities").array())
		pages[entity.at("component").string()].insert(entity.at("page_id").string());

	std::ostringstream report;
	report << "# Riwo " << contract.pages.at("version").string() << " API coverage\n\n"
		<< coverage_summary() << "\n\n"
		<< "| Component | Headers with declarations | Candidates | Indexed | Documented under another entry "
		   "| Alias only | Excluded | Pending | API pages |\n"
		<< "| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |\n";

	std::array<std::size_t, 8> totals {};
	for(auto &[component, counts] : m_coverage)
	{
		if( component.empty() and counts.candidates == 0 )
			continue;
		std::array row {counts.headers, counts.candidates, counts.indexed, counts.documented_under,
			counts.aliases, counts.excluded, counts.pending, pages[component].size()};
		report << "| " << (component.empty() ? "package" : component);
		for(std::size_t i = 0; i < row.size(); ++i)
		{
			report << " | " << row[i];
			totals[i] += row[i];
		}
		report << " |\n";
	}
	report << "| Total";
	for(auto count : totals)
		report << " | " << count;
	auto &all_pages = contract.pages.at("pages").array();
	auto generated = std::ranges::count_if(all_pages, [](const json &page) {
		return page.contains("origin");
	});
	report << " |\n\n" << all_pages.size() << " pages per language ("
		<< all_pages.size() - generated << " source topics and " << generated
		<< " generated references).\n";
	return report.str();
}

} // namespace docs
