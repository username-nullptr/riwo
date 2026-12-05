# SPDX-FileCopyrightText: 2024-2026 Xiaoqiang <username_nullptr@163.com>
# SPDX-License-Identifier: MIT

# GCC 16 can report a false positive from libstdc++ shared_ptr construction at
# -O2. Keep the suppression scoped to the module registry translation unit.
set_property(SOURCE modules.cpp APPEND PROPERTY COMPILE_OPTIONS
	"$<$<CXX_COMPILER_ID:GNU>:-Wno-array-bounds>"
)

set(target_name riwo.utils)
add_project(${target_name} riwo.coro riwo.system)

target_link_libraries(${target_name} PUBLIC riwo.spdlog)
target_compile_definitions(${target_name} PRIVATE RIWO_UTILS_SHARED)

# GCC's LTO optimiser diagnoses spdlog's scoped_padder destructor as a
# possible oversized string resize even though the third-party code guards the
# negative padding path.  Keep that one provider implementation out of LTO so
# Riwo sources retain the full warning set instead of globally disabling
# -Wstringop-overflow.
if (RIWO_ENABLE_LTO AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
	set_source_files_properties(detail/spdlog.cpp PROPERTIES
		COMPILE_OPTIONS -fno-lto
	)
endif ()

# Keep a single spdlog implementation in riwo.utils instead of instantiating its
# header-only implementation in logger.cpp.  Shared builds export the spdlog
# symbols from the utils library; static builds resolve them from the archive.
if (NOT RIWO_BUILD_STATIC)
	target_compile_definitions(${target_name} PRIVATE spdlog_EXPORTS)
endif ()

install(FILES ../utils.h
	DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/riwo
)
install(DIRECTORY ./
	DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/riwo/utils
	FILES_MATCHING PATTERN "*.h" PATTERN "*.hpp" PATTERN "*.ipp"
)
