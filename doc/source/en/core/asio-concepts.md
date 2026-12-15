Use these constraints to accept an executor, a context, or an awaitable in a generic scheduling API.

## Header and CMake {#header-and-cmake}

```cpp
#include <riwo/core/asio/concepts.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Detailed description {#behavior}

Use `sched` at a forwarding-reference boundary and `match_sched` when an object must construct a specific native executor. `is_sched` is a type classification. The `sched` concept also requires an lvalue reference on its context branch.

### Example {#example}

```cpp
using job_t = riwo::awaitable<int>;
static_assert(riwo::concepts::awaitable<job_t>);
static_assert(riwo::concepts::awaitable_p<job_t&&>);
static_assert(std::is_same_v<riwo::awaitable_ret_t<job_t>, int>);
```

## Errors and lifetime {#errors}

A failed constraint removes the overload. Keep the execution context running for the duration of submitted work.

## Declarations {#declarations}

### `riwo::is_exec` {#is-exec}

{{signature:riwo.core.asio-concepts.is-exec}}

Recognizes an Asio execution executor supporting the blocking-never requirement, or an executor satisfying the legacy Asio trait.

### `riwo::is_exec::value` {#is-exec-value}

{{signature:riwo.core.asio-concepts.is-exec-value}}

The compile-time boolean result of `is_exec`.

### `riwo::is_exec_v` {#is-exec-v}

{{signature:riwo.core.asio-concepts.is-exec-v}}

Variable template exposing `is_exec::value` for the supplied template arguments.

### `riwo::is_exec_context` {#is-exec-context}

{{signature:riwo.core.asio-concepts.is-exec-context}}

Tests whether a reference to the supplied type converts to `asio::execution_context&`.

### `riwo::is_exec_context::value` {#is-exec-context-value}

{{signature:riwo.core.asio-concepts.is-exec-context-value}}

The compile-time boolean result of `is_exec_context`.

### `riwo::is_exec_context_v` {#is-exec-context-v}

{{signature:riwo.core.asio-concepts.is-exec-context-v}}

Variable template exposing `is_exec_context::value` for the supplied template arguments.

### `riwo::is_sched` {#is-sched}

{{signature:riwo.core.asio-concepts.is-sched}}

Accepts an executor or an execution context. The `sched` concept additionally checks the reference form of a context.

### `riwo::is_sched::value` {#is-sched-value}

{{signature:riwo.core.asio-concepts.is-sched-value}}

The compile-time boolean result of `is_sched`.

### `riwo::is_sched_v` {#is-sched-v}

{{signature:riwo.core.asio-concepts.is-sched-v}}

Variable template exposing `is_sched::value` for the supplied template arguments.

### `riwo::concepts::match_exec` {#match-exec}

{{signature:riwo.core.asio-concepts.match-exec}}

Tests whether both types are executors and the native executor can be constructed from a const reference to the supplied executor.

### `riwo::concepts::match_exec_context` {#match-exec-context}

{{signature:riwo.core.asio-concepts.match-exec-context}}

Tests whether a context supplies `get_executor()` with a result that can construct the native executor.

### `riwo::concepts::match_sched` {#match-sched}

{{signature:riwo.core.asio-concepts.match-sched}}

Accepts a compatible executor or a context whose executor can construct the native type.

### `riwo::concepts::exec` {#exec}

{{signature:riwo.core.asio-concepts.exec}}

Recognizes an Asio execution executor supporting the blocking-never requirement, or an executor satisfying the legacy Asio trait.

### `riwo::concepts::exec_context` {#exec-context}

{{signature:riwo.core.asio-concepts.exec-context}}

Tests whether a reference to the supplied type converts to `asio::execution_context&`.

### `riwo::concepts::sched` {#sched}

{{signature:riwo.core.asio-concepts.sched}}

Accepts an executor or an execution context passed by lvalue reference. A temporary context fails this constraint.

### `riwo::is_match_exec` {#is-match-exec}

{{signature:riwo.core.asio-concepts.is-match-exec}}

Tests whether both types are executors and the native executor can be constructed from a const reference to the supplied executor.

### `riwo::is_match_exec::value` {#is-match-exec-value}

{{signature:riwo.core.asio-concepts.is-match-exec-value}}

The compile-time boolean result of `is_match_exec`.

### `riwo::is_match_exec_v` {#is-match-exec-v}

{{signature:riwo.core.asio-concepts.is-match-exec-v}}

Variable template exposing `is_match_exec::value` for the supplied template arguments.

### `riwo::is_match_exec_context` {#is-match-exec-context}

{{signature:riwo.core.asio-concepts.is-match-exec-context}}

Tests whether a context supplies `get_executor()` with a result that can construct the native executor.

### `riwo::is_match_exec_context::value` {#is-match-exec-context-value}

{{signature:riwo.core.asio-concepts.is-match-exec-context-value}}

The compile-time boolean result of `is_match_exec_context`.

### `riwo::is_match_exec_context_v` {#is-match-exec-context-v}

{{signature:riwo.core.asio-concepts.is-match-exec-context-v}}

Variable template exposing `is_match_exec_context::value` for the supplied template arguments.

### `riwo::is_match_sched` {#is-match-sched}

{{signature:riwo.core.asio-concepts.is-match-sched}}

Accepts a compatible executor or a context whose executor can construct the native type.

### `riwo::is_match_sched::value` {#is-match-sched-value}

{{signature:riwo.core.asio-concepts.is-match-sched-value}}

The compile-time boolean result of `is_match_sched`.

### `riwo::is_match_sched_v` {#is-match-sched-v}

{{signature:riwo.core.asio-concepts.is-match-sched-v}}

Variable template exposing `is_match_sched::value` for the supplied template arguments.

### `riwo::awaitable` {#awaitable}

{{signature:riwo.core.asio-concepts.awaitable}}

Names `asio::awaitable<T>` with the Asio provider selected for this SDK.

### `riwo::is_awaitable` {#is-awaitable}

{{signature:riwo.core.asio-concepts.is-awaitable}}

Matches a specialization of `riwo::awaitable<T>`. Pass an unqualified type for an exact test.

### `riwo::is_awaitable_v` {#is-awaitable-v}

{{signature:riwo.core.asio-concepts.is-awaitable-v}}

Exposes the compile-time result of `is_awaitable<T>`.

### `riwo::concepts::awaitable` {#awaitable-concept}

{{signature:riwo.core.asio-concepts.awaitable-concept}}

Constrains `T` to an awaitable recognized by `is_awaitable_v<T>`.

### `riwo::concepts::awaitable_p` {#awaitable-p}

{{signature:riwo.core.asio-concepts.awaitable-p}}

Requires an rvalue reference and checks the awaitable type after removing cv and reference qualifiers.

### `riwo::concepts::awaitable_func` {#awaitable-func}

{{signature:riwo.core.asio-concepts.awaitable-func}}

Recognizes a functor with zero arguments whose return type is an awaitable.

### `riwo::awaitable_ret` {#awaitable-ret}

{{signature:riwo.core.asio-concepts.awaitable-ret}}

The specialization for `asio::awaitable<T>` exposes `T` through its nested `type`.

### `riwo::awaitable_ret_t` {#awaitable-ret-t}

{{signature:riwo.core.asio-concepts.awaitable-ret-t}}

Extracts the awaited result type, including `void`.

### `riwo::concepts::awaitable_ret_func` {#awaitable-ret-func}

{{signature:riwo.core.asio-concepts.awaitable-ret-func}}

Requires a zero-argument awaitable functor whose awaited result is exactly `RT`.

### `riwo::concepts::awaitable_void_func` {#awaitable-void-func}

{{signature:riwo.core.asio-concepts.awaitable-void-func}}

Checks `awaitable_ret_func<Func, void>`.

## See also {#related}

- {{page:api.core.execution-scheduling}}
- {{page:api.core.operation-token-concepts}}
- {{page:api.core.async-expected}}
