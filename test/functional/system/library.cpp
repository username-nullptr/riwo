// SPDX-FileCopyrightText: 2026 Xiaoqiang <username_nullptr@163.com>
// SPDX-License-Identifier: MIT

#include "test.h"

#include <riwo/system/library.h>
#include <riwo/system/temporary.h>
#include <fstream>

namespace
{

std::filesystem::path fixture_path;
using riwo::system::library;
using riwo::system::library_options;

#ifdef RIWO_TEST_UNRESOLVED_SYMBOL
std::filesystem::path unresolved_fixture_path;

void eager_binding()
{
	library_options options;
	options.bind_now = true;
	auto opened = library::open(unresolved_fixture_path, options);
	RIWO_TEST_CHECK(not opened);
	RIWO_TEST_CHECK(opened.error().stage == library::error_stage::load);
	RIWO_TEST_CHECK(opened.error().message.find("riwo_test_deliberately_missing_dependency")
		!= std::string::npos);
}
#endif

void check_initial_state(library &plugin)
{
	RIWO_TEST_CHECK(plugin.file_name().empty());
	RIWO_TEST_CHECK(not plugin.is_loaded());
	auto loaded_path = plugin.loaded_path();
	RIWO_TEST_CHECK(not loaded_path);
	RIWO_TEST_CHECK(loaded_path.error() == std::errc::not_connected);
	auto load_result = plugin.load();
	RIWO_TEST_CHECK(not load_result);
	RIWO_TEST_CHECK(load_result.error() == std::errc::invalid_argument);
	RIWO_TEST_CHECK(plugin.unload());
}

void dynamic_library()
{
	library empty(library::path_t{});
	check_initial_state(empty);

	riwo::system::library missing(fixture_path.string() + ".missing");
	auto missing_result = missing.load();
	RIWO_TEST_CHECK(not missing_result);
	RIWO_TEST_CHECK(missing_result.error() == std::errc::no_such_file_or_directory);

	riwo::system::library plugin(fixture_path);
	RIWO_TEST_CHECK(plugin.load());
	RIWO_TEST_CHECK(plugin.load());
	RIWO_TEST_CHECK(plugin.is_loaded());
	RIWO_TEST_CHECK(plugin.exists("riwo_test_twice"));
	RIWO_TEST_CHECK(not plugin.exists("riwo_test_missing"));
	auto twice = plugin.interface<int(int)>("riwo_test_{}", "twice");
	RIWO_TEST_CHECK(twice);
	RIWO_TEST_CHECK_EQ((*twice)(21), 42);

	riwo::system::library moved(std::move(plugin));
	RIWO_TEST_CHECK(moved.file_name() == fixture_path);
	RIWO_TEST_CHECK(moved.is_loaded());
	check_initial_state(plugin);
	RIWO_TEST_CHECK(moved.unload());
	RIWO_TEST_CHECK(moved.is_loaded());

	plugin = library(fixture_path);
	RIWO_TEST_CHECK(plugin.load());
	RIWO_TEST_CHECK(plugin.load());
	plugin = std::move(moved);
	RIWO_TEST_CHECK(plugin.file_name() == fixture_path);
	RIWO_TEST_CHECK(plugin.exists("riwo_test_twice"));
	check_initial_state(moved);

	auto &same_plugin = plugin;
	plugin = std::move(same_plugin);
	RIWO_TEST_CHECK(plugin.is_loaded());
	RIWO_TEST_CHECK(plugin.unload());
	RIWO_TEST_CHECK(not plugin.is_loaded());
	RIWO_TEST_CHECK(plugin.unload());

	plugin = std::move(empty);
	check_initial_state(plugin);
	check_initial_state(empty);
}

void resolve_library()
{
	library_options options;
	const auto missing_directory = fixture_path / "missing";
	options.search_dirs = {missing_directory};
	auto absent = library::resolve(fixture_path.filename(), options);
	RIWO_TEST_CHECK(not absent);
	RIWO_TEST_CHECK(not absent.error().attempted_paths.empty());
	RIWO_TEST_CHECK(absent.error().attempted_paths.front().parent_path() == missing_directory);

	options.search_dirs.push_back(fixture_path.parent_path());
	auto resolved = library::resolve(fixture_path.stem(), options);
	RIWO_TEST_CHECK(resolved);
	RIWO_TEST_CHECK(*resolved == fixture_path);

	options.exact_path = true;
	auto missing_path = fixture_path.parent_path() / fixture_path.stem();
	auto missing = library::open(missing_path, options);
	RIWO_TEST_CHECK(not missing);
	RIWO_TEST_CHECK(missing.error().stage == library::error_stage::resolve);
	RIWO_TEST_CHECK(missing.error().code == std::errc::no_such_file_or_directory);
	RIWO_TEST_CHECK(missing.error().attempted_paths == std::vector {missing_path});
	RIWO_TEST_CHECK(not missing.error().message.empty());

	options.bind_now = true;
#ifdef _WIN32
	options.search = riwo::system::lib_dependency_search::library_and_system;
#endif
	auto opened = library::open(fixture_path, options);
	RIWO_TEST_CHECK(opened);
	RIWO_TEST_CHECK(opened->is_loaded());
#if defined(_WIN32) || (defined(__linux__) && !defined(__ANDROID__))
	auto loaded = opened->loaded_path();
	RIWO_TEST_CHECK(loaded);
	RIWO_TEST_CHECK(std::filesystem::equivalent(*loaded, fixture_path));
#endif
	RIWO_TEST_CHECK(opened->unload());
	RIWO_TEST_CHECK(not opened->loaded_path());
}

void load_diagnostics()
{
	auto temp = riwo::system::temp_file::create();
	RIWO_TEST_CHECK(temp);
	std::ofstream output(temp->path());
	output << "This file is not a dynamic library.\n";
	output.close();
	RIWO_TEST_CHECK(output.good());

	auto invalid = library::open(temp->path());
	RIWO_TEST_CHECK(not invalid);
	const auto &error = invalid.error();
	RIWO_TEST_CHECK(error.stage == library::error_stage::load);
	RIWO_TEST_CHECK(error.code);
	RIWO_TEST_CHECK(error.attempted_paths == std::vector {temp->path()});
	RIWO_TEST_CHECK(not error.message.empty());

	const auto saved_message = error.message;
	auto missing = library::open(fixture_path / "missing");
	RIWO_TEST_CHECK(not missing);
	RIWO_TEST_CHECK(error.message == saved_message);
#if defined(__unix__) || defined(__APPLE__)
	RIWO_TEST_CHECK(error.message.find(temp->path().filename().string()) != std::string::npos);
#endif
}

void bound_function()
{
	std::function<int(int)> retained;
	{
		auto opened = library::open(fixture_path);
		RIWO_TEST_CHECK(opened);
		const std::string_view name = "riwo_test_twice.extra";
		auto function = opened->bind<int(int)>(name.substr(0, name.find('.')));
		RIWO_TEST_CHECK(function);
		RIWO_TEST_CHECK(not opened->bind<int(int)>("riwo_test_missing"));
		retained = *function;
		RIWO_TEST_CHECK(opened->unload());
		RIWO_TEST_CHECK(not opened->is_loaded());
		RIWO_TEST_CHECK(not opened->bind<int(int)>("riwo_test_twice"));
		RIWO_TEST_CHECK_EQ(retained(11), 22);
	}
	RIWO_TEST_CHECK_EQ(retained(21), 42);
}

void plugin_object()
{
	using factory_t = void*(int*);
	int state = 0;
	std::shared_ptr<void> object;
	{
		auto opened = library::open(fixture_path);
		RIWO_TEST_CHECK(opened);
		RIWO_TEST_CHECK(not opened->create<factory_t>("riwo_test_create", "missing", &state));
		RIWO_TEST_CHECK(not opened->create<factory_t>("riwo_test_create", "riwo_test_destroy", nullptr));
		RIWO_TEST_CHECK_EQ(state, 0);
		object = opened->create<factory_t>("riwo_test_create", "riwo_test_destroy", &state);
		RIWO_TEST_CHECK(object);
		RIWO_TEST_CHECK_EQ(state, 1);
	}
	std::weak_ptr<void> weak = object;
	object.reset();
	RIWO_TEST_CHECK(weak.expired());
	RIWO_TEST_CHECK_EQ(state, 2);
}

} //namespace

int main(int argc, const char *const argv[])
{
	if( argc < 2 )
		return 2;
	fixture_path = std::filesystem::absolute(argv[1]);
	int fixture_count = 1;
#ifdef RIWO_TEST_UNRESOLVED_SYMBOL
	if( argc < 3 )
		return 2;
	unresolved_fixture_path = std::filesystem::absolute(argv[2]);
	++fixture_count;
#endif
	// Treat the last fixture path as argv[0] so the shared parser sees the test options.
	return riwo::test::run(argc - fixture_count, argv + fixture_count, {
		{"dynamic library", dynamic_library},
		{"resolve dynamic library", resolve_library},
		{"load diagnostics", load_diagnostics},
#ifdef RIWO_TEST_UNRESOLVED_SYMBOL
		{"eager binding", eager_binding},
#endif
		{"bound function", bound_function},
		{"plugin object", plugin_object},
	});
}
