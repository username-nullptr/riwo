为多个观察方共享的同一逻辑操作请求停止。

## 头文件与 CMake <a name="header-and-cmake"></a>

```cpp
#include <riwo/core/jthread.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 详细说明 <a name="behavior"></a>

向工作线程传递 `get_token()` 的结果，在控制方保留停止源。复制停止源后，另一个持有者也可请求停止。已发出的请求会保留在状态中。

启用 `RIWO_HAS_STD_JTHREAD` 时 SDK 引入标准库实现。下面的声明展示 Riwo 的兼容实现。

### 示例 <a name="example"></a>

```cpp
riwo::stop_source source;
auto token = source.get_token();
bool first = source.request_stop();
bool observed = token.stop_requested();
```

## 错误与生命周期 <a name="errors"></a>

`request_stop()` 可能在调用线程执行用户回调。请避免在调用时持有回调可能需要的锁。

## 声明 <a name="declarations"></a>

### `riwo::nostopstate_t` <a name="nostopstate-type"></a>

<!-- signature:riwo.core.stop-source.nostopstate-type -->

用于构造不关联停止状态的停止源的标签类型。

### `riwo::nostopstate_t::nostopstate_t` <a name="nostopstate-constructor"></a>

<!-- signature:riwo.core.stop-source.nostopstate-constructor -->

显式构造空标签，也可直接使用预定义对象 `riwo::nostopstate`。

### `riwo::nostopstate` <a name="nostopstate"></a>

<!-- signature:riwo.core.stop-source.nostopstate -->

无需停止状态时将此标签传给 `stop_source` 构造函数。

### `riwo::stop_source` <a name="stop-source"></a>

<!-- signature:riwo.core.stop-source.stop-source -->

用于发出协作停止请求的可复制句柄。副本共享状态和请求标记。

### `stop_source()` <a name="create"></a>

<!-- signature:riwo.core.stop-source.create -->

分配全新的停止状态，初始没有停止请求。

### `stop_source(nostopstate_t)` <a name="create-empty"></a>

<!-- signature:riwo.core.stop-source.create-empty -->

创建空停止源。此源的 `request_stop()` 返回假。

### `stop_source(const stop_source&)` <a name="copy"></a>

<!-- signature:riwo.core.stop-source.copy -->

为同一个停止状态增加一个停止源。

### `stop_source(stop_source&&)` <a name="move"></a>

<!-- signature:riwo.core.stop-source.move -->

将停止状态转移到目标对象。源对象变为空。

### `riwo::stop_source::~stop_source` <a name="destroy"></a>

<!-- signature:riwo.core.stop-source.destroy -->

释放当前源。若最后一个源在发出请求前销毁，观察该状态的令牌之后就无法收到请求。

### `operator=(const stop_source&)` <a name="copy-assign"></a>

<!-- signature:riwo.core.stop-source.copy-assign -->

释放原有的关联并共享另一停止源的状态。

### `operator=(stop_source&&)` <a name="move-assign"></a>

<!-- signature:riwo.core.stop-source.move-assign -->

转移另一停止源的状态以替换原有的关联。

### `riwo::stop_source::get_token` <a name="token"></a>

<!-- signature:riwo.core.stop-source.token -->

返回观察此状态的令牌。空停止源产生空令牌。

### `riwo::stop_source::stop_possible` <a name="possible"></a>

<!-- signature:riwo.core.stop-source.possible -->

报告此停止源是否关联停止状态。

### `riwo::stop_source::stop_requested` <a name="requested"></a>

<!-- signature:riwo.core.stop-source.requested -->

检查关联同一状态的任一停止源是否已请求停止。

### `riwo::stop_source::request_stop` <a name="request"></a>

<!-- signature:riwo.core.stop-source.request -->

记录首次请求并同步调用已登记的回调。首次请求返回真，空停止源或重复请求返回假。

### `riwo::stop_source::swap` <a name="swap"></a>

<!-- signature:riwo.core.stop-source.swap -->

交换关联的状态，保留已经发出的请求。

### `riwo::operator==` <a name="equal"></a>

<!-- signature:riwo.core.stop-source.equal -->

检查两个源是否共享状态，或是否都为空。

### `swap(stop_source&, stop_source&)` <a name="swap-free"></a>

<!-- signature:riwo.core.stop-source.swap-free -->

调用 `left.swap(right)` 交换停止源。

## 参见 <a name="related"></a>

- [jthread 类](jthread.md)
- [stop_token 类](stop-token.md)
- [stop_callback 类](stop-callback.md)
