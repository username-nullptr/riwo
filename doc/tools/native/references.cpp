// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include <ranges>

#include "contract.h"
#include <riwo/core/cxx/exception.h>
#include <regex>

namespace docs { namespace
{

using key_t = std::pair<std::string, std::string>;

[[nodiscard]] const std::string &field(const json &item, const char *key) {
	return item.at(key).string();
}

struct symbol_family
{
	const json *root = nullptr;
	std::string destination {};
	std::vector<const json*> members {};
};

struct section
{
	std::string anchor {};
	std::string heading {};
	std::string body {};
};

// Keep prose and code together, including manually written declarations.
// A member may appear under any heading, not only under #declarations.
[[nodiscard]] std::vector<section> sections(const std::string &markdown)
{
	static const std::regex heading (
		R"(^#{2,4}[ \t]+.+?[ \t]+\{#([A-Za-z0-9][A-Za-z0-9_.-]*)\}\s*$)"
	);
	std::vector<section> result(1);

	std::istringstream input(markdown);
	bool fenced = false;

	for(std::string line; std::getline(input, line); )
	{
		if( line.ends_with('\r') )
			line.pop_back();

		if( line.starts_with("```") )
			fenced = not fenced;

		std::smatch match {};
		if( not fenced and std::regex_match(line, match, heading) )
		{
			result.push_back ({
				.anchor = match[1].str(),
				.heading = line,
				.body = {}
			});
		}
		else
			result.back().body.append(line).append("\n");
	}
	return result;
}

[[nodiscard]] std::string symbol_slug(const json &entity)
{
	// Use qualified names rather than the first overload's signature for URLs.
	std::string slug;
	for(char c : field(entity, "qualified_name"))
	{
		if( c >= 'A' and c <= 'Z' )
			c += 'a' - 'A';

		if( (c >= 'a' and c <= 'z') or (c >= '0' and c <= '9') )
			slug += c;

		else if( not slug.empty() and slug.back() != '-' )
			slug += '-';
	}
	if( slug.ends_with('-') )
		slug.pop_back();

	return field(entity, "component") + "/symbols/" + slug;
}

struct reference_builder
{
	const documentation_contract &contract;
	std::map<key_t, symbol_family> families {};

	std::map<std::string, symbol_family*> owners {};
	std::map<std::string, const json*> topics {};

	std::map<std::string, const json*> entities {};
	std::map<std::string, std::string> anchors {};

	std::map<std::string, symbol_family*> dedicated {};
	std::map<std::string, std::map<std::string, section>> blocks {};

	std::map<std::string, std::map<std::string, std::string>> bodies {};
	const bool published_only = false;

	reference_builder(const documentation_contract &data, bool published) :
		contract(data), published_only(published)
	{
		for(auto &page : contract.pages.at("pages").array())
			topics.emplace(field(page, "id"), &page);

		for(auto &entity : contract.api.at("entities").array())
		{
			auto &id = field(entity, "entity_id");
			entities.emplace(id, &entity);

			if( not contract.declarations.at(id).top_level )
				continue;

			if( auto &family = families[{field(entity, "module"), field(entity, "qualified_name")}];
				not family.root )
				family.root = &entity;
		}
		for(auto &[id, entity] : entities)
		{
			auto &declaration = contract.declarations.at(id);

			// A friend uses its lexical class. Specializations and nested types
			// share the page of their outermost public owner.
			std::string name = declaration.declared_in.empty() ?
				field(*entity, "qualified_name") : declaration.declared_in;

			if( not declaration.top_level )
				name = name.substr(0, name.find('<'));

			for(;;)
			{
				auto match = families.find({field(*entity, "module"), name});
				if( match != families.end() )
				{
					owners[id] = &match->second;
					break;
				}
				auto end = name.rfind("::");
				if( end == std::string::npos )
					riwo::runtime_error::loc_throw("missing API owner for " + id);
				name.resize(end);
			}
		}
		// A hand-written single-symbol reference keeps its established route.
		// A topic may explicitly identify its main class alongside related aliases.
		for(auto &[id, page] : topics)
		{
			if( not page->contains("entities") )
				continue;

			std::set<symbol_family*> roots {};
			for(auto &item : page->at("entities").array())
				roots.insert(owners.at(item.string()));

			symbol_family *family = nullptr;
			if( page->contains("primary") )
			{
				auto &primary = field(*page, "primary");
				if( not owners.contains(primary) or field(*owners.at(primary)->root, "entity_id") != primary or
					field(*entities.at(primary), "page_id") != id )
				{
					riwo::runtime_error::loc_throw (
						std::string(id).append(" invalid primary API ").append(primary)
					);
				}
				family = owners.at(primary);
			}
			else if( roots.size() == 1 and field(*(*roots.begin())->root, "page_id") == id )
				family = *roots.begin();

			if( family )
			{
				family->destination = id;
				dedicated[id] = family;
			}
		}
		// Preserve source ordering within each section, including overloads.
		for(auto &page : contract.pages.at("pages").array())
		{
			if( not page.contains("entities") )
				continue;

			for(auto &item : page.at("entities").array())
			{
				auto *entity = entities.at(item.string());

				if( auto &family = *owners.at(item.string()); entity != family.root )
					family.members.push_back(entity);
			}
		}
		for(auto &[root, destination, members] : families | std::views::values)
		{
			if( destination.empty() )
				destination = "reference." + field(*root, "entity_id");

			members.insert(members.begin(), root);
			std::set<std::string> used {};

			for(auto *entity : members)
			{
				auto &id = field(*entity, "entity_id");
				auto anchor = field(*entity, "anchor");

				if( not used.insert(anchor).second )
				{
					// An overload may reuse the same anchor in a different topic.
					anchor = id;
					if( not used.insert(anchor).second )
						riwo::runtime_error::loc_throw("duplicate member anchor " + id);
				}
				anchors.emplace(id, anchor);
			}
		}
	}

