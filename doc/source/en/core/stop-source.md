Request stop for one logical operation shared by multiple observers.

## Header and CMake <a name="header-and-cmake"></a>

```cpp
#include <riwo/core/jthread.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Detailed description <a name="behavior"></a>

Give workers a token from `get_token()` and retain a source in the controlling code. Copying a source gives another owner permission to request stop. A request persists in the state.

The SDK imports the standard-library type when `RIWO_HAS_STD_JTHREAD` is enabled. The declarations below describe Riwo’s fallback branch.

### Example <a name="example"></a>

```cpp
riwo::stop_source source;
auto token = source.get_token();
bool first = source.request_stop();
bool observed = token.stop_requested();
```

## Errors and lifetime <a name="errors"></a>

`request_stop()` can run user callbacks in the calling thread. Avoid holding locks that a callback may need.

## Declarations <a name="declarations"></a>

### `riwo::nostopstate_t` <a name="nostopstate-type"></a>

<!-- signature:riwo.core.stop-source.nostopstate-type -->

Tag type for creating a source with no stop state.

### `riwo::nostopstate_t::nostopstate_t` <a name="nostopstate-constructor"></a>

<!-- signature:riwo.core.stop-source.nostopstate-constructor -->

Explicitly constructs the empty tag. The predefined object is `riwo::nostopstate`.

### `riwo::nostopstate` <a name="nostopstate"></a>

<!-- signature:riwo.core.stop-source.nostopstate -->

Pass this tag to the `stop_source` constructor when no stop state is needed.

### `riwo::stop_source` <a name="stop-source"></a>

<!-- signature:riwo.core.stop-source.stop-source -->

Copyable handle for requesting cooperative stop. Copies share the same state and request flag.

### `stop_source()` <a name="create"></a>

<!-- signature:riwo.core.stop-source.create -->

Allocates a fresh stop state with no request pending.

### `stop_source(nostopstate_t)` <a name="create-empty"></a>

<!-- signature:riwo.core.stop-source.create-empty -->

Creates an empty source. `request_stop()` returns false for this source.

### `stop_source(const stop_source&)` <a name="copy"></a>

<!-- signature:riwo.core.stop-source.copy -->

Adds a source for the same stop state.

### `stop_source(stop_source&&)` <a name="move"></a>

<!-- signature:riwo.core.stop-source.move -->

Transfers the stop state to the destination. The source becomes empty.

### `riwo::stop_source::~stop_source` <a name="destroy"></a>

<!-- signature:riwo.core.stop-source.destroy -->

Releases this source. If the last source disappears before any request, observing tokens can no longer receive a request.

### `operator=(const stop_source&)` <a name="copy-assign"></a>

<!-- signature:riwo.core.stop-source.copy-assign -->

Releases the old association and shares the other source’s state.

### `operator=(stop_source&&)` <a name="move-assign"></a>

<!-- signature:riwo.core.stop-source.move-assign -->

Replaces the association by transferring the other source’s state.

### `riwo::stop_source::get_token` <a name="token"></a>

<!-- signature:riwo.core.stop-source.token -->

Returns a token observing this stop state. An empty source produces an empty token.

### `riwo::stop_source::stop_possible` <a name="possible"></a>

<!-- signature:riwo.core.stop-source.possible -->

Reports whether this source has a stop state.

### `riwo::stop_source::stop_requested` <a name="requested"></a>

<!-- signature:riwo.core.stop-source.requested -->

Checks whether any source for this state has requested stop.

### `riwo::stop_source::request_stop` <a name="request"></a>

<!-- signature:riwo.core.stop-source.request -->

Records the first request and invokes registered callbacks synchronously. Returns true for that first request and false for an empty source or a repeated request.

### `riwo::stop_source::swap` <a name="swap"></a>

<!-- signature:riwo.core.stop-source.swap -->

Exchanges state associations, preserving requests already made.

### `riwo::operator==` <a name="equal"></a>

<!-- signature:riwo.core.stop-source.equal -->

Tests whether two sources share a state or are both empty.

### `swap(stop_source&, stop_source&)` <a name="swap-free"></a>

<!-- signature:riwo.core.stop-source.swap-free -->

Calls `left.swap(right)` to exchange stop sources.

## See also <a name="related"></a>

- [jthread class](jthread.md)
- [stop_token class](stop-token.md)
- [stop_callback class](stop-callback.md)
