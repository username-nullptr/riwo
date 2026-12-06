# System 模块进阶使用

[进阶手册](README.md) · [English](../../en/advanced/system.md)

## 头文件地图

| 区域 | 首选头文件 | 主要能力 |
| --- | --- | --- |
| 环境 | `<riwo/system/environment.h>` | 查询、枚举、设置和删除环境变量 |
| 用户 | `<riwo/system/user.h>` | 当前用户、Home 目录和 `~` 展开 |
| 应用目录 | `<riwo/system/paths.h>` | 定位配置、数据、缓存和状态目录 |
| 子进程 | `<riwo/system/process.h>` | 子进程生命周期、等待、输出捕获和标准流重定向 |
| 临时资源 | `<riwo/system/temporary.h>` | 排他创建临时文件和目录，析构时清理 |
| 文件锁 | `<riwo/system/file_lock.h>` | 跨进程非阻塞独占锁 |
| 目录监听 | `<riwo/system/directory_watcher.h>` | 同步或异步等待直属目录项变化 |
| 动态库 | `<riwo/system/library.h>` | 加载和卸载动态库，解析符号 |

环境变量值使用 UTF-8 字符串。变量不存在用空 `std::optional` 表达；系统调用失败仍由
`sys_expected` 返回错误。

`system::process` 提供 start/run、join、detach、terminate、kill、取消、超时、
子进程工作目录/环境、单实例锁，以及 stdin/stdout/stderr I/O。I/O 未完成时保持
Process 对象有效；生命周期变化与 I/O 发起必须串行化，同一进程最多保留一个写、
一个 stdout 读和一个 stderr 读。

## 选择子进程 I/O 方式

| 需求 | 方式 | 要观察的完成点 |
| --- | --- | --- |
| 运行程序并保留有界输出 | 用程序路径和参数列表调用 `process::capture` | 区分系统错误和子进程结果，再读退出码、输出及截断标志。 |
| 向子进程提供输入或增量处理输出 | 启动带 stdin、stdout、stderr 管道的进程 | 完成写入，按子进程要求发送 stdin EOF，并在释放缓冲区前排空所需输出。另行等待进程退出。 |
| 输出到文件或继承标准流 | 启动前设置 `process_stdio` | 从设定目标取得输出，并检查子进程退出码。 |

需要原样传递空格和标点时用参数列表。使用独立输出管道时，让 stdout 和 stderr 一起推进。若子进程在等待其中一个管道腾出空间，另一管道也可能迟迟无法结束。关闭时在所属执行器处理 I/O 和生命周期操作，保留进程和缓冲区直到在途操作完成。

## 捕获子进程输出

```cpp
auto result = riwo::system::process::capture("git", {"--version"});
if (result && result->exit_code == 0)
    std::cout << result->stdout_data;
```

`capture()` 同步执行程序，并发读取 stdout 和 stderr，启动后立即关闭 stdin。
参数数组保留空参数和空格。非零退出码仍是有效的进程结果。
`process_capture_options` 默认超时 30 秒，各保留最多 1 MiB 的输出。
达到上限后继续读取相应管道，并设置该流的截断标记。将超时设为零可无限等待。
超时时终止直接子进程并回收资源，返回 `std::errc::timed_out`。

使用 `set_stdio(process_stdio)` 可分别为后续启动设置 `input`、`output` 和 `error`。
默认模式为 `pipe`，也可选择 `inherit`、`discard` 或 `file`。文件路径相对于父进程的
当前工作目录。输入文件需已存在，输出文件会创建或截断。两路输出指定相同文件路径时共享
同一个打开的文件。最后一次管道写入完成后，调用 `close_stdin()` 向子进程发送 EOF。

[捕获示例](../../../examples/system/process_capture.cpp)以子进程模式启动自身，输出两路内容和退出码 0。[标准流示例](../../../examples/system/process_stdio.cpp)向 `sort` 写入两行并发送 EOF，再读取临时文件，依次输出 `apple` 和 `banana`。

## 协调输入、输出与进程退出

~~~mermaid
sequenceDiagram
    participant P as 父进程
    participant C as 子进程
    P->>C: 按标准流配置启动
    P->>C: 写完输入并关闭 stdin
    C-->>P: 完成 stdout 和 stderr
    C-->>P: 退出
    P->>P: 观察 join 及 I/O 完成
~~~

输入量有限时，可从标准流示例开始。用 `process_stream_mode::file` 配置临时输出路径，继承 stderr，通过管道向 stdin 写入，再检查写入字节数。最后一次写入后调用 `close_stdin`，检查 `join` 结果，再打开输出文件读取。

需要增量处理输出时，将两路输出设为管道。推进输入写入的同时，分别运行 stdout 和 stderr 读循环，每路使用自己的缓冲区。异步 `join` 独立观察退出码。有些程序读到输入 EOF 才生成结果，这时关闭 stdin 是交互步骤之一。

| 现象 | 后续处理 |
| --- | --- |
| `capture` 报告超时 | 该超时路径终止并回收直接子进程，按捕获失败处理。 |
| 带时限的 `join` 超时 | 子进程可能还在运行，可继续等待、显式终止，或转移等待责任。 |
| 调用默认选项的 `cancel()` | 请求取消在途的异步 I/O 和 join，调用方继续负责等待子进程。 |
| `cancel(cancel_option::terminate)` 或 `cancel(cancel_option::kill)` | 请求相应的终止操作并释放 join 关联。若要获得退出码，可单独调用 `terminate` 或 `kill`，然后执行 join。 |

[进程 API](../../../riwo/system/process.h) · [标准流示例](../../../examples/system/process_stdio.cpp)

## 加载动态库

