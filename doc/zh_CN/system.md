# 系统

[入门手册](README.md) · [English](../en/system.md)

System 让应用操作子进程、环境变量、应用及用户目录、临时文件、文件锁、目录变化和动态库。模块默认构建。引入 `<riwo/system.h>` 并链接 `Riwo::system`。

## 运行子进程并取得输出

~~~sh
cmake --build build --config Release --target riwo.example.system.process_capture
./build/output/examples/system/process_capture
~~~

在仓库根目录[启用示例](build.md)后运行。程序另启一份自己，把 `spaces & punctuation` 作为单个参数传给子进程。输出应包含子进程收到的参数、标准错误中的一行及 `Child exit code: 0`。 [捕获示例源码](../../examples/system/process_capture.cpp)

~~~mermaid
sequenceDiagram
    participant P as 父进程
    participant C as 子进程
    P->>C: 用参数列表启动
    P->>C: 关闭 stdin
    C-->>P: 两路输出
    C-->>P: 退出状态
~~~

需要运行一条命令后取得有界输出时，调用 `process::capture(program, arguments, options)`。每个独立参数用数组中的一项，参数内的空白会保留。先检查 expected 结果，处理启动、超时或捕获错误，再查看 `exit_code`。例如子进程可能成功启动但返回 2。需要交互时，打开进程后单独配置或驱动各路流。 [进程 I/O 选型](advanced/system.md#选择子进程-io-方式)

## 选择文件系统或环境工具

| 任务 | 入门接口 | 需要查看什么 |
| --- | --- | --- |
| 找到配置、缓存和数据目录 | `system::app_paths` | 用应用 ID 返回平台目录，调用方按需创建。 |
| 一次操作内暂存文件 | `temp_file::create`、`temp_directory::create` | 使用路径期间保留返回的所有者，其析构时尝试清理。 |
| 协调多个进程写入共享文件 | `file_lock::try_lock` | 锁值为空表示其他参与者仍持锁，系统错误单独处理。 |
| 观察某个目录 | `directory_watcher<>::open` 后 `wait` | 返回直接子项的变化。先打开以建立基线，再改变目录。 |
| 查询环境或用户目录 | `system::environment::get`、`system::home_directory` | 检查系统错误，区分变量缺失与值为空字符串。 |

构建 `riwo.example.system.files`，运行与 `process_capture` 同目录的 `files`，可看到应用路径和作用域临时写入。目录监视示例 `directory_watcher` 会报告一次创建和一次移除，其中异步等待由监视对象的上下文推进。

[全部 System 示例](../../examples/README.md#system) · [进程、插件和文件进阶](advanced/system.md)
