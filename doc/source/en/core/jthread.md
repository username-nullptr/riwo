Run a worker that can observe a cooperative stop request and is joined when its owner goes out of scope.

## Header and CMake <a name="header-and-cmake"></a>

```cpp
#include <riwo/core/jthread.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Detailed description <a name="behavior"></a>

The worker chooses how to respond to a stop request. Poll the supplied token between units of work or use a callback to wake a blocked worker. The example explicitly requests stop and joins before leaving the scope.

The SDK imports the standard-library type when `RIWO_HAS_STD_JTHREAD` is enabled. The declarations below describe Riwo’s fallback branch.

### Example <a name="example"></a>

```cpp
riwo::jthread worker([](riwo::stop_token stop) {
	while( not stop.stop_requested() )
		std::this_thread::yield();
});
worker.request_stop();
worker.join();
```

## Errors and lifetime <a name="errors"></a>

A blocking operation that ignores the stop request can delay destruction indefinitely. Call `join()` or `detach()` only on a joinable object, and avoid joining a worker from itself.

## Declarations <a name="declarations"></a>

### `RIWO_HAS_STD_JTHREAD` <a name="has-std-jthread"></a>

<!-- signature:riwo.core.jthread.has-std-jthread -->

Set to 1 when the library feature test indicates `__cpp_lib_jthread >= 201911L`, otherwise 0, unless defined before inclusion.

### `riwo::jthread` <a name="jthread"></a>

<!-- signature:riwo.core.jthread.jthread -->

Owns a worker thread and an associated stop source. Destruction of a joinable worker requests stop and then joins it.

### `riwo::jthread::id` <a name="id"></a>

<!-- signature:riwo.core.jthread.id -->

The identifier type returned by `get_id()`.

### `riwo::jthread::native_handle_type` <a name="handle-type"></a>

<!-- signature:riwo.core.jthread.handle-type -->

The underlying implementation’s native handle type.

### `jthread(function, args...)` <a name="start"></a>

<!-- signature:riwo.core.jthread.start -->

Starts the callable with a stop token before the supplied arguments when that invocation is valid. Otherwise it calls the function with the supplied arguments alone.

### `jthread()` <a name="default"></a>

<!-- signature:riwo.core.jthread.default -->

Creates a non-joinable object with no worker.

### `riwo::jthread::~jthread` <a name="destroy"></a>

<!-- signature:riwo.core.jthread.destroy -->

For a joinable thread, requests stop and waits for completion. A detached worker runs independently.

### `jthread(jthread&&)` <a name="move"></a>

<!-- signature:riwo.core.jthread.move -->

Transfers the worker and stop source into the new object.

### `riwo::jthread::operator =` <a name="move-assign"></a>

<!-- signature:riwo.core.jthread.move-assign -->

Stops and joins any previous joinable worker before taking ownership of the other worker and source.

### `riwo::jthread::swap` <a name="swap"></a>

<!-- signature:riwo.core.jthread.swap -->

Exchanges thread handles and the associated stop sources together.

### `riwo::jthread::joinable` <a name="joinable"></a>

<!-- signature:riwo.core.jthread.joinable -->

Checks whether the object owns a thread that can be joined. This may remain true after the function has returned.

### `riwo::jthread::join` <a name="join"></a>

<!-- signature:riwo.core.jthread.join -->

Waits for the worker to finish. Call `request_stop()` first if the worker depends on a stop request to exit.

### `riwo::jthread::detach` <a name="detach"></a>

<!-- signature:riwo.core.jthread.detach -->

Releases ownership of the worker. Keep any objects accessed by the detached worker alive until it finishes.

### `riwo::jthread::get_id` <a name="get-id"></a>

<!-- signature:riwo.core.jthread.get-id -->

Returns the worker ID or the default thread ID if the object owns no worker.

### `riwo::jthread::native_handle` <a name="native-handle"></a>

<!-- signature:riwo.core.jthread.native-handle -->

Returns the underlying platform thread handle. Its use depends on the target platform.

### `riwo::jthread::get_stop_source` <a name="get-stop-source"></a>

<!-- signature:riwo.core.jthread.get-stop-source -->

Returns a source sharing the worker’s stop state. Other owners can use it to request stop.

### `riwo::jthread::get_stop_token` <a name="get-stop-token"></a>

<!-- signature:riwo.core.jthread.get-stop-token -->

Returns a token observing the worker’s stop state.

### `riwo::jthread::request_stop` <a name="stop"></a>

<!-- signature:riwo.core.jthread.stop -->

Requests cooperative stop. The first successful request returns true. Call `join()` separately if completion must be observed.

### `riwo::jthread::hardware_concurrency` <a name="hardware"></a>

<!-- signature:riwo.core.jthread.hardware -->

Returns the implementation’s estimate of supported concurrent threads. Zero means that an estimate is unavailable.

### `swap(jthread&, jthread&)` <a name="swap-free"></a>

<!-- signature:riwo.core.jthread.swap-free -->

Calls `left.swap(right)` to exchange both workers and their stop sources.

## See also <a name="related"></a>

- [stop_source class](stop-source.md)
- [stop_token class](stop-token.md)
- [stop_callback class](stop-callback.md)
