// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "browse_site.h"
#include "markdown.h"
#include "browse.h"
#include "check.h"

#include <riwo/core/cxx/exception.h>
#include <riwo/core/string_tools.h>
#include <string>

namespace docs { namespace
{

using pages_t = std::vector<const json*>;

[[nodiscard]] const std::string &field(const json &record, const char *key) {
	return record.at(key).string();
}

[[nodiscard]] std::string label(const json &labels, const std::string &key) {
	return labels.contains(key) ? labels.at(key).string() : key;
}

[[nodiscard]] std::string link(const std::string &title, const std::string &from, const std::string &to)
{
	std::string escaped {};
	for(char ch : title)
	{
		if( ch == '[' or ch == ']' or ch == '\\' )
			escaped += '\\';
		escaped += ch;
	}
	return "[" + escaped + "](" + relative_url(from, to) + ")";
}

struct browse_section
{
	std::string title {};
	pages_t pages {};
	std::vector<browse_section> children {};

	// Keep the page map order within each section, including the ordering
	// of sibling topics by their first page.
	void insert(const json &page)
	{
		auto *section = this;
		for(auto &item : page.at("navigation").array())
		{
			auto &name = item.string();
			auto &child_sections = section->children;

			auto child = std::ranges::find_if(child_sections,
				[&](const browse_section &candidate) {
					return candidate.title == name;
				});

			if( child == child_sections.end() )
			{
				child = child_sections.insert(child, browse_section {
					.title = name, .pages = {}, .children = {}
				});
			}
			section = &*child;
		}
		section->pages.push_back(&page);
	}

	void append(std::string &body, const std::string &locale, const json &labels, size_t level) const
	{
		bool single_topic = level > 2 and children.empty() and pages.size() == 1;

		if( not title.empty() and not single_topic )
		{
			body.append(std::min(level, size_t{6}), '#')
				.append(" ").append(label(labels, title)).append("\n\n");
		}
		for(auto *page : pages)
		{
			auto &local = page->at("localizations").at(locale);
			body += "- ";

			if( single_topic )
				body.append(label(labels, title)).append(" · ");

			body.append(link(field(local, "title"), locale + "/README.md",
				locale + "/" + field(*page, "slug") + ".md")
			).append("\n");
		}
		if( not pages.empty() )
			body += '\n';

		for(auto &child : children)
			child.append(body, locale, labels, level + 1);
	}
};

[[nodiscard]] std::string language_links(const pages_t &locales, const std::string &language, const std::string &path)
{
	std::string links {};
	for(auto *locale : locales)
	{
		auto &id = field(*locale, "id");
		if( id == language )
			continue;

		if( not links.empty() )
			links += " · ";

		links += link(field(*locale, "label"),
			std::string(language).append("/").append(path),
			std::string(id).append("/").append(path)
		);
	}
	return links;
}

[[nodiscard]] std::string home_page(const browse_section &contents,
	const pages_t &pages, const pages_t &locales, const std::string &language, const json &labels)
{
	std::string body = std::string(g_browse_file_header) + "# Riwo " + field(labels, "docs") + "\n\n";
	auto languages = language_links(locales, language, "README.md");

	if( not languages.empty() )
		body.append(languages).append("\n\n");
	body.append(field(labels, "landingIntro")).append("\n\n");

	struct shortcut_entry
	{
		const char *id;
		const char *caption;
	};
	constexpr shortcut_entry entries[] = {
		{.id = "getting-started.introduction", .caption = "getStarted"},
		{.id = "examples.catalog", .caption = "Examples"},
		{.id = "api.index", .caption = "API Reference"}
	};
	std::string shortcuts {};
	for(auto &entry : entries)
	{
		auto page_it = std::find_if(pages.begin(), pages.end(),
			[&](const json *page) {
				return field(*page, "id") == entry.id;
			}
		);
		if( page_it == pages.end() )
			continue;

		if( not shortcuts.empty() )
			shortcuts += " · ";

		shortcuts += link(label(labels, entry.caption), language + "/README.md",
			language + "/" + field(**page_it, "slug") + ".md"
		);
	}
	if( not shortcuts.empty() )
		body.append(shortcuts).append("\n\n");

	contents.append(body, language, labels, 1);
	return body;
}

} // namespace

std::map<std::string, std::string> browse_files
(const documentation_contract &contract, const fs::path &source, const fs::path &output)
{
	auto messages = read_json(source / "assets/ui.json");
	pages_t locales {}, pages {};

	for(auto &locale : contract.locales.at("locales").array())
	{
		if( locale.at("enabled").boolean() )
			locales.emplace_back(&locale);
	}
	for(auto &page : contract.pages.at("pages").array())
		pages.emplace_back(&page);

	std::ranges::stable_sort(pages, [](const json *a, const json *b) {
		return a->at("order").integer() < b->at("order").integer();
	});
	browse_section contents {};
	for(auto *page : pages)
	{
		if( not page->contains("origin") )
			contents.insert(*page);
	}
	std::map<std::string, std::string> files {};
	std::set<std::string> portable_paths {};

	auto add = [&](const std::string &path, std::string body)
	{
		// Page slugs and locale IDs are ASCII. Reject case-only collisions
		// even on a case-sensitive build host so every checkout is usable.
		if( not portable_paths.insert(riwo::strtls::to_lower(path)).second )
			riwo::runtime_error::loc_throw("repository documentation path collision: " + path);

		while( body.ends_with("\n\n") )
			body.pop_back();

		if( not body.ends_with('\n') )
			body += '\n';

		files.emplace(path, std::move(body));
	};
	for(auto *locale : locales)
	{
		auto &lang = field(*locale, "id");
		auto &labels = messages.at(messages.contains(lang) ? lang : "en");
		auto home = lang + "/README.md";

		add(home, home_page(contents, pages, locales, lang, labels));
		for(auto *page : pages)
		{
			auto &local = page->at("localizations").at(lang);
			std::string path = field(*page, "slug") + ".md";

			std::string route = lang;
			route.append("/").append(path);

			std::string body = std::string(g_browse_file_header) + "# " + field(local, "title") + "\n\n";
			body += link(field(labels, "home"), route, home);

			if( page->contains("origin") )
			{
				auto &topic = contract.page(field(*page, "origin"));
				body.append(" · ").append (
					link(field(topic.at("localizations").at(lang), "nav_label"),
						route, lang + "/" + field(topic, "slug") + ".md"
					)
				);
			}
			auto languages = language_links(locales, lang, path);
			if( not languages.empty() )
				body.append(" · ").append(languages);

			auto &status = field(local, "status");
			body.append("\n\nRiwo ").append(field(*page, "version"));

			if( status != "published" )
				body.append(" · ").append(label(labels, status));

			body += "\n\n";
			body += render_browse_markdown (
				contract.article_body(*page, lang), contract, lang, *page, labels, output
			);
			add(route, std::move(body));
		}
	}
	check_markdown_links(files, contract.repository_root, output);
	return files;
}

} // namespace docs
