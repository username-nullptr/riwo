Observe a cooperative stop request through a lightweight shared handle.

## Header and CMake {#header-and-cmake}

```cpp
#include <riwo/core/jthread.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Detailed description {#behavior}

Use `stop_possible()` to determine whether an existing or future request can be observed. Use `stop_requested()` to test the actual request flag. A copy observes the same state.

The SDK imports the standard-library type when `RIWO_HAS_STD_JTHREAD` is enabled. The declarations below describe Riwo’s fallback branch.

### Example {#example}

```cpp
riwo::stop_token empty;
bool can_stop = empty.stop_possible();  // false
```

## Errors and lifetime {#errors}

A default-constructed token has no associated state. A token keeps its state alive but cannot issue requests.

## Declarations {#declarations}

### `riwo::stop_token` {#stop-token}

{{signature:riwo.core.stop-token.stop-token}}

A copyable view of shared stop state. A token observes requests and can register callbacks.

### `stop_token()` {#empty}

{{signature:riwo.core.stop-token.empty}}

Creates an empty token. Both state queries initially return false.

### `riwo::stop_token::~stop_token` {#destroy}

{{signature:riwo.core.stop-token.destroy}}

Releases this token’s reference to shared state.

### `stop_token(const stop_token&)` {#copy}

{{signature:riwo.core.stop-token.copy}}

Shares the source token’s state. A request will be visible through both tokens.

### `stop_token(stop_token&&)` {#move}

{{signature:riwo.core.stop-token.move}}

Transfers the state reference, leaving the source empty.

### `operator=(const stop_token&)` {#copy-assign}

{{signature:riwo.core.stop-token.copy-assign}}

Replaces the previous state reference with a shared copy of the source reference.

### `operator=(stop_token&&)` {#move-assign}

{{signature:riwo.core.stop-token.move-assign}}

Takes the source token’s state reference and releases the previous one.

### `riwo::stop_token::stop_requested` {#requested}

{{signature:riwo.core.stop-token.requested}}

Returns true once the shared state has recorded a stop request.

### `riwo::stop_token::stop_possible` {#possible}

{{signature:riwo.core.stop-token.possible}}

Returns true when a request has already been made or a source still exists for the associated state. An empty token returns false.

### `riwo::stop_token::swap` {#swap}

{{signature:riwo.core.stop-token.swap}}

Exchanges the two observed states.

### `riwo::operator==` {#equal}

{{signature:riwo.core.stop-token.equal}}

Compares state identity. Two empty tokens compare equal.

### `swap(stop_token&, stop_token&)` {#swap-free}

{{signature:riwo.core.stop-token.swap-free}}

Calls `left.swap(right)` to exchange token associations.

## See also {#related}

- {{page:api.core.jthread}}
- {{page:api.core.stop-source}}
- {{page:api.core.stop-callback}}
