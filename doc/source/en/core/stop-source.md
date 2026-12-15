Request stop for one logical operation shared by multiple observers.

## Header and CMake {#header-and-cmake}

```cpp
#include <riwo/core/jthread.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Detailed description {#behavior}

Give workers a token from `get_token()` and retain a source in the controlling code. Copying a source gives another owner permission to request stop. A request persists in the state.

The SDK imports the standard-library type when `RIWO_HAS_STD_JTHREAD` is enabled. The declarations below describe Riwo’s fallback branch.

### Example {#example}

```cpp
riwo::stop_source source;
auto token = source.get_token();
bool first = source.request_stop();
bool observed = token.stop_requested();
```

## Errors and lifetime {#errors}

`request_stop()` can run user callbacks in the calling thread. Avoid holding locks that a callback may need.

## Declarations {#declarations}

### `riwo::nostopstate_t` {#nostopstate-type}

{{signature:riwo.core.stop-source.nostopstate-type}}

Tag type for creating a source with no stop state.

### `riwo::nostopstate_t::nostopstate_t` {#nostopstate-constructor}

{{signature:riwo.core.stop-source.nostopstate-constructor}}

Explicitly constructs the empty tag. The predefined object is `riwo::nostopstate`.

### `riwo::nostopstate` {#nostopstate}

{{signature:riwo.core.stop-source.nostopstate}}

Pass this tag to the `stop_source` constructor when no stop state is needed.

### `riwo::stop_source` {#stop-source}

{{signature:riwo.core.stop-source.stop-source}}

Copyable handle for requesting cooperative stop. Copies share the same state and request flag.

### `stop_source()` {#create}

{{signature:riwo.core.stop-source.create}}

Allocates a fresh stop state with no request pending.

### `stop_source(nostopstate_t)` {#create-empty}

{{signature:riwo.core.stop-source.create-empty}}

Creates an empty source. `request_stop()` returns false for this source.

### `stop_source(const stop_source&)` {#copy}

{{signature:riwo.core.stop-source.copy}}

Adds a source for the same stop state.

### `stop_source(stop_source&&)` {#move}

{{signature:riwo.core.stop-source.move}}

Transfers the stop state to the destination. The source becomes empty.

### `riwo::stop_source::~stop_source` {#destroy}

{{signature:riwo.core.stop-source.destroy}}

Releases this source. If the last source disappears before any request, observing tokens can no longer receive a request.

### `operator=(const stop_source&)` {#copy-assign}

{{signature:riwo.core.stop-source.copy-assign}}

Releases the old association and shares the other source’s state.

### `operator=(stop_source&&)` {#move-assign}

{{signature:riwo.core.stop-source.move-assign}}

Replaces the association by transferring the other source’s state.

### `riwo::stop_source::get_token` {#token}

{{signature:riwo.core.stop-source.token}}

Returns a token observing this stop state. An empty source produces an empty token.

### `riwo::stop_source::stop_possible` {#possible}

{{signature:riwo.core.stop-source.possible}}

Reports whether this source has a stop state.

### `riwo::stop_source::stop_requested` {#requested}

{{signature:riwo.core.stop-source.requested}}

Checks whether any source for this state has requested stop.

### `riwo::stop_source::request_stop` {#request}

{{signature:riwo.core.stop-source.request}}

Records the first request and invokes registered callbacks synchronously. Returns true for that first request and false for an empty source or a repeated request.

### `riwo::stop_source::swap` {#swap}

{{signature:riwo.core.stop-source.swap}}

Exchanges state associations, preserving requests already made.

### `riwo::operator==` {#equal}

{{signature:riwo.core.stop-source.equal}}

Tests whether two sources share a state or are both empty.

### `swap(stop_source&, stop_source&)` {#swap-free}

{{signature:riwo.core.stop-source.swap-free}}

Calls `left.swap(right)` to exchange stop sources.

## See also {#related}

- {{page:api.core.jthread}}
- {{page:api.core.stop-token}}
- {{page:api.core.stop-callback}}