`library::open(path, options)` 一步解析并加载动态库。`library::resolve(path, options)`
只在文件系统中查找候选文件。两者失败时都返回 `library::error`，其中包含失败阶段
`resolve` 或 `load`、错误码、已尝试的候选路径和可保留的错误消息。动态加载器的错误文本在失败时保存。

```cpp
riwo::system::library_options options;
options.search_dirs = {"plugins"};
options.bind_now = true;
auto plugin = riwo::system::library::open("image_codec", options);
if (plugin) {
    auto decode = plugin->bind<int(const char *)>("decode");
    if (decode)
        (*decode)("image.png");
}
```

- 相对路径和相对搜索目录均以可执行文件所在目录为基准。指定 `search_dirs` 后，裸库名按给定目录顺序查找。带目录的路径直接解析。`exact_path` 仅检查给定路径，省略名称补全。`version` 用于生成 Unix 版本文件名候选。
- `loaded_path()` 在 Windows 和 Linux（Android 除外）上查询加载器报告的模块路径。尚未加载时返回 `not_connected`。其他平台返回 `not_supported`。
- `bind_now` 在 Unix 上要求加载时解析符号。Windows 可将 `options.search` 设为 `lib_dependency_search::library_and_system`，用动态库所在目录和 System32 搜索依赖。此依赖搜索策略在 Unix 上返回 `not_supported`。
- `interface()` 返回借用符号，要求其源库处于加载状态。`bind<Func>()` 返回持有模块引用的可调用对象。`create<Factory>(factory, destroy, args...)` 返回持有模块引用的 `std::shared_ptr`，用模块导出的 `void(T*)` 函数销毁 `T*`。调用方须提供与导出匹配的类型签名。未加载、缺少所需符号或工厂返回空指针时，持有模块引用的接口返回空值。
- `load()` 与 `unload()` 按次数配对。最后一次 `unload()` 后，`library` 对象不再提供符号，存活的绑定函数和插件对象仍可继续使用。调用方须串行化对同一 `library` 的访问和生命周期操作，并遵守插件自身的并发约定。

见[动态库示例](../../../examples/system/dynamic_library.cpp)。

## 目录与文件

- `app_paths("org.example.tool")` 返回 `config`、`data`、`cache`、`state` 四个路径，调用方可按需创建目录。Windows 使用 Roaming AppData 保存配置，其余使用 Local AppData。Linux 使用对应的 XDG 变量，忽略相对路径，并在变量未设置时使用 Home 下的默认目录。应用 ID 以 ASCII 字母或数字开头，其余字符可用 ASCII 字母、数字、点、下划线和连字符，且不可用点结尾或使用 Windows 保留设备名。
- `temp_file::create()` 和 `temp_directory::create()` 在系统临时目录或指定的现有父目录中排他创建资源。对象可移动，析构时尝试清理。需要检查删除结果时调用 `remove()`，需要保留资源时调用 `release()`。
- `file_lock::try_lock(path)` 返回含有锁对象的结果、表示锁被占用的空 `std::optional`，或系统错误。调用 `unlock()` 或析构会释放锁。锁文件会保留，参与协调的进程应使用同一个路径，持锁期间应避免删除或替换锁文件。

## 等待目录变更

`directory_watcher<Exec>::open(executor, path)` 获取初始快照。也可以传入左值
执行上下文，例如 `open(context, path)`。传入的执行器或上下文提供的执行器须能
构造 `Exec`，默认类型为 `asio::any_io_executor`。
`get_executor()` 返回 `Exec`。若 Riwo 的执行器可用于构造 `Exec`，
也可以用 `open(path)`。

`wait()` 等到一批带绝对路径的
`created`、`modified` 或 `removed` 事件。监听直属目录项，能识别同名文件替换。
默认轮询间隔为 100 毫秒，轮询之间的瞬时变化可能合并或不可见。

- 同步等待在调用线程扫描，可以在 executor 尚未运行时使用。`wait()` 和 `wait(riwo::use_sync)` 用 `std::system_error` 报告错误。`wait(error_code)`、`as_tuple(use_sync)` 和 `as_expected(use_sync)` 提供错误码、元组或 `sys_expected` 结果。
- 同步等待接受 `std::chrono::duration` 或 `std::chrono::time_point`。零时长表示不限时。负时长或已过期的截止时间只扫描一次。
- `wait(token)` 也接受 callback、`use_awaitable`、`use_future`、`deferred`、`detached` 及异步错误重定向、超时和取消适配器。异步扫描在指定 executor 上进行。 [执行与 I/O 模型](io-model.md)

每个对象支持一个活动等待。同步和异步等待共用上一次成功交付的快照。
`cancel()` 可从另一线程唤醒阻塞的同步等待，也可取消异步等待。取消完成后可再次等待。

## 路径解析

相对运行程序目录的路径使用 `<riwo/core/executable.h>` 中的
`riwo::executable::resolve()`。只有明确接受用户 Home 语法的 API 才使用
`system::expand_user_path()`。

可运行覆盖见 [System 示例](../../../examples/README.md#system)。

[设计与实现](../detail/system.md)

## 监视共享配置目录

先通过 `paths` 确定配置位置，再打开监视器。多个进程共同写入时，可用 `file_lock::try_lock` 锁住稳定的锁路径，在同一目录写临时文件，完成后替换数据文件。读取方独立运行监视器。发现目标文件有变化时，重新打开路径，校验完整内容后发布设置。监视器比较直属目录项的快照，期间的多次变化可能合并为一次通知。收到通知后，重新检查当前状态。

[文件示例](../../../examples/system/files.cpp) · [监视器示例](../../../examples/system/directory_watcher.cpp) · [重新加载 INI 配置](toolkit.md#重新加载与保存-ini)
