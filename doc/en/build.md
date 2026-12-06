# Build and integrate

[User guide](README.md) · [简体中文](../zh_CN/build.md)

## Check the tools and build one program

Riwo is a modular C++20 library. Install CMake 3.15+ and a compatible C++20 toolchain. The build checks GCC 13+, Clang 17+, or MSVC 19.30+ when using those compilers. Open a terminal where your compiler is available and change to the repository root, next to Riwo's `CMakeLists.txt`.

~~~mermaid
flowchart TB
    Source["Repository source"] --> Configure["cmake -S . -B build"]
    Configure --> Build["cmake --build selects an example"]
    Build --> Run["Run the program in output/examples"]
~~~

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON
cmake --build build --config Release --target riwo.example.core.execution
./build/output/examples/core/execution
~~~

The example prints dispatch and post messages, a delayed callback, and periodic ticks, then exits. CMake configuration decides which targets exist. The build command compiles the target and its dependencies. Reconfigure the same build directory when enabling another module. [Execution example](../../examples/core/execution.cpp)

### Locate the executable on your generator

| Generator | Example path | Build configuration |
| --- | --- | --- |
| Ninja or Makefiles with one configuration | `build/output/examples/core/execution` (add `.exe` on Windows) | `CMAKE_BUILD_TYPE` at configure time |
| Visual Studio and other multi-config generators | `build/output/examples/core/Release/execution.exe` on Windows | `--config Release` at build or install time |

For Visual Studio, run from PowerShell at the repository root. In a shared build the first line adds the directory containing the Riwo DLLs.

~~~powershell
$env:Path = "$(Resolve-Path build/output/bin/Release);$env:Path"
.\build\output\examples\core\Release\execution.exe
~~~

For a single-config Windows shared build, use `build/output/bin` and drop `Release` from the example path. In a static build the executable can be run directly with its required runtime libraries available.

## Enable the module you want to try

Core, Coroutines, System, and Crypto are built by default. HTTP, WebSocket, Msgbus, and Toolkit are opt-in. This single-config profile enables all eight modules and uses HTTP/1 for the local tutorials. Run it from a POSIX-style shell. On PowerShell, put the arguments on one line.

~~~sh
cmake -S . -B build \
  -DCMAKE_BUILD_TYPE=Release \
  -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON \
  -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF \
  -DRIWO_BUILD_WEBSOCKET=ON -DRIWO_BUILD_MSGBUS=ON \
  -DRIWO_BUILD_TOOLKIT=ON
~~~

WebSocket requires HTTP, and HTTP requires System and Crypto. Set the switches before generating the target. You can enable only the modules you need. TLS, compression, and HTTP/2 have additional capability switches described in the [advanced build guide](advanced/build.md). [Module and header map](architecture.md)

## Build your own program from source

Use a separate application directory. Place the Riwo checkout at `vendor/riwo`, and create the following `main.cpp` and `CMakeLists.txt` next to `vendor`.

~~~cpp
#include <riwo/core/execution.h>
#include <iostream>

int main()
{
    riwo::post([] {
        std::cout << "Riwo is running\n";
        riwo::exit();
    });
    return riwo::exec();
}
~~~

~~~cmake
cmake_minimum_required(VERSION 3.15)
project(hello_riwo LANGUAGES C CXX)

set(BUILD_TESTING OFF CACHE BOOL "Build dependency tests")
add_subdirectory(vendor/riwo)

add_executable(hello_riwo main.cpp)
target_link_libraries(hello_riwo PRIVATE Riwo::core)
~~~

Set optional Riwo options before `add_subdirectory`. Link each target your program directly uses. CMake supplies the module's include directories and compile capabilities, including generated headers. Configure your application from its root with `cmake -S . -B build`, build with `cmake --build build --config Release`, and run `hello_riwo` from the generator's output directory. A successful run prints `Riwo is running`.

## Build against an installation

Build all configured Riwo targets, then install into a directory you own:

~~~sh
cmake --build build --config Release --parallel
cmake --install build --config Release --prefix ./riwo-install
~~~

In the application's CMake file, replace the source-tree `set(BUILD_TESTING ...)` and `add_subdirectory` lines with:

~~~cmake
find_package(Riwo 2.0 CONFIG REQUIRED COMPONENTS core)
~~~

Configure the consumer with `-DCMAKE_PREFIX_PATH=/path/to/riwo-install`. Request optional modules in `COMPONENTS` and link their `Riwo::<module>` targets. Use the same compiler architecture and configuration for Riwo and the consumer.

| If you see | Check |
| --- | --- |
| Unknown example target | The build directory has `RIWO_BUILD_EXAMPLES=ON` and the module is enabled. |
| CMake cannot find Riwo | `CMAKE_PREFIX_PATH` points to the install prefix, and the prefix contains the installed package files. |
| Headers compile but linking fails | The application links the matching `Riwo::` targets from one build or installation. |
| Windows reports a missing DLL | The configured Riwo binaries and their runtime dependencies are on the executable's DLL search path. |

[Execution and completion](io-model.md) · [Complete example catalogue](../../examples/README.md)
