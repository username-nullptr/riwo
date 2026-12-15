本教程启动一个协程，等待标准 future，将协程切换到工作线程，并在工作完成后停止 Core 事件循环。教程使用可运行的 `riwo.example.coro.basics` 目标。

## 开始之前 <a name="before-you-start"></a>

使用支持 C++20 的编译器和 CMake 3.23 或更高版本。配置 Riwo 时启用 `RIWO_BUILD_CORO=ON` 和 `RIWO_BUILD_EXAMPLES=ON`。[Coroutine](../modules/coroutine-index.md) 依赖 [Core](../modules/core-index.md)，因此需要可用的 Core 事件循环。请先阅读 [Core 执行模型](../core/execution-model.md)。

## 操作步骤 <a name="steps"></a>

1. 包含 `<riwo/coro.h>`，并使用 `riwo::coro::literals` 命名空间以使用 `20_ms` 这样的时长字面量。
2. 将返回 `riwo::awaitable<void>` 的 lambda 传给 `riwo::dispatch()`。
3. 使用 `co_await 20_ms` 挂起，然后使用 `co_await riwo::coro::wait(answer)` 等待标准异步结果。
4. 调用 `co_await riwo::coro::goto_thread()`，让协程在工作线程上恢复。示例会在切换前后输出线程 ID。
5. 输出结果后调用 [riwo::exit()](../core/exit.md#exit)，并在 `main()` 中返回 [riwo::exec()](../core/exec.md#exec)。

[`examples/coro/basics.cpp`](../../../../examples/coro/basics.cpp) 中完整的 `main()` 实现如下：

<!-- snippet:coro.basics.await-and-resume -->
[`examples/coro/basics.cpp`](../../../../examples/coro/basics.cpp)
<!-- /snippet -->

## 验证结果 <a name="verify"></a>

配置并构建示例目标：

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_CORO=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build --config Release --target riwo.example.coro.basics
./build/output/examples/coro/basics
```

Windows 单配置构建使用 `build/output/examples/coro/basics.exe`，Visual Studio 的 Release 构建使用 `build/output/examples/coro/Release/basics.exe`。使用共享库时，将 `build/output/bin` 或其 `Release` 子目录加入 `PATH`。程序退出前会输出 `Coroutine started on thread`、`Future result: 42` 和 `Moved to worker thread`。

## 排查问题 <a name="troubleshooting"></a>

如果 CMake 没有定义该目标，请确认同时启用了 `RIWO_BUILD_CORO` 和 `RIWO_BUILD_EXAMPLES`，然后重新配置构建目录。如果程序没有返回，请确认 future 就绪后协程能够执行 `riwo::exit()`。如果 Windows 上无法加载 Riwo DLL，请检查 `PATH` 是否包含当前配置的运行库目录。
