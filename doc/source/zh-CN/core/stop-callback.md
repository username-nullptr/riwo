在指定停止状态收到首次请求时调用一个可调用对象。

## 头文件与 CMake <a name="header-and-cmake"></a>

```cpp
#include <riwo/core/jthread.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 详细说明 <a name="behavior"></a>

需要回调的整个期间都应保持登记对象存活。如果停止标记已经设置，构造函数可能在返回前直接调用回调。

启用 `RIWO_HAS_STD_JTHREAD` 时 SDK 引入标准库实现。下面的声明展示 Riwo 的兼容实现。

### 示例 <a name="example"></a>

```cpp
riwo::stop_source source;
bool notified = false;
riwo::stop_callback notify(source.get_token(), [&] { notified = true; });
source.request_stop();
```

## 错误与生命周期 <a name="errors"></a>

回调在请求线程或登记线程中同步执行。若异常逃出回调，程序将终止。等待回调结束时应避免持有回调需要的锁。

## 声明 <a name="declarations"></a>

### `riwo::stop_callback` <a name="stop-callback"></a>

<!-- signature:riwo.core.stop-callback.stop-callback -->

持有停止令牌的回调登记。回调必须能无参调用。登记对象不可复制或移动。

### `riwo::stop_callback::callback_type` <a name="callback-type"></a>

<!-- signature:riwo.core.stop-callback.callback-type -->

表示已保存的可调用对象类型。

### `stop_callback(const stop_token&, callback)` <a name="from-token"></a>

<!-- signature:riwo.core.stop-callback.from-token -->

共享令牌的状态并登记回调。如果该状态已经收到停止请求，构造时立即执行回调。

### `stop_callback(stop_token&&, callback)` <a name="from-rvalue"></a>

<!-- signature:riwo.core.stop-callback.from-rvalue -->

从令牌接管状态引用并登记传入的可调用对象。

### `riwo::stop_callback::~stop_callback` <a name="destroy"></a>

<!-- signature:riwo.core.stop-callback.destroy -->

注销仍在等待的回调。若另一个线程正在执行该回调，则等待该次调用返回。

### `stop_callback(stop_token, Callback)` <a name="deduction"></a>

<!-- signature:riwo.core.stop-callback.deduction -->

推导指引用退化后的回调类型作为存储类型。

## 参见 <a name="related"></a>

- [jthread 类](jthread.md)
- [stop_source 类](stop-source.md)
- [stop_token 类](stop-token.md)
