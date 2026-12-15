通过类型化对象控制子进程。可以显式启动并操作标准流、使用完成令牌等待，或一次调用捕获输出。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含公开头文件并链接 System 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS system)
target_link_libraries(app PRIVATE Riwo::system)
```

## 声明 <a name="declarations"></a>

每个条目均展示安装头文件中的声明并说明用途。

### `riwo::system::pid_t` <a name="riwo-system-process-riwo-system-pid-t"></a>

<!-- signature:riwo.system.process.riwo.system.pid_t -->

操作系统进程标识符使用的无符号整数类型。

### `riwo::system::process_state` <a name="riwo-system-process-riwo-system-process-state"></a>

<!-- signature:riwo.system.process.riwo.system.process_state -->

表示子进程尚未启动、正在运行、正常退出或异常终止。

### `riwo::system::process_state::idle` <a name="riwo-system-process-riwo-system-process-state-idle"></a>

<!-- signature:riwo.system.process.riwo.system.process_state.idle -->

当前没有运行中的子进程。

### `riwo::system::process_state::running` <a name="riwo-system-process-riwo-system-process-state-running"></a>

<!-- signature:riwo.system.process.riwo.system.process_state.running -->

子进程正在运行。

### `riwo::system::process_state::exited` <a name="riwo-system-process-riwo-system-process-state-exited"></a>

<!-- signature:riwo.system.process.riwo.system.process_state.exited -->

子进程正常退出。

### `riwo::system::process_state::crashed` <a name="riwo-system-process-riwo-system-process-state-crashed"></a>

<!-- signature:riwo.system.process.riwo.system.process_state.crashed -->

子进程异常终止。

### `riwo::system::process_stream_mode` <a name="riwo-system-process-riwo-system-process-stream-mode"></a>

<!-- signature:riwo.system.process.riwo.system.process_stream_mode -->

选择子进程某个标准流的连接方式。

### `riwo::system::process_stream_mode::pipe` <a name="riwo-system-process-riwo-system-process-stream-mode-pipe"></a>

<!-- signature:riwo.system.process.riwo.system.process_stream_mode.pipe -->

将子进程的流连接到 process 对象管理的管道。

### `riwo::system::process_stream_mode::inherit` <a name="riwo-system-process-riwo-system-process-stream-mode-inherit"></a>

<!-- signature:riwo.system.process.riwo.system.process_stream_mode.inherit -->

继承父进程对应的流。

### `riwo::system::process_stream_mode::discard` <a name="riwo-system-process-riwo-system-process-stream-mode-discard"></a>

<!-- signature:riwo.system.process.riwo.system.process_stream_mode.discard -->

丢弃子进程写入此输出流的数据。

### `riwo::system::process_stream_mode::file` <a name="riwo-system-process-riwo-system-process-stream-mode-file"></a>

<!-- signature:riwo.system.process.riwo.system.process_stream_mode.file -->

将流重定向到 process_stream::path 指定的路径。

### `riwo::system::process_stream` <a name="riwo-system-process-riwo-system-process-stream"></a>

<!-- signature:riwo.system.process.riwo.system.process_stream -->

公开字段：

- `mode` — 子进程对此流采用的处理方式。
- `path` — mode 为 `file` 时使用的重定向目标。

### `riwo::system::process_stdio` <a name="riwo-system-process-riwo-system-process-stdio"></a>

<!-- signature:riwo.system.process.riwo.system.process_stdio -->

公开数据成员：

- `input` — 子进程标准输入模式及可选的重定向路径。
- `output` — 子进程标准输出模式及可选的重定向路径。
- `error` — 子进程标准错误模式及可选的重定向路径。

### `riwo::system::process_capture_options` <a name="riwo-system-process-riwo-system-process-capture-options"></a>

<!-- signature:riwo.system.process.riwo.system.process_capture_options -->

公开数据成员：

- `timeout` — 超过此时长后终止子进程。
- `max_stdout_bytes` — 捕获 stdout 的最大字节数。
- `max_stderr_bytes` — 捕获 stderr 的最大字节数。
- `work_path` — 子进程的工作目录。

### `riwo::system::process_capture_result` <a name="riwo-system-process-riwo-system-process-capture-result"></a>

<!-- signature:riwo.system.process.riwo.system.process_capture_result -->

公开数据成员：

- `exit_code` — 子进程返回的退出状态。
- `stdout_data` — 捕获到的标准输出字节。
- `stderr_data` — 捕获到的标准错误字节。
- `stdout_truncated` — stdout 达到字节上限时为 true。
- `stderr_truncated` — stderr 达到字节上限时为 true。

### `riwo::system::basic_process` <a name="riwo-system-process-riwo-system-basic-process"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process -->

拥有子进程及其标准流。不同对象可安全并发使用。共享同一对象时需要外部同步。

### `riwo::system::basic_process::executor_type` <a name="riwo-system-process-riwo-system-basic-process-executor-type"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.executor_type -->

用于调度异步进程操作的执行器类型。

### `riwo::system::basic_process::executor_t` <a name="riwo-system-process-riwo-system-basic-process-executor-t"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.executor_t -->

executor_type 的简写别名。

### `riwo::system::basic_process::state_t` <a name="riwo-system-process-riwo-system-basic-process-state-t"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.state_t -->

process_state 的别名，也是 state() 的返回类型。

### `riwo::system::basic_process::path_t` <a name="riwo-system-process-riwo-system-basic-process-path-t"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.path_t -->

可执行文件、参数和工作目录使用的文件系统路径类型。

### `riwo::system::basic_process::args_t` <a name="riwo-system-process-riwo-system-basic-process-args-t"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.args_t -->

作为进程参数传入的 path 值向量。

### `riwo::system::basic_process::is_args_v` <a name="riwo-system-process-riwo-system-basic-process-is-args-v"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.is_args_v -->

当所有给定参数都能构造为 path_t 时为 true。

### `riwo::system::basic_process::basic_process 重载 1` <a name="riwo-system-process-riwo-system-basic-process-basic-process"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.basic_process -->

拥有子进程及其标准流。不同对象可安全并发使用。共享同一对象时需要外部同步。

### `riwo::system::basic_process::basic_process 重载 2` <a name="riwo-system-process-riwo-system-basic-process-basic-process-overload-2"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.basic_process.overload-2 -->

拥有子进程及其标准流。不同对象可安全并发使用。共享同一对象时需要外部同步。

### `riwo::system::basic_process::basic_process 重载 3` <a name="riwo-system-process-riwo-system-basic-process-basic-process-overload-3"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.basic_process.overload-3 -->

拥有子进程及其标准流。不同对象可安全并发使用。共享同一对象时需要外部同步。

### `riwo::system::basic_process::basic_process 重载 4` <a name="riwo-system-process-riwo-system-basic-process-basic-process-overload-4"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.basic_process.overload-4 -->

拥有子进程及其标准流。不同对象可安全并发使用。共享同一对象时需要外部同步。

### `riwo::system::basic_process::basic_process 重载 5` <a name="riwo-system-process-riwo-system-basic-process-basic-process-overload-5"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.basic_process.overload-5 -->

拥有子进程及其标准流。不同对象可安全并发使用。共享同一对象时需要外部同步。

### `riwo::system::basic_process::operator =` <a name="riwo-system-process-riwo-system-basic-process-operator-equals"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.operator-equals -->

将 other 的所有权移动到此对象。

### `riwo::system::basic_process::~basic_process` <a name="riwo-system-process-riwo-system-basic-process-destructor"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.destructor -->

释放此对象拥有的资源。

### `riwo::system::basic_process::start 重载 1` <a name="riwo-system-process-riwo-system-basic-process-start"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.start -->

启动可执行文件。命令为空时复用此前配置的命令。

### `riwo::system::basic_process::start 重载 2` <a name="riwo-system-process-riwo-system-basic-process-start-overload-2"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.start.overload-2 -->

启动可执行文件。命令为空时复用此前配置的命令。

### `riwo::system::basic_process::terminate 重载 1` <a name="riwo-system-process-riwo-system-basic-process-terminate"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.terminate -->

请求子进程正常终止。

### `riwo::system::basic_process::kill 重载 1` <a name="riwo-system-process-riwo-system-basic-process-kill"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.kill -->

强制终止子进程。

### `riwo::system::basic_process::detach` <a name="riwo-system-process-riwo-system-basic-process-detach"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.detach -->

释放 join 所有权，并允许子进程继续运行。

### `riwo::system::basic_process::close_stdin` <a name="riwo-system-process-riwo-system-basic-process-close-stdin"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.close_stdin -->

关闭输入管道。子进程等待 EOF 时，应在最后一次写入后调用。

### `riwo::system::basic_process::cancel_option` <a name="riwo-system-process-riwo-system-basic-process-cancel-option"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.cancel_option -->

选择请求取消时对子进程采取的操作。

### `riwo::system::basic_process::cancel_option::none` <a name="riwo-system-process-riwo-system-basic-process-cancel-option-none"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.cancel_option.none -->

取消待处理的异步操作，但不向子进程发送信号，也不解除关联。

### `riwo::system::basic_process::cancel_option::terminate` <a name="riwo-system-process-riwo-system-basic-process-cancel-option-terminate"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.cancel_option.terminate -->

请求子进程正常终止。

### `riwo::system::basic_process::cancel_option::kill` <a name="riwo-system-process-riwo-system-basic-process-cancel-option-kill"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.cancel_option.kill -->

强制终止子进程。

### `riwo::system::basic_process::cancel_option::detach` <a name="riwo-system-process-riwo-system-basic-process-cancel-option-detach"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.cancel_option.detach -->

释放 join 所有权，并允许子进程继续运行。

### `riwo::system::basic_process::cancel` <a name="riwo-system-process-riwo-system-basic-process-cancel"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.cancel -->

取消待处理操作。选项决定子进程继续运行、正常终止、强制终止或解除关联。

### `riwo::system::basic_process::task_token_v` <a name="riwo-system-process-riwo-system-basic-process-task-token-v"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.task_token_v -->

用于检查模板约束的编译期值。

### `riwo::system::basic_process::dis_detach_token_v` <a name="riwo-system-process-riwo-system-basic-process-dis-detach-token-v"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.dis_detach_token_v -->

用于检查模板约束的编译期值。

### `riwo::system::basic_process::join` <a name="riwo-system-process-riwo-system-basic-process-join"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.join -->

等待进程结束并返回退出码。异步完成方式遵循传入的令牌。

### `riwo::system::basic_process::write` <a name="riwo-system-process-riwo-system-basic-process-write"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.write -->

向子进程标准输入写入字节。操作完成前保持源缓冲区有效。

### `riwo::system::basic_process::read 重载 1` <a name="riwo-system-process-riwo-system-basic-process-read"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.read -->

将子进程 stdout 读入传入的可变缓冲区。完成结果报告传输的字节数。

### `riwo::system::basic_process::read 重载 2` <a name="riwo-system-process-riwo-system-basic-process-read-overload-2"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.read.overload-2 -->

将子进程 stdout 读入传入的缓冲区对象。缓冲区仍由调用方持有。

### `riwo::system::basic_process::read 重载 3` <a name="riwo-system-process-riwo-system-basic-process-read-overload-3"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.read.overload-3 -->

读取子进程 stdout，并在完成结果中返回收到的字节。

### `riwo::system::basic_process::read_stderr 重载 1` <a name="riwo-system-process-riwo-system-basic-process-read-stderr"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.read_stderr -->

将子进程 stderr 读入传入的可变缓冲区。完成结果报告传输的字节数。

### `riwo::system::basic_process::read_stderr 重载 2` <a name="riwo-system-process-riwo-system-basic-process-read-stderr-overload-2"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.read_stderr.overload-2 -->

将子进程 stderr 读入传入的缓冲区对象。缓冲区仍由调用方持有。

### `riwo::system::basic_process::read_stderr 重载 3` <a name="riwo-system-process-riwo-system-basic-process-read-stderr-overload-3"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.read_stderr.overload-3 -->

读取子进程 stderr，并在完成结果中返回收到的字节。

### `riwo::system::basic_process::run 重载 1` <a name="riwo-system-process-riwo-system-basic-process-run"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.run -->

启动已配置或传入的命令并等待完成。

### `riwo::system::basic_process::run 重载 2` <a name="riwo-system-process-riwo-system-basic-process-run-overload-2"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.run.overload-2 -->

启动已配置或传入的命令并等待完成。

### `riwo::system::basic_process::run 重载 3` <a name="riwo-system-process-riwo-system-basic-process-run-overload-3"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.run.overload-3 -->

启动已配置或传入的命令并等待完成。

### `riwo::system::basic_process::set_work_path` <a name="riwo-system-process-riwo-system-basic-process-set-work-path"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.set_work_path -->

设置下一次启动子进程时使用的工作目录。

### `riwo::system::basic_process::set_stdio` <a name="riwo-system-process-riwo-system-basic-process-set-stdio"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.set_stdio -->

设置子进程标准流模式和文件路径。

### `riwo::system::basic_process::setenv` <a name="riwo-system-process-riwo-system-basic-process-setenv"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.setenv -->

为子进程新增或替换一个继承的环境变量。

### `riwo::system::basic_process::unsetenv` <a name="riwo-system-process-riwo-system-basic-process-unsetenv"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.unsetenv -->

从子进程配置中移除一个继承的环境变量。

### `riwo::system::basic_process::state` <a name="riwo-system-process-riwo-system-basic-process-state"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.state -->

返回当前进程状态。

### `riwo::system::basic_process::exit_code` <a name="riwo-system-process-riwo-system-basic-process-exit-code"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.exit_code -->

子进程结束后返回其退出码。

### `riwo::system::basic_process::pid` <a name="riwo-system-process-riwo-system-basic-process-pid"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.pid -->

进程可用时返回操作系统标识符。

### `riwo::system::basic_process::joinable` <a name="riwo-system-process-riwo-system-basic-process-joinable"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.joinable -->

报告当前对象是否仍拥有等待子进程结束的权利。

### `riwo::system::basic_process::get_executor` <a name="riwo-system-process-riwo-system-basic-process-get-executor"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.get_executor -->

返回异步操作使用的执行器。

### `riwo::system::basic_process::exec_token_v` <a name="riwo-system-process-riwo-system-basic-process-exec-token-v"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.exec_token_v -->

用于检查模板约束的编译期值。

### `riwo::system::basic_process::exec 重载 1` <a name="riwo-system-process-riwo-system-basic-process-exec"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.exec -->

运行子进程并以退出码完成。调度器和参数重载可选择执行上下文和参数。

### `riwo::system::basic_process::exec 重载 2` <a name="riwo-system-process-riwo-system-basic-process-exec-overload-2"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.exec.overload-2 -->

运行子进程并以退出码完成。调度器和参数重载可选择执行上下文和参数。

### `riwo::system::basic_process::exec 重载 3` <a name="riwo-system-process-riwo-system-basic-process-exec-overload-3"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.exec.overload-3 -->

运行子进程并以退出码完成。调度器和参数重载可选择执行上下文和参数。

### `riwo::system::basic_process::exec 重载 4` <a name="riwo-system-process-riwo-system-basic-process-exec-overload-4"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.exec.overload-4 -->

运行子进程并以退出码完成。调度器和参数重载可选择执行上下文和参数。

### `riwo::system::basic_process::capture` <a name="riwo-system-process-riwo-system-basic-process-capture"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.capture -->

同步运行命令，并在配置的上限内捕获标准输出和标准错误。

### `riwo::system::basic_process::self_pid` <a name="riwo-system-process-riwo-system-basic-process-self-pid"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.self_pid -->

返回当前进程标识符。

### `riwo::system::basic_process::terminate 重载 2` <a name="riwo-system-process-riwo-system-basic-process-terminate-overload-2"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.terminate.overload-2 -->

请求子进程正常终止。

### `riwo::system::basic_process::kill 重载 2` <a name="riwo-system-process-riwo-system-basic-process-kill-overload-2"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.kill.overload-2 -->

强制终止子进程。

### `riwo::system::basic_process::set_single 重载 1` <a name="riwo-system-process-riwo-system-basic-process-set-single"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.set_single -->

使用锁文件和键值保证单实例运行。返回已有或当前进程标识符。

### `riwo::system::basic_process::set_single 重载 2` <a name="riwo-system-process-riwo-system-basic-process-set-single-overload-2"></a>

<!-- signature:riwo.system.process.riwo.system.basic_process.set_single.overload-2 -->

使用锁文件和键值保证单实例运行。返回已有或当前进程标识符。

### `riwo::system::process` <a name="riwo-system-process-riwo-system-process"></a>

<!-- signature:riwo.system.process.riwo.system.process -->

使用默认 I/O 执行器的 basic_process 便捷别名。

## 行为 <a name="behavior"></a>

交互式 I/O 先配置 process_stdio 并调用 start()。同一时间最多保留一次标准输入写入、一次标准输出读取和一次标准错误读取。写操作完成前保持缓冲区有效。最后一次输入后调用 close_stdin()，让等待 EOF 的子进程继续执行，再调用 join()。发起 I/O 时串行化生命周期变更。有限命令可用 capture() 收集两个输出流，默认超时为 30 秒，每个流上限为 1 MiB。

## 错误和生命周期 <a name="errors"></a>

同步进程操作通过 expected 结果返回系统错误。完成令牌操作通过所选令牌的结果传递错误。对象会拥有进程状态和管道，直到 join、terminate、kill 或 detach。共享对象访问及同方向流操作必须遵守上述线程安全要求。

## 相关文档 <a name="related"></a>

- [System 子进程示例](process-example.md)
- [System 子进程标准输入输出示例](process-stdio-example.md)
- [System 子进程捕获示例](process-capture-example.md)
- [System 模块](../modules/system-index.md)