	[[nodiscard]] bool visible(const json &entity, const std::string &lang) const {
		return not published_only or field(entity.at("localizations").at(lang), "status") == "published";
	}

	void extract(const fs::path &source)
	{
		for(const auto &[id, topic] : topics)
		{
			if( not topic->contains("entities") )
				continue;

			std::map<std::string, std::string> ids {};
			for(auto &item : topic->at("entities").array())
				ids.emplace(field(*entities.at(item.string()), "anchor"), item.string());

			for(auto &lang : topic->at("localizations").object() | std::views::keys)
			{
				if( not visible(*topic, lang) )
					continue;

				std::string &body = bodies[id][lang];
				std::set<std::string> seen {};
				std::string links {};

				for(auto &section : sections(article_body(source, *topic, lang)))
				{
					if( auto found = ids.find(section.anchor); found != ids.end() )
					{
						auto &symbol = found->second;
						auto &family = *owners.at(symbol);

						blocks[lang].emplace(symbol, section);
						if( family.destination != id )
						{
							// Keep old links to topic fragments valid without
							// repeating member lists or declarations there.
							body.append("{{anchor:").append(section.anchor).append("}}\n");

							if( seen.insert(family.destination).second )
								links.append("- {{api:").append(field(*family.root, "entity_id")).append("}}\n");
							continue;
						}
					}
					if( not links.empty() )
					{
						body.append("\n").append(links).append("\n");
						links.clear();
					}
					seen.clear();

					if( not section.heading.empty() )
						body.append(section.heading).append("\n");
					body += section.body;
				}
				if( not links.empty() )
					body.append("\n").append(links).append("\n");
			}
		}
	}

	[[nodiscard]] std::string member_block(const json &entity, const std::string &lang) const
	{
		auto &id = field(entity, "entity_id");
		auto &block = blocks.at(lang).at(id);
		auto start = block.heading.find_first_not_of("# \t");

		return "### " + block.heading.substr(start, block.heading.rfind("{#") - start) +
			   "{#" + anchors.at(id) + "}\n" + block.body + (block.body.ends_with("\n\n") ? "" : "\n");
	}

	[[nodiscard]] std::string reference_body
	(const symbol_family &family, const std::string &lang, const json &labels) const
	{
		auto &root = *family.root;
		auto &id = field(root, "entity_id");

		auto &origin = field(root, "page_id");
		bool custom = origin == family.destination;

		std::string members {};
		std::set<std::string> related {};

		for(auto *item : family.members)
		{
			if( item == &root or not visible(*item, lang) )
				continue;

			auto &topic = field(*item, "page_id");
			if( custom and topic == origin )
				continue;

			members += member_block(*item, lang);
			if( not custom )
				related.insert(topic);
		}
		if( custom )
		{
			std::string topic_body = bodies.at(origin).at(lang);
			if( not members.empty() )
			{
				// Include overloads or fields originally documented in a different topic.
				auto pos = topic_body.find("\n## ", topic_body.find("{#declarations}"));
				topic_body.insert(pos == std::string::npos ? topic_body.size() : pos + 1, "\n" + members);
			}
			return topic_body;
		}
		auto &block = blocks.at(lang).at(id);
		std::string header = "`<" + field(root, "header") + ">`";

		std::string body =
			field(labels, "header") + " " + header + " · CMake `" + field(root, "target") + "`\n\n";

		auto description = block.body;
		if( description.starts_with("\n" + header + "\n\n") )
			description.erase(0, header.size() + 2);

		body.append("## ").append(field(labels, "declaration")).append(" {#")
			.append(block.anchor).append("}\n").append(description);

		if( not body.ends_with("\n\n") )
			body += '\n';

		if( not members.empty() )
		{
			bool function = contract.declarations.at(id).category == "function";

			body.append("## ").append(field(labels, function ? "overloads" : "members"))
				.append(" {#declarations}\n\n").append(members);
		}

		body.append("## ").append(field(labels, "seeAlso")).append(" {#related}\n\n- {{page:")
			.append(origin).append("}}\n");

		for(auto &topic : related)
		{
			if( topic != origin )
				body.append("- {{page:").append(topic).append("}}\n");
		}
		body.append("- {{page:api.index.").append(field(root, "component")).append("}}\n");
		return body;
	}

