Use these constraints to accept an executor, a context, or an awaitable in a generic scheduling API.

## Header and CMake <a name="header-and-cmake"></a>

```cpp
#include <riwo/core/asio/concepts.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Detailed description <a name="behavior"></a>

Use `sched` at a forwarding-reference boundary and `match_sched` when an object must construct a specific native executor. `is_sched` is a type classification. The `sched` concept also requires an lvalue reference on its context branch.

### Example <a name="example"></a>

```cpp
using job_t = riwo::awaitable<int>;
static_assert(riwo::concepts::awaitable<job_t>);
static_assert(riwo::concepts::awaitable_p<job_t&&>);
static_assert(std::is_same_v<riwo::awaitable_ret_t<job_t>, int>);
```

## Errors and lifetime <a name="errors"></a>

A failed constraint removes the overload. Keep the execution context running for the duration of submitted work.

## Declarations <a name="declarations"></a>

### `riwo::is_exec` <a name="is-exec"></a>

<!-- signature:riwo.core.asio-concepts.is-exec -->

Recognizes an Asio execution executor supporting the blocking-never requirement, or an executor satisfying the legacy Asio trait.

### `riwo::is_exec::value` <a name="is-exec-value"></a>

<!-- signature:riwo.core.asio-concepts.is-exec-value -->

The compile-time boolean result of `is_exec`.

### `riwo::is_exec_v` <a name="is-exec-v"></a>

<!-- signature:riwo.core.asio-concepts.is-exec-v -->

Variable template exposing `is_exec::value` for the supplied template arguments.

### `riwo::is_exec_context` <a name="is-exec-context"></a>

<!-- signature:riwo.core.asio-concepts.is-exec-context -->

Tests whether a reference to the supplied type converts to `asio::execution_context&`.

### `riwo::is_exec_context::value` <a name="is-exec-context-value"></a>

<!-- signature:riwo.core.asio-concepts.is-exec-context-value -->

The compile-time boolean result of `is_exec_context`.

### `riwo::is_exec_context_v` <a name="is-exec-context-v"></a>

<!-- signature:riwo.core.asio-concepts.is-exec-context-v -->

Variable template exposing `is_exec_context::value` for the supplied template arguments.

### `riwo::is_sched` <a name="is-sched"></a>

<!-- signature:riwo.core.asio-concepts.is-sched -->

Accepts an executor or an execution context. The `sched` concept additionally checks the reference form of a context.

### `riwo::is_sched::value` <a name="is-sched-value"></a>

<!-- signature:riwo.core.asio-concepts.is-sched-value -->

The compile-time boolean result of `is_sched`.

### `riwo::is_sched_v` <a name="is-sched-v"></a>

<!-- signature:riwo.core.asio-concepts.is-sched-v -->

Variable template exposing `is_sched::value` for the supplied template arguments.

### `riwo::concepts::match_exec` <a name="match-exec"></a>

<!-- signature:riwo.core.asio-concepts.match-exec -->

Tests whether both types are executors and the native executor can be constructed from a const reference to the supplied executor.

### `riwo::concepts::match_exec_context` <a name="match-exec-context"></a>

<!-- signature:riwo.core.asio-concepts.match-exec-context -->

Tests whether a context supplies `get_executor()` with a result that can construct the native executor.

### `riwo::concepts::match_sched` <a name="match-sched"></a>

<!-- signature:riwo.core.asio-concepts.match-sched -->

Accepts a compatible executor or a context whose executor can construct the native type.

### `riwo::concepts::exec` <a name="exec"></a>

<!-- signature:riwo.core.asio-concepts.exec -->

Recognizes an Asio execution executor supporting the blocking-never requirement, or an executor satisfying the legacy Asio trait.

### `riwo::concepts::exec_context` <a name="exec-context"></a>

<!-- signature:riwo.core.asio-concepts.exec-context -->

Tests whether a reference to the supplied type converts to `asio::execution_context&`.

### `riwo::concepts::sched` <a name="sched"></a>

<!-- signature:riwo.core.asio-concepts.sched -->

Accepts an executor or an execution context passed by lvalue reference. A temporary context fails this constraint.

### `riwo::is_match_exec` <a name="is-match-exec"></a>

<!-- signature:riwo.core.asio-concepts.is-match-exec -->

Tests whether both types are executors and the native executor can be constructed from a const reference to the supplied executor.

### `riwo::is_match_exec::value` <a name="is-match-exec-value"></a>

<!-- signature:riwo.core.asio-concepts.is-match-exec-value -->

The compile-time boolean result of `is_match_exec`.

### `riwo::is_match_exec_v` <a name="is-match-exec-v"></a>

<!-- signature:riwo.core.asio-concepts.is-match-exec-v -->

Variable template exposing `is_match_exec::value` for the supplied template arguments.

### `riwo::is_match_exec_context` <a name="is-match-exec-context"></a>

<!-- signature:riwo.core.asio-concepts.is-match-exec-context -->

Tests whether a context supplies `get_executor()` with a result that can construct the native executor.

### `riwo::is_match_exec_context::value` <a name="is-match-exec-context-value"></a>

<!-- signature:riwo.core.asio-concepts.is-match-exec-context-value -->

The compile-time boolean result of `is_match_exec_context`.

### `riwo::is_match_exec_context_v` <a name="is-match-exec-context-v"></a>

<!-- signature:riwo.core.asio-concepts.is-match-exec-context-v -->

Variable template exposing `is_match_exec_context::value` for the supplied template arguments.

### `riwo::is_match_sched` <a name="is-match-sched"></a>

<!-- signature:riwo.core.asio-concepts.is-match-sched -->

Accepts a compatible executor or a context whose executor can construct the native type.

### `riwo::is_match_sched::value` <a name="is-match-sched-value"></a>

<!-- signature:riwo.core.asio-concepts.is-match-sched-value -->

The compile-time boolean result of `is_match_sched`.

### `riwo::is_match_sched_v` <a name="is-match-sched-v"></a>

<!-- signature:riwo.core.asio-concepts.is-match-sched-v -->

Variable template exposing `is_match_sched::value` for the supplied template arguments.

### `riwo::awaitable` <a name="awaitable"></a>

<!-- signature:riwo.core.asio-concepts.awaitable -->

Names `asio::awaitable<T>` with the Asio provider selected for this SDK.

### `riwo::is_awaitable` <a name="is-awaitable"></a>

<!-- signature:riwo.core.asio-concepts.is-awaitable -->

Matches a specialization of `riwo::awaitable<T>`. Pass an unqualified type for an exact test.

### `riwo::is_awaitable_v` <a name="is-awaitable-v"></a>

<!-- signature:riwo.core.asio-concepts.is-awaitable-v -->

Exposes the compile-time result of `is_awaitable<T>`.

### `riwo::concepts::awaitable` <a name="awaitable-concept"></a>

<!-- signature:riwo.core.asio-concepts.awaitable-concept -->

Constrains `T` to an awaitable recognized by `is_awaitable_v<T>`.

### `riwo::concepts::awaitable_p` <a name="awaitable-p"></a>

<!-- signature:riwo.core.asio-concepts.awaitable-p -->

Requires an rvalue reference and checks the awaitable type after removing cv and reference qualifiers.

### `riwo::concepts::awaitable_func` <a name="awaitable-func"></a>

<!-- signature:riwo.core.asio-concepts.awaitable-func -->

Recognizes a functor with zero arguments whose return type is an awaitable.

### `riwo::awaitable_ret` <a name="awaitable-ret"></a>

<!-- signature:riwo.core.asio-concepts.awaitable-ret -->

The specialization for `asio::awaitable<T>` exposes `T` through its nested `type`.

### `riwo::awaitable_ret_t` <a name="awaitable-ret-t"></a>

<!-- signature:riwo.core.asio-concepts.awaitable-ret-t -->

Extracts the awaited result type, including `void`.

### `riwo::concepts::awaitable_ret_func` <a name="awaitable-ret-func"></a>

<!-- signature:riwo.core.asio-concepts.awaitable-ret-func -->

Requires a zero-argument awaitable functor whose awaited result is exactly `RT`.

### `riwo::concepts::awaitable_void_func` <a name="awaitable-void-func"></a>

<!-- signature:riwo.core.asio-concepts.awaitable-void-func -->

Checks `awaitable_ret_func<Func, void>`.

## See also <a name="related"></a>

- [Execution scheduling functions](execution-scheduling-api.md)
- [Completion token concepts and traits](operation-token-concepts-api.md)
- [Asynchronous result adapters](async-expected.md)
