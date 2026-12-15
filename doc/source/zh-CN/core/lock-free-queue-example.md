Core 的 `lock_free_queue` 示例通过有界循环队列，将 100 个整数从生产者线程传递给消费者线程。

## 示例功能 <a name="what-it-does"></a>

程序创建一个 32 个槽位的 `riwo::lock_free_queue`，入队 0 到 99，并统计成功出队的项目数。队列满时生产者会重试。生产结束且队列为空后，消费者才会退出。核心实现摘自 [`examples/core/lock_free_queue.cpp`](../../../../examples/core/lock_free_queue.cpp)：

<!-- snippet:core.lock-free-queue.producer-consumer -->
[`examples/core/lock_free_queue.cpp`](../../../../examples/core/lock_free_queue.cpp)
<!-- /snippet -->

`riwo.example.core.lock_free_queue` target 链接 `riwo.core`，不接受参数，并输出消费的项目数。消费到全部 100 个项目时退出码为 0，否则为 1。

## 构建和运行 <a name="build-and-run"></a>

配置示例并构建队列 target：

```sh
cmake -S . -B build-core-queue -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-core-queue --config Release --target riwo.example.core.lock_free_queue --parallel
./build-core-queue/output/examples/core/lock_free_queue
```

Windows 上运行 `build-core-queue/output/examples/core/lock_free_queue.exe`。多配置生成器会在 `core` 和可执行文件名之间加入 `Release`。共享库构建可能需要将对应的 `output/bin` 目录加入 `PATH`。

预期输出为 `Consumed 100 items`，进程以状态码 0 退出。

## 跟踪控制流程 <a name="control-flow"></a>

生产者和消费者使用 `riwo::jthread` 启动，消费计数和生产结束标志均为原子变量。队列容量固定为 32，因此入队失败时生产者会让出线程并继续重试；当前没有数据可取时消费者也会让出线程。两个线程 join 后才检查结果。

[Core 模块概览](../modules/core-index.md) 介绍执行层和其他示例。
