# Riwo

Riwo (རི་བོ་) is a modular C++20 library built on Asio. V2 provides a common execution layer, coroutine synchronization, operating-system utilities, cryptographic primitives, HTTP, WebSocket, a message bus with replicated topic state, and application tooling.

| English source | 简体中文源稿 |
| --- | --- |
| [Introduction to Riwo](doc/source/en/getting-started/introduction.md) | [Riwo 简介](doc/source/zh-CN/getting-started/introduction.md) |
| [Build and run your first Core application](doc/source/en/getting-started/first-core-application.md) | [构建并运行第一个 Core 应用](doc/source/zh-CN/getting-started/first-core-application.md) |
| [Choose modules and CMake options](doc/source/en/cmake/options-reference.md) | [选择模块和 CMake 选项](doc/source/zh-CN/cmake/options-reference.md) |
| [Use an installed Riwo package](doc/source/en/getting-started/package-discovery.md) | [在项目中使用已安装的 Riwo 包](doc/source/zh-CN/getting-started/package-discovery.md) |
| [Find a runnable example](doc/source/en/examples/catalog.md) | [查找可运行的示例](doc/source/zh-CN/examples/catalog.md) |

Building Riwo requires a C++20 compiler and CMake 3.23 or newer. For test builds and CTest commands, see the [verification guide](test/README.md).

Configure Riwo with `-DRIWO_BUILD_DOCS=ON` to [build and install the searchable HTML manuals](doc/README.md) in English and Simplified Chinese alongside the library.

## License

Riwo uses the [MIT License](LICENSE.txt). Bundled dependencies retain their own licenses.
