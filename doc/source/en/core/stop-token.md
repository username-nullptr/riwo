Observe a cooperative stop request through a lightweight shared handle.

## Header and CMake <a name="header-and-cmake"></a>

```cpp
#include <riwo/core/jthread.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Detailed description <a name="behavior"></a>

Use `stop_possible()` to determine whether an existing or future request can be observed. Use `stop_requested()` to test the actual request flag. A copy observes the same state.

The SDK imports the standard-library type when `RIWO_HAS_STD_JTHREAD` is enabled. The declarations below describe Riwo’s fallback branch.

### Example <a name="example"></a>

```cpp
riwo::stop_token empty;
bool can_stop = empty.stop_possible();  // false
```

## Errors and lifetime <a name="errors"></a>

A default-constructed token has no associated state. A token keeps its state alive but cannot issue requests.

## Declarations <a name="declarations"></a>

### `riwo::stop_token` <a name="stop-token"></a>

<!-- signature:riwo.core.stop-token.stop-token -->

A copyable view of shared stop state. A token observes requests and can register callbacks.

### `stop_token()` <a name="empty"></a>

<!-- signature:riwo.core.stop-token.empty -->

Creates an empty token. Both state queries initially return false.

### `riwo::stop_token::~stop_token` <a name="destroy"></a>

<!-- signature:riwo.core.stop-token.destroy -->

Releases this token’s reference to shared state.

### `stop_token(const stop_token&)` <a name="copy"></a>

<!-- signature:riwo.core.stop-token.copy -->

Shares the source token’s state. A request will be visible through both tokens.

### `stop_token(stop_token&&)` <a name="move"></a>

<!-- signature:riwo.core.stop-token.move -->

Transfers the state reference, leaving the source empty.

### `operator=(const stop_token&)` <a name="copy-assign"></a>

<!-- signature:riwo.core.stop-token.copy-assign -->

Replaces the previous state reference with a shared copy of the source reference.

### `operator=(stop_token&&)` <a name="move-assign"></a>

<!-- signature:riwo.core.stop-token.move-assign -->

Takes the source token’s state reference and releases the previous one.

### `riwo::stop_token::stop_requested` <a name="requested"></a>

<!-- signature:riwo.core.stop-token.requested -->

Returns true once the shared state has recorded a stop request.

### `riwo::stop_token::stop_possible` <a name="possible"></a>

<!-- signature:riwo.core.stop-token.possible -->

Returns true when a request has already been made or a source still exists for the associated state. An empty token returns false.

### `riwo::stop_token::swap` <a name="swap"></a>

<!-- signature:riwo.core.stop-token.swap -->

Exchanges the two observed states.

### `riwo::operator==` <a name="equal"></a>

<!-- signature:riwo.core.stop-token.equal -->

Compares state identity. Two empty tokens compare equal.

### `swap(stop_token&, stop_token&)` <a name="swap-free"></a>

<!-- signature:riwo.core.stop-token.swap-free -->

Calls `left.swap(right)` to exchange token associations.

## See also <a name="related"></a>

- [jthread class](jthread.md)
- [stop_source class](stop-source.md)
- [stop_callback class](stop-callback.md)
