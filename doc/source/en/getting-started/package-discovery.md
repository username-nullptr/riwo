An installed Riwo package exports CMake targets for the components that were built. This page creates a small application that asks CMake to find [Core](../modules/core-index.md) and links the imported `Riwo::core` target.

## Overview <a name="overview"></a>

Riwo installs `RiwoConfig.cmake`, its version file, and `RiwoTargets.cmake` under the CMake package directory in the install prefix. Set `CMAKE_PREFIX_PATH` to that prefix when configuring a consumer, or set `Riwo_DIR` directly to the directory containing `RiwoConfig.cmake`.

The package exposes lowercase component names and namespaced imported targets, such as `core` and `Riwo::core`. A component is available only when that library was enabled in the Riwo build. Follow the links in the [module overview](introduction.md#overview) for component names and dependencies.

## Create a consumer project <a name="behavior"></a>

Create a directory with these two files. Replace `/absolute/path/to/riwo-install` with the prefix passed to `cmake --install`.

`CMakeLists.txt`:

```cmake
cmake_minimum_required(VERSION 3.23)
project(riwo_consumer LANGUAGES CXX)

find_package(Riwo CONFIG REQUIRED COMPONENTS core)

add_executable(consumer main.cpp)
target_link_libraries(consumer PRIVATE Riwo::core)
```

`main.cpp`:

```cpp
#include <riwo/core/execution.h>
#include <iostream>

int main()
{
	riwo::post([] {
		std::cout << "Riwo Core is running\n";
		riwo::exit();
	});
	return riwo::exec();
}
```

Configure and build the consumer from its project directory:

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH=/absolute/path/to/riwo-install -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
```

`Riwo::core` supplies the include directories, transitive [Core](../modules/core-index.md) dependencies, and C++20 compile feature. Do not add repository include paths or manually link Asio for this installed-package workflow.

## Verify and troubleshoot <a name="related"></a>

Run the generated `consumer` executable. It prints `Riwo Core is running` and exits after `riwo::exit()` stops the event loop. On Windows, use the `.exe` name and make sure the installed Riwo runtime libraries can be found when launching a shared build. An installed shared Riwo package places its module libraries together, and the package sets a loader-relative search path on Unix shared libraries.

If CMake cannot find Riwo, check that `CMAKE_PREFIX_PATH` names the install prefix rather than the `include` directory, or set `Riwo_DIR` to the exact package directory. If CMake reports a missing component, rebuild and install Riwo with its `RIWO_BUILD_<COMPONENT>=ON` option. See the [build guide](build-install.md), [CMake options](../cmake/options-reference.md), and [Core API page](../core/execution-api.md).
