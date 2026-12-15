在泛型调度接口中使用这些约束，限定可传入的执行器、执行上下文或可等待类型。

## 头文件与 CMake <a name="header-and-cmake"></a>

```cpp
#include <riwo/core/asio/concepts.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 详细说明 <a name="behavior"></a>

接收转发引用的调度接口可用 `sched`。必须构造特定执行器类型时用 `match_sched`。`is_sched` 判断类型类别，`sched` 还要求上下文以左值引用传入。

### 示例 <a name="example"></a>

```cpp
using job_t = riwo::awaitable<int>;
static_assert(riwo::concepts::awaitable<job_t>);
static_assert(riwo::concepts::awaitable_p<job_t&&>);
static_assert(std::is_same_v<riwo::awaitable_ret_t<job_t>, int>);
```

## 错误与生命周期 <a name="errors"></a>

约束失败会排除相应重载。已提交的工作完成前，需让执行上下文持续运行。

## 声明 <a name="declarations"></a>

### `riwo::is_exec` <a name="is-exec"></a>

<!-- signature:riwo.core.asio-concepts.is-exec -->

识别支持 blocking-never 要求的 Asio 执行器以及满足旧式 Asio trait 的执行器。

### `riwo::is_exec::value` <a name="is-exec-value"></a>

<!-- signature:riwo.core.asio-concepts.is-exec-value -->

`is_exec` 的编译期布尔结果。

### `riwo::is_exec_v` <a name="is-exec-v"></a>

<!-- signature:riwo.core.asio-concepts.is-exec-v -->

用变量模板读取给定模板参数对应的 `is_exec::value`。

### `riwo::is_exec_context` <a name="is-exec-context"></a>

<!-- signature:riwo.core.asio-concepts.is-exec-context -->

检查给定类型的引用能否转换为 `asio::execution_context&`。

### `riwo::is_exec_context::value` <a name="is-exec-context-value"></a>

<!-- signature:riwo.core.asio-concepts.is-exec-context-value -->

`is_exec_context` 的编译期布尔结果。

### `riwo::is_exec_context_v` <a name="is-exec-context-v"></a>

<!-- signature:riwo.core.asio-concepts.is-exec-context-v -->

用变量模板读取给定模板参数对应的 `is_exec_context::value`。

### `riwo::is_sched` <a name="is-sched"></a>

<!-- signature:riwo.core.asio-concepts.is-sched -->

接受执行器或执行上下文。`sched` 概念还会检查上下文的引用形式。

### `riwo::is_sched::value` <a name="is-sched-value"></a>

<!-- signature:riwo.core.asio-concepts.is-sched-value -->

`is_sched` 的编译期布尔结果。

### `riwo::is_sched_v` <a name="is-sched-v"></a>

<!-- signature:riwo.core.asio-concepts.is-sched-v -->

用变量模板读取给定模板参数对应的 `is_sched::value`。

### `riwo::concepts::match_exec` <a name="match-exec"></a>

<!-- signature:riwo.core.asio-concepts.match-exec -->

检查两个类型是否都是执行器，并检查能否用传入执行器的常量引用构造目标执行器。

### `riwo::concepts::match_exec_context` <a name="match-exec-context"></a>

<!-- signature:riwo.core.asio-concepts.match-exec-context -->

检查执行上下文的 `get_executor()` 返回值能否用来构造目标执行器。

### `riwo::concepts::match_sched` <a name="match-sched"></a>

<!-- signature:riwo.core.asio-concepts.match-sched -->

接受兼容的执行器，或其执行器能构造目标类型的上下文。

### `riwo::concepts::exec` <a name="exec"></a>

<!-- signature:riwo.core.asio-concepts.exec -->

识别支持 blocking-never 要求的 Asio 执行器以及满足旧式 Asio trait 的执行器。

### `riwo::concepts::exec_context` <a name="exec-context"></a>

<!-- signature:riwo.core.asio-concepts.exec-context -->

检查给定类型的引用能否转换为 `asio::execution_context&`。

### `riwo::concepts::sched` <a name="sched"></a>

<!-- signature:riwo.core.asio-concepts.sched -->

接受执行器，或通过左值引用传入的执行上下文。临时上下文不满足此约束。

### `riwo::is_match_exec` <a name="is-match-exec"></a>

<!-- signature:riwo.core.asio-concepts.is-match-exec -->

检查两个类型是否都是执行器，并检查能否用传入执行器的常量引用构造目标执行器。

### `riwo::is_match_exec::value` <a name="is-match-exec-value"></a>

<!-- signature:riwo.core.asio-concepts.is-match-exec-value -->

`is_match_exec` 的编译期布尔结果。

### `riwo::is_match_exec_v` <a name="is-match-exec-v"></a>

<!-- signature:riwo.core.asio-concepts.is-match-exec-v -->

用变量模板读取给定模板参数对应的 `is_match_exec::value`。

### `riwo::is_match_exec_context` <a name="is-match-exec-context"></a>

<!-- signature:riwo.core.asio-concepts.is-match-exec-context -->

检查执行上下文的 `get_executor()` 返回值能否用来构造目标执行器。

### `riwo::is_match_exec_context::value` <a name="is-match-exec-context-value"></a>

<!-- signature:riwo.core.asio-concepts.is-match-exec-context-value -->

`is_match_exec_context` 的编译期布尔结果。

### `riwo::is_match_exec_context_v` <a name="is-match-exec-context-v"></a>

<!-- signature:riwo.core.asio-concepts.is-match-exec-context-v -->

用变量模板读取给定模板参数对应的 `is_match_exec_context::value`。

### `riwo::is_match_sched` <a name="is-match-sched"></a>

<!-- signature:riwo.core.asio-concepts.is-match-sched -->

接受兼容的执行器，或其执行器能构造目标类型的上下文。

### `riwo::is_match_sched::value` <a name="is-match-sched-value"></a>

<!-- signature:riwo.core.asio-concepts.is-match-sched-value -->

`is_match_sched` 的编译期布尔结果。

### `riwo::is_match_sched_v` <a name="is-match-sched-v"></a>

<!-- signature:riwo.core.asio-concepts.is-match-sched-v -->

用变量模板读取给定模板参数对应的 `is_match_sched::value`。

### `riwo::awaitable` <a name="awaitable"></a>

<!-- signature:riwo.core.asio-concepts.awaitable -->

当前 SDK 配置所选 Asio 提供方的 `asio::awaitable<T>` 别名。

### `riwo::is_awaitable` <a name="is-awaitable"></a>

<!-- signature:riwo.core.asio-concepts.is-awaitable -->

匹配 `riwo::awaitable<T>` 特化。按精确类型检查时传入不带限定符的类型。

### `riwo::is_awaitable_v` <a name="is-awaitable-v"></a>

<!-- signature:riwo.core.asio-concepts.is-awaitable-v -->

提供 `is_awaitable<T>` 的编译期结果。

### `riwo::concepts::awaitable` <a name="awaitable-concept"></a>

<!-- signature:riwo.core.asio-concepts.awaitable-concept -->

将 `T` 限定为 `is_awaitable_v<T>` 识别的可等待类型。

### `riwo::concepts::awaitable_p` <a name="awaitable-p"></a>

<!-- signature:riwo.core.asio-concepts.awaitable-p -->

必须是右值引用。移除 cv 和引用限定符之后，再检查是否为 awaitable。

### `riwo::concepts::awaitable_func` <a name="awaitable-func"></a>

<!-- signature:riwo.core.asio-concepts.awaitable-func -->

识别无参数且返回 awaitable 的函数对象。

### `riwo::awaitable_ret` <a name="awaitable-ret"></a>

<!-- signature:riwo.core.asio-concepts.awaitable-ret -->

`asio::awaitable<T>` 特化通过嵌套别名 `type` 提供 `T`。

### `riwo::awaitable_ret_t` <a name="awaitable-ret-t"></a>

<!-- signature:riwo.core.asio-concepts.awaitable-ret-t -->

提取等待后得到的结果类型，也支持 `void`。

### `riwo::concepts::awaitable_ret_func` <a name="awaitable-ret-func"></a>

<!-- signature:riwo.core.asio-concepts.awaitable-ret-func -->

要求无参函数对象返回 awaitable，且等待后的结果类型与 `RT` 完全一致。

### `riwo::concepts::awaitable_void_func` <a name="awaitable-void-func"></a>

<!-- signature:riwo.core.asio-concepts.awaitable-void-func -->

检查 `awaitable_ret_func<Func, void>`。

## 参见 <a name="related"></a>

- [执行调度函数](execution-scheduling-api.md)
- [完成令牌概念与 traits](operation-token-concepts-api.md)
- [异步结果适配器](async-expected.md)
