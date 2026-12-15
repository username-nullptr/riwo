`structured_logger` 示例使用 JSON Lines 输出包含请求上下文的记录，然后在投递到 Riwo 事件循环的回调中追加完成字段。

## 示例功能 <a name="what-it-does"></a>

程序将 `requests` logger 配置为 JSON Lines，写入第一条请求记录，投递带有耗时和缓存状态的第二条记录，运行事件循环，最后刷新 logger：

<!-- snippet:toolkit.structured-logger.context -->
[`examples/toolkit/structured_logger.cpp`](../../../../examples/toolkit/structured_logger.cpp)
<!-- /snippet -->

target 为 `riwo.example.toolkit.structured_logger`，源码为 `examples/toolkit/structured_logger.cpp`，依赖 `riwo.toolkit`。程序接受一个可选日志目录。两种模式都会将记录输出到 stdout。传入路径后，相对路径以可执行文件所在目录为基准解析，logger 配置还会创建该目录和 `daily` 子目录用于文件 sink，两条 info 记录也会写入 `daily/daily.log`。输出记录包含动态生成的 UTC 时间戳、logger 名称、级别、消息、源码位置和字段。时间戳和源码位置会随构建和运行变化。

## 构建和运行 <a name="build-and-run"></a>

配置 Toolkit 和示例，然后不带路径运行以在 stdout 查看 JSON Lines：

```sh
cmake -S . -B build-toolkit -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_TOOLKIT=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-toolkit --config Release --target riwo.example.toolkit.structured_logger --parallel
./build-toolkit/output/examples/toolkit/structured_logger
```

程序应输出两个 JSON 对象。第一条包含 `request_id` 和 `module`，第二条还包含 `duration_ms` 和 `cache_hit`。`io.run()` 会执行投递的回调，然后 `flush()` 在程序退出前完成刷新。要额外写入日志文件，请传入可丢弃的目录作为第一个参数。

Windows 单配置构建使用 `build-toolkit/output/examples/toolkit/structured_logger.exe`，Visual Studio 的 Release 构建使用 `build-toolkit/output/examples/toolkit/Release/structured_logger.exe`。使用共享库时，将 `build-toolkit/output/bin` 或其 `Release` 子目录加入 `PATH`。

## 跟踪控制流程 <a name="control-flow"></a>

`main()` 选择 `requests` logger 并将 `output_format` 设为 `json_lines`。只有传入参数时才将路径赋给 `config.path`。检查 `set_config()` 成功后，程序使用请求上下文写入第一条 info 记录。接着投递上下文副本，在其中添加 `duration_ms` 和 `cache_hit` 并写入完成记录。`io.run()` 调用该回调，之后 `flush()` 会在正常退出前排空 logger。配置失败时会向 stderr 输出错误并返回状态码 1。

[Toolkit 模块概览](../modules/toolkit-index.md) 介绍日志功能。[示例目录](../examples/catalog.md) 列出其他 Toolkit 示例。
