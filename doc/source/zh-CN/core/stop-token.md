通过轻量的共享句柄观察协作停止请求。

## 头文件与 CMake <a name="header-and-cmake"></a>

```cpp
#include <riwo/core/jthread.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 详细说明 <a name="behavior"></a>

用 `stop_possible()` 检查是否能观察到已经发生或未来可能发生的请求。用 `stop_requested()` 查询实际标记。令牌副本观察同一个状态。

启用 `RIWO_HAS_STD_JTHREAD` 时 SDK 引入标准库实现。下面的声明展示 Riwo 的兼容实现。

### 示例 <a name="example"></a>

```cpp
riwo::stop_token empty;
bool can_stop = empty.stop_possible();  // false
```

## 错误与生命周期 <a name="errors"></a>

默认构造的令牌没有关联状态。令牌可保持状态存活，发起停止请求需要停止源。

## 声明 <a name="declarations"></a>

### `riwo::stop_token` <a name="stop-token"></a>

<!-- signature:riwo.core.stop-token.stop-token -->

可复制的共享停止状态观察句柄。可用它检查停止请求或注册回调。

### `stop_token()` <a name="empty"></a>

<!-- signature:riwo.core.stop-token.empty -->

创建空令牌，两种状态查询均返回假。

### `riwo::stop_token::~stop_token` <a name="destroy"></a>

<!-- signature:riwo.core.stop-token.destroy -->

释放本令牌对共享状态的引用。

### `stop_token(const stop_token&)` <a name="copy"></a>

<!-- signature:riwo.core.stop-token.copy -->

共享源令牌的状态。两者都能观察到该状态的停止请求。

### `stop_token(stop_token&&)` <a name="move"></a>

<!-- signature:riwo.core.stop-token.move -->

转移对状态的引用，源令牌变为空。

### `operator=(const stop_token&)` <a name="copy-assign"></a>

<!-- signature:riwo.core.stop-token.copy-assign -->

使用源令牌共享的状态引用替换原引用。

### `operator=(stop_token&&)` <a name="move-assign"></a>

<!-- signature:riwo.core.stop-token.move-assign -->

取得源令牌的状态引用并释放原引用。

### `riwo::stop_token::stop_requested` <a name="requested"></a>

<!-- signature:riwo.core.stop-token.requested -->

当共享状态已记录停止请求时返回真。

### `riwo::stop_token::stop_possible` <a name="possible"></a>

<!-- signature:riwo.core.stop-token.possible -->

状态已收到请求或仍有源关联此状态时返回真。空令牌返回假。

### `riwo::stop_token::swap` <a name="swap"></a>

<!-- signature:riwo.core.stop-token.swap -->

交换两个令牌观察的状态。

### `riwo::operator==` <a name="equal"></a>

<!-- signature:riwo.core.stop-token.equal -->

按关联状态的身份进行比较。两个空令牌相等。

### `swap(stop_token&, stop_token&)` <a name="swap-free"></a>

<!-- signature:riwo.core.stop-token.swap-free -->

调用 `left.swap(right)` 交换令牌关联的状态。

## 参见 <a name="related"></a>

- [jthread 类](jthread.md)
- [stop_source 类](stop-source.md)
- [stop_callback 类](stop-callback.md)
