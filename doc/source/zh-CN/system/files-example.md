`files` 示例解析应用专属路径，创建有作用域生命周期的临时资源，获取文件锁，并在持锁期间写入一个小文件。

## 示例功能 <a name="what-it-does"></a>

程序输出应用标识符 `org.riwo.example` 对应的配置、数据、缓存和状态路径。随后创建临时目录和文件，在目录内的资源路径上获取锁，并向临时文件写入 `Hello from Riwo`。持有这些资源的对象离开作用域时会删除临时目录和文件。

target 为 `riwo.example.system.files`，源码是 [`examples/system/files.cpp`](../../../../examples/system/files.cpp)，依赖 `riwo.system`。程序不接受参数，也不会在仓库中创建持久文件。

<!-- snippet:system.files.temporary-and-lock -->
[`examples/system/files.cpp`](../../../../examples/system/files.cpp)
<!-- /snippet -->

## 构建和运行 <a name="build-and-run"></a>

在仓库根目录启用 System 和示例，然后构建并运行示例：

```sh
cmake -S . -B build-system-files -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-system-files --config Release --target riwo.example.system.files --parallel
./build-system-files/output/examples/system/files
```

Windows 上运行 `files.exe`。Visual Studio 多配置构建的程序位于 `output/examples/system/Release/`。共享库构建请将对应的 `output/bin` 目录加入 `PATH`。

输出会列出四个应用路径和临时文件路径，文件内容为 `Hello from Riwo`。路径解析、临时资源创建、加锁和写文件均成功时，程序以状态码 0 退出。

## 跟踪控制流程 <a name="control-flow"></a>

`app_paths("org.riwo.example")` 解析平台对应的应用目录。带作用域的 `temp_directory` 和 `temp_file` 对象持有临时资源。`file_lock::try_lock()` 打开锁路径并报告当前是否可以获取锁。获取成功后，示例通过启用了异常的 `ofstream` 写入文件、关闭文件并输出路径。作用域结束时释放锁并删除临时资源。

[System 模块概览](../modules/system-index.md) 介绍模块能力，[示例目录](../examples/catalog.md) 索引了所有相关 targets。
