# 协程等待与所有权

[进阶手册](README.md) · [English](../../en/advanced/coroutines.md)

## 选择操作

| 需求 | 接口 | 完成结果与所有权 |
| --- | --- | --- |
| 独占共享状态 | `mutex` 配合 `unique_lock` | 获取成功后独占状态，直到解锁或退出作用域。 |
| 允许多个读者 | 读者使用 `shared_mutex` 配合 `shared_lock`，写者配合 `unique_lock` | 按获取方式释放。由读转写时先释放共享锁，再获取独占锁，并重新校验读到的状态。 |
| 限制并发任务数 | `basic_semaphore<Max>`、`semaphore` 或 `binary_semaphore` | 成功获取消耗一个许可。任务完成后归还，包括异常退出路径。 |
| 等待共享条件 | `condition_variable` 配合已持有锁的 `unique_lock` | 等待会释放锁，并在返回前重新获取。谓词及其数据受同一把锁保护。 |
| 等待任务或时间 | `coro::wait`、Core 定时等待或协程时长字面量 | 保留 future、线程等对象直至完成，并处理结果。 |

`try_lock()` 和 `try_acquire()` 立即尝试。带 `_for`、`_until` 的操作在争用时挂起，取得所有权返回 `true`，否则返回 `false`。多个步骤共享预算时使用同一个 `steady_clock` 截止时间。只在成功获取后归还许可，可能抛异常的任务用作用域守卫归还，并检查许可上限和初始数量。

## 带截止时间等待谓词

以下完整程序链接 `Riwo::coro`。直接运行时，生产者设置谓词，消费者打印 `ready`。传入 `--timeout` 时没有生产者修改谓词，结果为 `deadline expired`。

~~~cpp
#include <riwo/coro.h>
#include <chrono>
#include <future>
#include <iostream>

using namespace std::chrono_literals;

struct readiness {
    riwo::coro::mutex mutex;
    riwo::coro::condition_variable changed;
    bool ready = false;
};

riwo::awaitable<bool> consume(readiness &state)
{
    riwo::coro::unique_lock lock(state.mutex);
    co_await lock.lock();
    co_return co_await state.changed.wait_for(lock, 100ms, [&] {
        return state.ready;
    });
}

riwo::awaitable<void> produce(readiness &state)
{
    riwo::coro::unique_lock lock(state.mutex);
    co_await lock.lock();
    state.ready = true;
    lock.unlock();
    state.changed.notify_one();
}

int main(int argc, char **)
{
    asio::io_context context;
    readiness state;
    auto consumer = asio::co_spawn(context, consume(state), riwo::use_future);
    std::future<void> producer;

    if (argc == 1)
        producer = asio::co_spawn(context, produce(state), riwo::use_future);

    context.run();
    if (producer.valid())
        producer.get();
    std::cout << (consumer.get() ? "ready\n" : "deadline expired\n");
}
~~~

消费者在挂起前检查谓词，重新持锁后再次检查。生产者持同一把锁写入数据，再释放锁、发出通知。即使生产者先完成，消费者首次检查时也能看到保存下来的状态。

无谓词的定时等待报告本次等待是否由通知唤醒，带谓词的重载报告最终谓词值。超时后也要先重新取得锁才返回。发生竞争时，重新加锁可能晚于截止时间，这期间的状态变化也可能使谓词变真。应在谓词所用的锁保护下处理结果。

[条件变量示例](../../../examples/coro/condition_variable.cpp) · [定时等待实现](../../../riwo/coro/detail/condition_variable.h)

## 限制并发量并归还许可

~~~mermaid
flowchart TB
    Work["新任务"] --> Get{"取得许可？"}
    Get -->|是| Hold["作用域持有一个许可"]
    Get -->|超时| Busy["返回繁忙或延后"]
    Hold --> Finish["完成或因异常退出"]
    Finish --> Release["release"]
~~~

用当前可用的许可数构造 `basic_semaphore<N>`。任务取得许可后再消耗受限资源，并在各条退出路径归还一个许可。取得许可的时限只限制接纳过程。如果业务执行本身也有时限，另行设置执行期的定时或取消路径。

将下列自检程序链接 `Riwo::coro`。程序先占用两份许可，验证再次限时获取会超时，再归还一份并重新获取。只有两份许可都已归还时程序才会成功退出。正式使用时可让各任务独立持有这样的作用域对象。

~~~cpp
#include <riwo/coro.h>
#include <chrono>
#include <iostream>

using slots_t = riwo::coro::basic_semaphore<2>;
using namespace std::chrono_literals;

struct permit {
    explicit permit(slots_t &slots) : slots(slots) {}
    permit(const permit &) = delete;
    permit &operator=(const permit &) = delete;
    ~permit() { slots.release(); }
    slots_t &slots;
};

riwo::awaitable<int> check_admission(slots_t &slots)
{
    co_await slots.acquire();
    const permit first(slots);
    {
        co_await slots.acquire();
        const permit second(slots);
        if (co_await slots.try_acquire_for(5ms)) {
            const permit unexpected(slots);
            co_return 1;
        }
        std::cout << "admission timed out\n";
    }

    if (!co_await slots.try_acquire_for(50ms))
        co_return 2;
    const permit next(slots);
    std::cout << "permit acquired after release\n";
    co_return 0;
}

int main()
{
    riwo::io_context_t io;
    slots_t slots(2);
    auto done = asio::co_spawn(io, check_admission(slots), riwo::use_future);
    io.run();
    const auto result = done.get();
    return slots.count() == 2 ? result : 3;
}
~~~

运行 `semaphore` 示例，会看到六个独立调度的任务争用两份许可。最后一行是 `maximum concurrency = 2`。处理完完成事件后用 `done.get()` 观察结果，也可以在服务中用完成回调接收任务异常。

[并发信号量示例](../../../examples/coro/semaphore.cpp) · [共享互斥锁示例](../../../examples/coro/shared_mutex.cpp) · [信号量 API](../../../riwo/coro/semaphore.h)

## 切换执行器并收尾

- `goto_exec` 在指定执行器上恢复，`goto_thread` 在新建的原生线程上恢复，两者均返回原执行器。记录它，在访问原执行器独占的状态前切回去。反复运行阻塞任务时，可使用应用自己的线程池并限制积压。
- `coro::wait` 接入支持的 future、可连接线程和线程池。future 的结果可能抛异常。安排目标任务时，确认它能在等待方当前所持的锁条件下完成。
- 把临界区收敛到共享状态访问。面对可能挂起或运行用户代码的操作，按业务需要先释放锁，重新获取后校验状态。需要在整个异步操作期间占用资源时，可用信号量许可表示这段占用。
- 关闭时停止发起新任务，在互斥锁保护下更新关闭谓词，再通知等待者。使许可和锁的持有者完成并释放资源。用 future 或完成处理器等协程退出，再销毁同步对象并停止上下文。使用 detached 时，通过应用持有的状态跟踪收尾。

[执行器和 I/O 规则](io-model.md) · [协程设计](../detail/coroutines.md) · [可运行示例](../../../examples/README.md#coroutines)
