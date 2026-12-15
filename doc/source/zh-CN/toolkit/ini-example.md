`ini` 示例加载设置文件，更新三个值，同步写回文件，然后读取并输出服务器地址。

## 示例功能 <a name="what-it-does"></a>

程序接受一个可选文件路径。不带参数时，使用当前工作目录下的 `riwo-example.ini`。程序会在文件存在时加载它，写入 host、port 和 logging feature，保存后输出服务器地址：

<!-- snippet:toolkit.ini.load-sync -->
[`examples/toolkit/ini.cpp`](../../../../examples/toolkit/ini.cpp)
<!-- /snippet -->

target 为 `riwo.example.toolkit.ini`，源码为 `examples/toolkit/ini.cpp`，依赖 `riwo.toolkit`。调用形式为 `ini [file]`。INI 对象的相对路径以可执行文件所在目录为基准解析。此示例会产生文件系统副作用。`sync()` 会创建或替换所选 INI 文件，并将更新后的文档写入，因此可能覆盖已有内容。试运行时请传入可丢弃的路径。

## 构建和运行 <a name="build-and-run"></a>

配置 Toolkit 和示例，构建目标，并传入可丢弃路径。该路径会在构建输出目录下、可执行文件所在目录解析：

```sh
cmake -S . -B build-toolkit -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_TOOLKIT=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-toolkit --config Release --target riwo.example.toolkit.ini --parallel
./build-toolkit/output/examples/toolkit/ini demo.ini
```

如果 可执行文件旁的 `demo.ini` 不存在，程序会从空 INI 文档开始并创建它。如果文件已存在，程序会先加载现有值，再替换它写入的三个键。成功输出类似 `Saved "demo.ini"` 和 `Server: 127.0.0.1:8080`，路径显示格式可能随标准库实现不同。加载或保存失败时，程序向 stderr 输出错误并返回状态码 1。

Windows 单配置构建使用 `build-toolkit/output/examples/toolkit/ini.exe demo.ini`，Visual Studio 的 Release 构建使用 `build-toolkit/output/examples/toolkit/Release/ini.exe demo.ini`。使用共享库时，将 `build-toolkit/output/bin` 或其 `Release` 子目录加入 `PATH`。

## 跟踪控制流程 <a name="control-flow"></a>

`main()` 选择第一个命令行参数或默认路径，构造 `riwo::toolkit::ini`，再调用 `load_or(error)`。无参数重载使用对象的文件名。程序写入 `server/host`、`server/port` 和 `features/logging`，调用 `sync(error)` 持久化文档后再读回 host 和 port。任一 I/O 操作失败都会输出错误并提前退出。此示例使用的默认 executor 会同步执行这些操作。

[Toolkit 模块概览](../modules/toolkit-index.md) 介绍 Toolkit 工具 API。[参数解析教程](parse-arguments.md) 展示另一个 Toolkit 示例。
