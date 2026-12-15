请求停止 Riwo 默认事件循环，并设置 {{api:riwo.core.exec}} 的返回值。

## 头文件和 CMake {#header-and-cmake}

包含 `<riwo/core/execution.h>`，并链接已安装的 Core 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 函数声明 {#declarations}

### `riwo::exit(int code)` {#exit}

{{signature:riwo.core.exit}}

传入当前事件循环的退出码。省略 `code` 时使用零。

## 停止事件循环 {#behavior}

用 `code` 指定正在执行的 `riwo::exec()` 的返回值。默认值为 `0`。循环运行期间，第一次调用 `exit()` 决定本次退出码。在 `exec()` 启动前调用 `exit()` 不会为本次运行设置退出码。要在某个已排队的回调执行时停止循环，可以在进入 `exec()` 前安排这个回调。

```cpp
#include <riwo/core/execution.h>

int main()
{
	riwo::post([] {
		riwo::exit(7);
	});
	return riwo::exec();
}
```

回调返回后，`exec()` 返回 `7`，`main()` 将它作为进程退出状态。

## 线程与关闭顺序 {#threading-and-shutdown}

默认循环运行后，可以从回调或其他线程调用 `exit()`。它发出停止请求后即返回，无需等待 `exec()` 结束。已经在执行的回调可以继续运行。尚未执行的回调可能留在队列中，并在重新启动循环后执行。先让操作完成或请求取消，等需要处理的完成回调执行后再请求停止。共享对象应当保持存活，直到所有访问它们的回调都已执行完毕或被丢弃。

停止请求作用于 `riwo::io_context()`。如果任务由独立的 `io_context_t` 驱动，应在准备关闭时调用那个上下文的 `stop()`。

## 返回值 {#errors}

`exit()` 的返回类型为 `void`。在应用错误发生的位置处理错误，将选定的退出码传给 `exit()`，再从 `exec()` 的返回值读取该退出码。

## 另请参阅 {#related}

- {{api:riwo.core.exec}}
- {{page:api.core.execution}}
- {{page:core.schedule-work}}
- {{page:core.execution}}
