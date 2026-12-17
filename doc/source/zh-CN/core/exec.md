在调用线程上运行 Riwo 默认事件循环，返回 [`riwo::exit`](exit.md#exit) 指定的退出码。控制台程序可以用它启动默认执行器上已安排的回调或协程。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/core/execution.h>`，并链接已安装的 Core 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 函数声明 <a name="declarations"></a>

### `riwo::exec()` <a name="exec"></a>

<!-- signature:riwo.core.exec -->

在调用线程上运行默认上下文，直到事件循环返回。在 `main()` 中返回此结果，即可把退出码交给操作系统。

## 启动事件循环 <a name="behavior"></a>

先用 `riwo::post()` 将初始任务加入队列，再在负责运行任务的线程上调用 `riwo::exec()`。队列为空时，循环仍会等待新任务。程序准备结束时，由完成回调调用 `riwo::exit()`。

```cpp
#include <riwo/core/execution.h>
#include <iostream>

int main()
{
	riwo::post([] {
		std::cout << "The event loop is running\n";
		riwo::exit();
	});
	return riwo::exec();
}
```

程序打印一行后以状态码 `0` 退出。从 `main()` 返回 `exec()` 的结果，可以把循环的退出码传给操作系统。若要在同一循环中运行延时任务与周期任务，可运行 [Core 任务调度示例](execution.md)。

## 线程与生命周期 <a name="threading-and-lifetime"></a>

默认循环同一时刻只允许启动一次。`exec()` 会阻塞调用线程，在调用期间驱动默认上下文 `riwo::io_context()`。调用 `riwo::exit(code)` 可请求停止默认循环。

要在调用线程上驱动独立上下文 `ioc`，使用 [`exec(ioc)`](execution-scheduling-api.md#exec-context) 重载。它在所有任务完成后仍会等待新任务。调用 `ioc.stop()` 可请求停止该上下文。

保持回调引用的对象存活，直到回调不再使用它们。关闭时，让操作完成或请求取消，等需要处理的完成回调执行后再调用 `exit()`。如果循环运行在另一个线程上，等到 `exec()` 返回后才能确认循环已停止。留在队列中的回调可能在重新启动循环后执行。

## 返回值与异常 <a name="errors"></a>

`exec()` 返回 `riwo::exit(code)` 接收的整数。在默认循环的回调中再次调用 `exec()`，或在循环尚处于活动状态时从另一个线程调用，都会抛出 `riwo::runtime_error`。如果异常从事件处理函数逸出，它会传给 `exec()` 的调用者。Riwo 会在传递异常前清除活动状态，之后可以再次启动循环。

如果循环一直等待，检查用于停止循环的回调是否安排在正在运行的上下文中，以及它是否执行到了 `riwo::exit()`。

## 另请参阅 <a name="related"></a>

- [`riwo::exit`](exit.md#exit)
- [Core 事件循环函数](execution-api.md)
- [Core 如何调度任务](execution-model.md)
- [安排并停止 Core 任务](schedule-work.md)
