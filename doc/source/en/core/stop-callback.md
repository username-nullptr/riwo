Invoke a callable when a particular stop state receives its first request.

## Header and CMake <a name="header-and-cmake"></a>

```cpp
#include <riwo/core/jthread.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Detailed description <a name="behavior"></a>

Keep the registration object in scope for as long as the callback is needed. When the stop flag is already set, construction may invoke the callable before it returns.

The SDK imports the standard-library type when `RIWO_HAS_STD_JTHREAD` is enabled. The declarations below describe Riwo’s fallback branch.

### Example <a name="example"></a>

```cpp
riwo::stop_source source;
bool notified = false;
riwo::stop_callback notify(source.get_token(), [&] { notified = true; });
source.request_stop();
```

## Errors and lifetime <a name="errors"></a>

The callback runs synchronously on the request or registration thread. An exception escaping the callback terminates the program. Avoid waiting for the callback while holding a lock it needs.

## Declarations <a name="declarations"></a>

### `riwo::stop_callback` <a name="stop-callback"></a>

<!-- signature:riwo.core.stop-callback.stop-callback -->

Owns a callback registration for a stop token. The callback must be invocable with no arguments. The registration cannot be copied or moved.

### `riwo::stop_callback::callback_type` <a name="callback-type"></a>

<!-- signature:riwo.core.stop-callback.callback-type -->

Names the stored callable type.

### `stop_callback(const stop_token&, callback)` <a name="from-token"></a>

<!-- signature:riwo.core.stop-callback.from-token -->

Registers the callback using a shared copy of the token’s state. Registration on a state already stopped invokes the callback immediately.

### `stop_callback(stop_token&&, callback)` <a name="from-rvalue"></a>

<!-- signature:riwo.core.stop-callback.from-rvalue -->

Takes the state reference from the token and registers the supplied callable.

### `riwo::stop_callback::~stop_callback` <a name="destroy"></a>

<!-- signature:riwo.core.stop-callback.destroy -->

Unregisters a pending callback. If another thread is executing it, waits for that invocation to return.

### `stop_callback(stop_token, Callback)` <a name="deduction"></a>

<!-- signature:riwo.core.stop-callback.deduction -->

The deduction guide stores a decayed callback type.

## See also <a name="related"></a>

- [jthread class](jthread.md)
- [stop_source class](stop-source.md)
- [stop_token class](stop-token.md)
