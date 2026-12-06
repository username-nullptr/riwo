# Riwo

Riwo (རི་བོ་) is a modular C++20 library built on Asio. V2 provides a common execution layer, coroutine synchronization, operating-system utilities, cryptographic primitives, HTTP, WebSocket, a message bus with replicated topic state, and application tooling.

## Build and run a first example

With CMake 3.15+ and GCC 13+, Clang 17+, or MSVC 19.30+:

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_EXAMPLES=ON -DBUILD_TESTING=OFF
cmake --build build --config Release --target riwo.example.core.execution
~~~

Run `build/output/examples/core/execution` with a single-config generator. Visual Studio normally puts `execution.exe` in the `Release` subdirectory. See the build guide for the Windows DLL path, optional modules, and the installed CMake package.

## Documentation

| Guide | English | 简体中文 |
| --- | --- | --- |
| Getting started | [User guide](doc/en/README.md) | [入门手册](doc/zh_CN/README.md) |
| Integration rules and operational guidance | [Advanced user guide](doc/en/advanced/README.md) | [进阶手册](doc/zh_CN/advanced/README.md) |
| Architecture and implementation | [Design and implementation](doc/en/detail/README.md) | [设计与实现](doc/zh_CN/detail/README.md) |

Browse the [runnable examples](examples/README.md) and the [verification guide](test/README.md).

## License

Riwo uses the [MIT License](LICENSE.txt). Bundled dependencies retain their own licenses.