	[[nodiscard]] json page_for(const json &topic, const symbol_family *family, const json &messages) const
	{
		auto page = topic.object();
		bool generated = family and family->destination != field(topic, "id");

		json::array_t items {};
		if( family )
		{
			page["primary"] = family->root->at("entity_id");
			for(auto *member : family->members)
				items.emplace_back(member->at("entity_id"));

			if( generated )
			{
				page["origin"] = topic.at("id");
				page["id"] = family->destination;
				page["slug"] = symbol_slug(*family->root);
			}
		}
		page["entities"] = std::move(items);

		json::object_t translations {};
		for(auto &[lang, local] : topic.at("localizations").object())
		{
			auto translation = local.object();
			if( generated )
			{
				auto &name = field(*family->root, "qualified_name");

				translation["title"] = name;
				translation["nav_label"] = name.substr(name.find_last_of(':') + 1);
			}
			if( visible(topic, lang) )
			{
				translation["body"] = family ?
					reference_body(*family, lang, messages.at(lang)) :
					bodies.at(field(topic, "id")).at(lang);
			}
			translations.emplace(lang, std::move(translation));
		}
		page["localizations"] = std::move(translations);
		return page;
	}

	void assemble(documentation_contract &output, const json &messages) const
	{
		json::array_t pages {}, records {};
		std::set<std::string> routes {}, ids {};

		auto append = [&](const json &page)
		{
			if( not routes.insert(field(page, "slug")).second or
				not ids.insert(field(page, "id")).second )
			{
				riwo::runtime_error::loc_throw (
					"duplicate API reference path or id: " + field(page, "slug")
				);
			}
			pages.emplace_back(page);
		};
		for(auto &page : contract.pages.at("pages").array())
		{
			auto found = dedicated.find(field(page, "id"));
			if( not page.contains("entities") )
				append(page);
			else
			{
				append(page_for(page, found == dedicated.end() ?
					nullptr : found->second, messages
				));
			}
		}
		for(auto &family : families | std::views::values)
		{
			if( auto &origin = field(*family.root, "page_id"); origin != family.destination )
				append(page_for(*topics.at(origin), &family, messages));
		}
		for(auto &entity : contract.api.at("entities").array())
		{
			auto &id = field(entity, "entity_id");
			auto &family = *owners.at(id);

			auto entry = entity.object();
			entry["page_id"] = family.destination;
			entry["anchor"] = anchors.at(id);

			if( published_only )
			{
				for(auto &lang : entity.at("localizations").object() | std::views::keys)
				{
					if( visible(entity, lang) and not visible(*family.root, lang) )
					{
						riwo::runtime_error::loc_throw(std::string(id)
							.append(" is published without its owning API in ").append(lang)
						);
					}
				}
			}
			records.emplace_back(std::move(entry));
		}
		auto page_map = contract.pages.object();
		auto api = contract.api.object();

		page_map["pages"] = std::move(pages);
		api["entities"] = std::move(records);

		output.pages = std::move(page_map);
		output.api = std::move(api);
	}
};

[[nodiscard]] documentation_contract::index_t make_index(const json &list, const char *key)
{
	documentation_contract::index_t index {};

	auto &rows = list.array();
	index.reserve(rows.size());

	for(std::size_t i=0; i<rows.size(); ++i)
		index.emplace(field(rows[i], key), i);
	return index;
}

[[nodiscard]] const json &find_record
(const json &list, const documentation_contract::index_t &index, const std::string &id)
{
	auto it = index.find(id);
	if( it == index.end() )
		riwo::runtime_error::loc_throw("missing reference: " + id);
	return list.array().at(it->second);
}

} // namespace

const json &documentation_contract::page(const std::string &id) const {
	return find_record(pages.at("pages"), page_index, id);
}

const json &documentation_contract::entity(const std::string &id) const {
	return find_record(api.at("entities"), entity_index, id);
}

const json &documentation_contract::example(const std::string &id) const {
	return find_record(examples.at("examples"), example_index, id);
}

std::string article_body(const fs::path &source, const json &page, const std::string &locale)
{
	auto &local = page.at("localizations").at(locale);
	if( local.contains("body") )
		return local.at("body").string();

	auto &path = field(local, "source");
	return read_file(source / std::u8string(path.begin(), path.end()));
}

void prepare_references(documentation_contract &contract, const fs::path &source, bool published_only)
{
	reference_builder refs(contract, published_only);
	refs.extract(source);
	refs.assemble(contract, read_json(source / "assets/ui.json"));

	// Assembly replaces both arrays and moves declarations to their final pages.
	contract.page_index = make_index(contract.pages.at("pages"), "id");
	contract.entity_index = make_index(contract.api.at("entities"), "entity_id");
	contract.example_index = make_index(contract.examples.at("examples"), "id");
}

} // namespace docs
