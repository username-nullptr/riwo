`dynamic_library` 示例加载与可执行文件一起构建的插件，解析一个采用 C 语言链接方式的函数，并通过类型化接口调用它。

## 示例功能 <a name="what-it-does"></a>

程序默认从自身可执行文件所在目录查找插件。它根据平台加载 `dynamic_library_plugin.dll`、`.dylib` 或 `.so`，将 `riwo_example_twice` 解析为 `int(int)`，并输出插件路径以及输入 21 时的结果。可通过第一个命令行参数传入其他插件路径。

可执行目标为 `riwo.example.system.dynamic_library`，由 [`examples/system/dynamic_library.cpp`](../../../../examples/system/dynamic_library.cpp) 构建。CMake 会自动从 [`examples/system/dynamic_library_plugin.cpp`](../../../../examples/system/dynamic_library_plugin.cpp) 构建插件 `riwo.example.system.dynamic_library_plugin`。两者都属于 System 示例。

<!-- snippet:system.dynamic-library.load-symbol -->
[`examples/system/dynamic_library.cpp`](../../../../examples/system/dynamic_library.cpp)
<!-- /snippet -->

## 构建和运行 <a name="build-and-run"></a>

启用 System 和示例，然后构建可执行目标。CMake 会自动构建插件：

```sh
cmake -S . -B build-system-library -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-system-library --config Release --target riwo.example.system.dynamic_library --parallel
./build-system-library/output/examples/system/dynamic_library
```

默认调用会从程序旁边查找插件。若要使用其他动态库，将其路径作为第一个参数传入。Windows 上使用 `dynamic_library.exe`；Visual Studio 多配置构建会将程序和库放入 `output/examples/system/Release/`。

程序会输出解析到的插件路径和 `twice(21) = 42`，然后以状态码 0 退出。库或符号缺失时会报告错误并以非零状态退出。

## 跟踪控制流程 <a name="control-flow"></a>

`default_plugin_path()` 获取当前可执行文件目录，并根据平台选择动态库文件名。`riwo::system::library` 加载该路径，`interface<int(int)>()` 按名称解析导出函数。插件以 C 语言链接方式导出 `riwo_example_twice`，使查找名称保持稳定。随后示例通过类型化函数包装器调用它并输出结果。

插件的实现如下：

<!-- snippet:system.dynamic-library.plugin-entry -->
[`examples/system/dynamic_library_plugin.cpp`](../../../../examples/system/dynamic_library_plugin.cpp)
<!-- /snippet -->

[System 模块概览](../modules/system-index.md) 介绍模块配置。[示例目录](../examples/catalog.md) 列出全部 System 示例目标。
