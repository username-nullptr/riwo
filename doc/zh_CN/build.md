# 构建与接入

[入门手册](README.md) · [English](../en/build.md)

## 检查工具并构建第一个程序

Riwo 是模块化 C++20 库。准备 CMake 3.15+ 和支持 C++20 的编译器。使用 GCC、Clang 或 MSVC 时，构建分别检查最低版本 13、17 和 19.30。打开能找到编译器的终端，进入仓库根目录，也就是 Riwo 的 `CMakeLists.txt` 所在目录。

~~~mermaid
flowchart TB
    Source["仓库源码"] --> Configure["cmake -S . -B build 配置"]
    Configure --> Build["cmake --build 构建指定示例"]
    Build --> Run["在 output/examples 中运行"]
~~~

~~~sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON
cmake --build build --config Release --target riwo.example.core.execution
./build/output/examples/core/execution
~~~

示例会输出 dispatch 和 post 消息、一次延时回调和数次周期回调，随后退出。配置决定有哪些目标，构建命令编译指定目标及其依赖。需要开启其他模块时，对同一个构建目录重新配置。 [执行示例源码](../../examples/core/execution.cpp)

### 按生成器找到程序

| 生成器 | 示例路径 | 构建配置 |
| --- | --- | --- |
| 单配置 Ninja 或 Makefiles | `build/output/examples/core/execution`，Windows 加 `.exe` | 配置时设置 `CMAKE_BUILD_TYPE` |
| Visual Studio 等多配置生成器 | Windows 路径为 `build/output/examples/core/Release/execution.exe` | 构建和安装时传 `--config Release` |

在 Visual Studio 生成的构建目录上，从仓库根目录使用 PowerShell。共享库构建需要第一行将 Riwo DLL 所在目录加入搜索路径。

~~~powershell
$env:Path = "$(Resolve-Path build/output/bin/Release);$env:Path"
.\build\output\examples\core\Release\execution.exe
~~~

Windows 单配置共享构建使用 `build/output/bin`，并去掉示例路径中的 `Release`。静态构建可直接运行程序，仍需满足它的运行库依赖。

## 为教程开启需要的模块

默认构建 Core、协程、System 和 Crypto。HTTP、WebSocket、Msgbus 和 Toolkit 按需开启。以下单配置方案开启全部八个模块，本地教程走 HTTP/1。命令使用 POSIX shell 的续行语法，在 PowerShell 中把参数写在同一行即可。

~~~sh
cmake -S . -B build \
  -DCMAKE_BUILD_TYPE=Release \
  -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON \
  -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF \
  -DRIWO_BUILD_WEBSOCKET=ON -DRIWO_BUILD_MSGBUS=ON \
  -DRIWO_BUILD_TOOLKIT=ON
~~~

WebSocket 依赖 HTTP，HTTP 依赖 System 和 Crypto。生成目标前设置相应开关，也可以只开当前需要的模块。TLS、压缩及 HTTP/2 的构建开关见[进阶构建](advanced/build.md)。 [模块和头文件清单](architecture.md)

## 通过源码构建自己的程序

建一个独立应用目录，将 Riwo 源码放在 `vendor/riwo`，再在与 `vendor` 同级的位置创建以下 `main.cpp` 和 `CMakeLists.txt`。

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

选用模块的开关放在 `add_subdirectory` 前。分别链接应用直接使用的模块，CMake 会传递对应 include 目录和编译能力，包括生成的头文件。在应用根目录执行 `cmake -S . -B build` 与 `cmake --build build --config Release`，再从生成器输出目录运行 `hello_riwo`。成功输出 `Riwo is running`。

## 通过安装包接入

先构建所有配置中的 Riwo 目标，再安装到自己可写的目录。

~~~sh
cmake --build build --config Release --parallel
cmake --install build --config Release --prefix ./riwo-install
~~~

在应用的 CMake 文件中，将源码接入所用的 `set(BUILD_TESTING ...)` 和 `add_subdirectory` 两行换成：

~~~cmake
find_package(Riwo 2.0 CONFIG REQUIRED COMPONENTS core)
~~~

配置应用时传 `-DCMAKE_PREFIX_PATH=/path/to/riwo-install`。使用可选模块时，将其加入 `COMPONENTS`，再链接相应的 `Riwo::<module>`。Riwo 和应用应使用匹配的编译器架构与配置。

| 现象 | 核对 |
| --- | --- |
| 找不到示例目标 | 对所用构建目录设置了 `RIWO_BUILD_EXAMPLES=ON`，并启用了对应模块。 |
| CMake 找不到 Riwo | `CMAKE_PREFIX_PATH` 指向含安装包配置文件的安装前缀。 |
| 头文件可编译，但链接失败 | 应用链接了同一次构建或安装中相应的 `Riwo::` 目标。 |
| Windows 报 DLL 缺失 | 对应配置的 Riwo DLL 和运行依赖已进入程序的 DLL 搜索路径。 |

[执行与完成](io-model.md) · [完整示例目录](../../examples/README.md)
