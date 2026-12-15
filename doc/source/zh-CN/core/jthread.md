启动可观察停止请求的工作线程。持有它的对象离开作用域时会等待线程结束。

## 头文件与 CMake <a name="header-and-cmake"></a>

```cpp
#include <riwo/core/jthread.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 详细说明 <a name="behavior"></a>

由工作函数决定如何响应停止请求。可在工作单元之间检查令牌，也可通过回调唤醒等待中的线程。示例在离开作用域前显式请求停止并汇合。

启用 `RIWO_HAS_STD_JTHREAD` 时 SDK 引入标准库实现。下面的声明展示 Riwo 的兼容实现。

### 示例 <a name="example"></a>

```cpp
riwo::jthread worker([](riwo::stop_token stop) {
	while( not stop.stop_requested() )
		std::this_thread::yield();
});
worker.request_stop();
worker.join();
```

## 错误与生命周期 <a name="errors"></a>

若阻塞操作忽略停止请求，析构可能一直等待。只对可汇合对象调用 `join()` 或 `detach()`，并避免在线程中汇合自身。

## 声明 <a name="declarations"></a>

### `RIWO_HAS_STD_JTHREAD` <a name="has-std-jthread"></a>

<!-- signature:riwo.core.jthread.has-std-jthread -->

若包含头文件前未定义此宏，当 `__cpp_lib_jthread >= 201911L` 时取 1，否则取 0。

### `riwo::jthread` <a name="jthread"></a>

<!-- signature:riwo.core.jthread.jthread -->

持有工作线程及其停止源。销毁可汇合的工作线程对象时会先请求停止，再等待线程结束。

### `riwo::jthread::id` <a name="id"></a>

<!-- signature:riwo.core.jthread.id -->

`get_id()` 返回的标识符类型。

### `riwo::jthread::native_handle_type` <a name="handle-type"></a>

<!-- signature:riwo.core.jthread.handle-type -->

底层实现的原生句柄类型。

### `jthread(function, args...)` <a name="start"></a>

<!-- signature:riwo.core.jthread.start -->

若可在实参前加停止令牌调用工作函数，则以该方式启动；否则只传入原有实参。

### `jthread()` <a name="default"></a>

<!-- signature:riwo.core.jthread.default -->

创建没有工作线程、不可汇合的对象。

### `riwo::jthread::~jthread` <a name="destroy"></a>

<!-- signature:riwo.core.jthread.destroy -->

若线程可汇合，则请求停止并等待它结束。已分离的线程独立运行。

### `jthread(jthread&&)` <a name="move"></a>

<!-- signature:riwo.core.jthread.move -->

将工作线程和停止源转移到新对象中。

### `riwo::jthread::operator =` <a name="move-assign"></a>

<!-- signature:riwo.core.jthread.move-assign -->

若原工作线程可汇合，先请求它停止并等待其结束，再接管对方的工作线程和停止源。

### `riwo::jthread::swap` <a name="swap"></a>

<!-- signature:riwo.core.jthread.swap -->

同时交换线程句柄和对应的停止源。

### `riwo::jthread::joinable` <a name="joinable"></a>

<!-- signature:riwo.core.jthread.joinable -->

检查对象是否持有可汇合线程。工作函数返回后，此查询仍可能为真。

### `riwo::jthread::join` <a name="join"></a>

<!-- signature:riwo.core.jthread.join -->

等待工作线程结束。如果工作线程需要停止请求才能退出，应先调用 `request_stop()`。

### `riwo::jthread::detach` <a name="detach"></a>

<!-- signature:riwo.core.jthread.detach -->

放弃工作线程的所有权。被分离线程访问的对象要保持有效，直到线程结束。

### `riwo::jthread::get_id` <a name="get-id"></a>

<!-- signature:riwo.core.jthread.get-id -->

返回工作线程 ID，未持有线程时返回默认构造的线程 ID。

### `riwo::jthread::native_handle` <a name="native-handle"></a>

<!-- signature:riwo.core.jthread.native-handle -->

返回平台原生线程句柄，用法取决于目标平台。

### `riwo::jthread::get_stop_source` <a name="get-stop-source"></a>

<!-- signature:riwo.core.jthread.get-stop-source -->

返回共享工作线程停止状态的停止源。其他持有者可通过它请求停止。

### `riwo::jthread::get_stop_token` <a name="get-stop-token"></a>

<!-- signature:riwo.core.jthread.get-stop-token -->

返回观察工作线程停止状态的令牌。

### `riwo::jthread::request_stop` <a name="stop"></a>

<!-- signature:riwo.core.jthread.stop -->

请求协作停止。首次成功的请求返回真。若需等待工作结束，另行调用 `join()`。

### `riwo::jthread::hardware_concurrency` <a name="hardware"></a>

<!-- signature:riwo.core.jthread.hardware -->

返回实现估计的硬件并发线程数。零表示无法获得估计值。

### `swap(jthread&, jthread&)` <a name="swap-free"></a>

<!-- signature:riwo.core.jthread.swap-free -->

调用 `left.swap(right)` 交换工作线程和对应的停止源。

## 参见 <a name="related"></a>

- [stop_source 类](stop-source.md)
- [stop_token 类](stop-token.md)
- [stop_callback 类](stop-callback.md)
