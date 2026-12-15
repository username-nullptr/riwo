`riwo::toolkit::observer<Signatures...>` routes a notification to receivers registered with a matching observer type and numeric ID. Each receiver can choose an executor for its callbacks.

- [Browse the observer example](observer-example.md)
- [Compare with signal and slot connections](signal-slot-api.md)

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/toolkit/observer.h>` and link the Toolkit component. All declarations on this page are in `riwo::toolkit`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS toolkit)
target_link_libraries(app PRIVATE Riwo::toolkit)
```

## Behavior <a name="behavior"></a>

Create a shared receiver, register its callbacks, then trigger the matching signature and ID. The registry copies callbacks before dispatching them on the receiver executor, so unregistering a receiver cannot retract work that has already been queued.

## Declarations <a name="declarations"></a>

## Observer types <a name="observer-types"></a>

### `basic_observer_base<Derived, Exec, Funcs...>` <a name="basic-observer-base"></a>

<!-- signature:riwo.toolkit.observer.basic-observer-base -->

Base class for receivers with one or more callback signatures. The concrete receiver type, `Exec` executor type, and signature pack form the registry key and callback set. Construct receivers through `make()` so `shared_from_this()` is available when callbacks are registered.

### Ownership and callback aliases <a name="observer-type-aliases"></a>

#### `ptr_t` <a name="observer-ptr-type"></a>

<!-- signature:riwo.toolkit.observer.ptr -->

A shared pointer to the concrete observer type returned by `make()`.

#### `callbacks_t` <a name="observer-callbacks-type"></a>

<!-- signature:riwo.toolkit.observer.callbacks -->

A tuple with one vector of registered callbacks for each declared function signature.

#### `callbacks_tuple_t` <a name="observer-callbacks-tuple-type"></a>

<!-- signature:riwo.toolkit.observer.callbacks-tuple -->

`ptr_t` is the owning pointer returned by `make()` and `on_triggered()`. `callbacks_t` stores a vector of callbacks for each signature. `callbacks_tuple_t` stores the callback function type for each signature.

### Executor aliases <a name="observer-executor-aliases"></a>

#### `executor_type` <a name="observer-executor-type"></a>

<!-- signature:riwo.toolkit.observer.executor-type -->

The executor type selected by the observer's `Exec` template argument.

#### `executor_t` <a name="observer-executor-alias"></a>

<!-- signature:riwo.toolkit.observer.executor -->

Both aliases refer to the selected executor type `Exec`.

#### Callback type and index trait <a name="observer-callback-type"></a>

<!-- signature:riwo.toolkit.observer.callback -->

Selects the `std::function` type at zero-based index `Idx` for registration with `on_triggered<Idx>()`.

#### `idx_valid_v` <a name="observer-index-valid"></a>

<!-- signature:riwo.toolkit.observer.index-valid -->

`callback_t<Idx>` selects the `std::function` type corresponding to a zero-based signature index. `idx_valid_v<Idx>` is true when that index is present in `Funcs...`.

### `basic_observer<Exec, Funcs...>` <a name="basic-observer"></a>

<!-- signature:riwo.toolkit.observer.basic-observer -->

Ready-to-use receiver alias with an explicit executor type.

### `observer_base<Derived, Funcs...>` <a name="observer-base"></a>

<!-- signature:riwo.toolkit.observer.observer-base -->

Base class alias that uses `asio::any_io_executor` for a custom receiver.

### `observer<Funcs...>` <a name="observer"></a>

<!-- signature:riwo.toolkit.observer.observer -->

Ready-to-use receiver alias using `asio::any_io_executor`. For example, `observer<void(int)>` accepts one integer notification at callback index `0`.

## Construct and register a receiver <a name="construction"></a>

### `basic_observer_base(id, exec)` <a name="observer-constructor"></a>

<!-- signature:riwo.toolkit.observer.constructor -->

Registers the concrete observer type, numeric `id`, and executor. When the executor type is compatible, the default argument uses `riwo::io_context()`. A custom executor type generally requires passing a matching executor explicitly.

### `~basic_observer_base()` <a name="observer-destructor"></a>

<!-- signature:riwo.toolkit.observer.destructor -->

Unregisters this receiver when it is destroyed. Any trigger that has already copied callbacks may still deliver those callbacks after unregistration.

### `make(args...)` <a name="observer-make"></a>

<!-- signature:riwo.toolkit.observer.make -->

Creates a receiver in a `std::shared_ptr` and forwards `args...` to its constructor. Use this factory before calling `on_triggered()` because callback registration uses `shared_from_this()`.

## Register and send notifications <a name="notification"></a>

### `on_triggered<Idx>(callback)` <a name="observer-on-triggered"></a>

<!-- signature:riwo.toolkit.observer.on-triggered -->

Appends a callback to the list for signature index `Idx` and returns the receiver's shared pointer so registrations can be chained. Register multiple callbacks at one index when each should receive the same matching notification.

### `trigger<Idx>(id, args...)` <a name="observer-trigger"></a>

<!-- signature:riwo.toolkit.observer.trigger -->

Notifies receivers of the same concrete observer type and numeric `id` at index `Idx`. `args...` must be accepted by the callback signature at that index. Calls with no registered match return silently.

The implementation snapshots the matching callbacks and copies the argument values before scheduling delivery. Supply copyable payloads. It releases the registry lock before invoking callbacks, so callback code can register or destroy receivers without running under that lock.

Ordinary callbacks run on the receiver's executor and their return values are discarded. A callback returning a Riwo awaitable is dispatched as a coroutine on that executor. An executor may run a dispatched callback inline when the current thread is already compatible with it.

### `get_executor()` <a name="observer-get-executor"></a>

<!-- signature:riwo.toolkit.observer.get-executor -->

Returns a copy of the executor registered for this receiver. Keep an explicitly supplied execution context alive and running until it has processed the callbacks scheduled on it.

## Receive a notification <a name="example"></a>

The [observer example](observer-example.md) creates a receiver with ID `1001`, registers callback index `0`, and posts a trigger with value `42`. The callback prints the value and stops the default event loop.

<!-- snippet:toolkit.observer.trigger -->
[`examples/toolkit/observer.cpp`](../../../../examples/toolkit/observer.cpp)
<!-- /snippet -->

## Errors, threading, and lifetime <a name="errors"></a>

An index outside the signature pack and an incompatible argument list fail at compile time. `trigger()` does nothing when no receiver matches both its concrete type and numeric ID. Calling `on_triggered()` on an object that is not owned by `std::shared_ptr` can throw `std::bad_weak_ptr`.

Callbacks are copied while the registry is locked and invoked after the lock is released. A receiver can be destroyed after that copy, so a callback already selected for delivery can still run. Keep captured references, pointers, and views valid until callbacks finish. Synchronize application state when callbacks can run concurrently on multiple executor threads.

## Related pages <a name="related"></a>

- [Toolkit observer example](observer-example.md)
- [Signals and slots](signal-slot-api.md)
- [Resolving typed configuration](configuration-api.md)
- [Toolkit Module](../modules/toolkit-index.md)
