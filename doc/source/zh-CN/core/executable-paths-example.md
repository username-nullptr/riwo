Core 的 `executable_paths` 示例会输出当前可执行文件、所在目录，以及相对于可执行文件位置解析出的路径。

## 示例功能 <a name="what-it-does"></a>

程序查询 `riwo::executable::path()` 和 `directory()`，然后用 `riwo::executable::resolve()` 解析 `config/app.ini`。辅助函数会输出路径或操作系统错误。代码摘自 [`examples/core/executable_paths.cpp`](../../../../examples/core/executable_paths.cpp)：

<!-- snippet:core.executable-paths.resolve -->
[`examples/core/executable_paths.cpp`](../../../../examples/core/executable_paths.cpp)
<!-- /snippet -->

`riwo.example.core.executable_paths` target 链接 `riwo.core`。它不接受参数，不会创建解析出的文件，并在显示三项结果后返回 0。

## 构建和运行 <a name="build-and-run"></a>

配置示例并构建 executable-paths target：

```sh
cmake -S . -B build-core-paths -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-core-paths --config Release --target riwo.example.core.executable_paths --parallel
./build-core-paths/output/examples/core/executable_paths
```

Windows 上运行 `build-core-paths/output/examples/core/executable_paths.exe`。多配置生成器使用 `build-core-paths/output/examples/core/Release/executable_paths.exe`。共享库构建时，将相应的 `output/bin` 目录加入 `PATH`。

可执行文件路径和目录对应本次构建的程序。`Resolved path` 是相对可执行文件位置解析的结果，若平台无法解析该路径则会输出错误。

## 跟踪控制流程 <a name="control-flow"></a>

`print_result()` 接收查询返回的 expected 结果。查询成功时，它解引用结果并连同标签一起输出。失败时，它向标准错误输出错误消息。示例执行三项独立查询，并不要求 `config/app.ini` 必须存在。

其他 Core 示例见 [Core 模块概览](../modules/core-index.md)。
