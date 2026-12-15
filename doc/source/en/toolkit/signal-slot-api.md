`riwo::toolkit::signal<Signature>` publishes a typed event to connected slots. Choose a slot mode according to where the callback should run and whether emission should wait for it.

- [Browse the signal and slot example]({{page:toolkit.example.signal-slot}})
- [Compare with observer notifications]({{page:api.toolkit.observer}})

## Header and CMake {#header-and-cmake}

Include `<riwo/toolkit/signal_slot.h>` and link the Toolkit component. All declarations on this page are in `riwo::toolkit`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS toolkit)
target_link_libraries(app PRIVATE Riwo::toolkit)
```

## Behavior {#behavior}

Signal emission invokes synchronous slots inline and schedules asynchronous slots on their selected executors. Backpressure mode waits for scheduled work to finish. Choose the mode and connection overload to match the callback's threading, lifetime, and completion requirements.

## Declarations {#declarations}

## Slot modes {#slot-modes}

### `slot_mode` {#slot-mode}

{{signature:riwo.toolkit.signal.slot-mode}}

Selects how a connected slot is invoked. `sync` calls it inline. `async` schedules it and lets signal emission continue. `backpressure` schedules it and waits for completion.

#### `slot_mode::sync` {#slot-mode-sync}

{{signature:riwo.toolkit.signal.slot-mode.sync}}

Runs the slot on the thread that emits the signal. Protect shared state when emissions can occur concurrently.

#### `slot_mode::async` {#slot-mode-async}

{{signature:riwo.toolkit.signal.slot-mode.async}}

Schedules the slot on its selected executor. Emission does not wait for the slot to finish.

#### `slot_mode::backpressure` {#slot-mode-backpressure}

{{signature:riwo.toolkit.signal.slot-mode.backpressure}}

Schedules the slot and waits for it to finish before the emitting call returns. This mode requires an executor that can make progress while the caller waits. It can deadlock when the caller blocks the executor's only worker.

## Argument conversion {#argument-conversion}

### `arg_converter<T, Tag>` {#arg-converter}

{{signature:riwo.toolkit.signal.arg-converter}}

Customizes conversion from a signal argument of type `T` to a slot parameter of type `Tag`. The default implementation permits conversions accepted by `std::is_convertible_v`.

#### `arg_converter::valid` {#arg-converter-valid}

{{signature:riwo.toolkit.signal.arg-converter.valid}}

Reports whether the default conversion is available. A specialization can provide a different value and conversion behavior.

### `arg_converter::tag_t` and `arg_converter::t_t` {#arg-converter-types}

#### `tag_t` {#arg-converter-tag-type}

{{signature:riwo.toolkit.signal.arg-converter.tag-type}}

The slot argument type after removing its reference qualifier. Its const qualification is retained.

#### `t_t` {#arg-converter-value-type}

{{signature:riwo.toolkit.signal.arg-converter.value-type}}

These aliases remove references from the destination type and remove cv-qualification and references from the source type, respectively.

### `arg_converter::convert()` overloads {#arg-converter-convert}

#### Const lvalue {#arg-converter-convert-const-lvalue}

{{signature:riwo.toolkit.signal.arg-converter.convert.const-lvalue}}

For matching underlying types, returns a const reference to the input. Otherwise constructs a converted value.

#### Rvalue {#arg-converter-convert-rvalue}

{{signature:riwo.toolkit.signal.arg-converter.convert.rvalue}}

For matching underlying types, forwards an rvalue reference. Otherwise converts the moved input to the target type.

#### Mutable lvalue {#arg-converter-convert-lvalue}

{{signature:riwo.toolkit.signal.arg-converter.convert.lvalue}}

The conversion functions accept const lvalues, rvalues, and mutable lvalues. Their availability is constrained by `valid`.

### `arg_convertible_v<T0, T1>` {#arg-convertible}

{{signature:riwo.toolkit.signal.arg-convertible}}

Provides a convenient compile-time query for the conversion defined by `arg_converter<T0, T1>`.

## Signal type {#signal-type}

### `signal_base<Derived, Func>` {#signal-base}

{{signature:riwo.toolkit.signal.signal-base}}

The CRTP base that stores signal connections and implements dispatch. `Func` is the signal's function signature, including its argument and return types.

### Type aliases {#signal-base-types}

#### `derived_t` {#signal-base-derived-type}

{{signature:riwo.toolkit.signal.signal-base.derived-type}}

Resolves the concrete signal type for the CRTP interface, including the default base when `Derived` is `void`.

#### `function_t` {#signal-base-function-type}

{{signature:riwo.toolkit.signal.signal-base.function-type}}

The function signature from which signal argument and return types are derived.

#### `func_traits_t` {#signal-base-function-traits}

{{signature:riwo.toolkit.signal.signal-base.function-traits}}

`derived_t` names the concrete CRTP type, `function_t` is the signal signature, and `func_traits_t` exposes its function traits.

### Construction and destruction {#signal-base-lifetime}

#### `signal_base()` {#signal-base-constructor}

{{signature:riwo.toolkit.signal.signal-base.constructor}}

Creates an empty signal. Connect slots before emitting the first notification.

#### `~signal_base()` {#signal-base-destructor}

{{signature:riwo.toolkit.signal.signal-base.destructor}}

The base owns the connection state shared by its concrete signal object. Destroying the signal releases its connections.

### Slot compatibility traits {#slot-compatibility}

#### `is_slot_v` {#signal-base-is-slot}

{{signature:riwo.toolkit.signal.signal-base.is-slot}}

Checks the mode, argument count and compatibility of the leading signal arguments consumed by a slot.

#### `is_global_slot_v` {#signal-base-is-global-slot}

{{signature:riwo.toolkit.signal.signal-base.is-global-slot}}

Requires a compatible slot that can be called without a member-function receiver.

#### `is_observer_v` {#signal-base-is-observer}

{{signature:riwo.toolkit.signal.signal-base.is-observer}}

Tests whether the receiver type is a shared pointer after removing reference and cv qualifiers.

#### `is_obj_slot_v` {#signal-base-is-object-slot}

{{signature:riwo.toolkit.signal.signal-base.is-object-slot}}

Checks slot compatibility with a shared receiver. A member slot must belong to the pointed-to class.

#### `is_global_slots_v` {#signal-base-is-global-slots}

{{signature:riwo.toolkit.signal.signal-base.is-global-slots}}

Requires every slot in the nonempty pack to be a compatible global slot for the selected mode.

#### `is_global_slots_def_v` {#signal-base-is-global-slots-default}

{{signature:riwo.toolkit.signal.signal-base.is-global-slots-default}}

Checks whether all slots support the same synchronous or asynchronous mode.

#### `is_obj_slots_v` {#signal-base-is-object-slots}

{{signature:riwo.toolkit.signal.signal-base.is-object-slots}}

Requires every slot to be compatible with the same shared receiver and the selected connection mode.

#### `is_obj_slots_def_v` {#signal-base-is-object-slots-default}

{{signature:riwo.toolkit.signal.signal-base.is-object-slots-default}}

These compile-time traits are used by the constrained connection overloads. A slot can accept a compatible prefix of the signal arguments. For `std::variant` and `std::any`, the slot parameter must be a contained or castable type. A synchronous slot cannot return an awaitable from a non-awaitable signal.

### Call compatibility trait {#call-compatibility}

#### `is_callable_v` {#signal-base-is-callable}

{{signature:riwo.toolkit.signal.signal-base.is-callable}}

`is_callable_v<Args...>` checks whether the signal signature can be called with the supplied argument types. `emit()` and `operator()` use this constraint.

## Connect slots {#connect}

The explicit overloads make the execution mode part of the call. One call can register multiple slots that satisfy the same compatibility requirements.

### Explicit mode for free functions and function objects {#signal-connect-mode}

{{signature:riwo.toolkit.signal.connect.mode}}

Use this overload for global callables when selecting `sync`, `async`, or `backpressure` explicitly.

### Explicit mode for shared objects {#signal-connect-object-mode}

{{signature:riwo.toolkit.signal.connect.object-mode}}

Pass a `std::shared_ptr` followed by member functions or other compatible callables. The signal stores a weak reference to the object, so it does not extend the object's lifetime.

### Explicit mode and executor for free functions and function objects {#signal-connect-executor-mode}

{{signature:riwo.toolkit.signal.connect.executor-mode}}

Use this overload with `async` or `backpressure` to choose the executor that runs the slots. It is unavailable with `sync`.

### Explicit mode and executor for shared objects {#signal-connect-object-executor-mode}

{{signature:riwo.toolkit.signal.connect.object-executor-mode}}

Pass the shared object, executor, and then the slots. The object is still weakly held.

### Default mode for free functions and function objects {#signal-connect-default}

{{signature:riwo.toolkit.signal.connect.default}}

For ordinary callbacks, the default is synchronous. When a non-awaitable signal connects an awaitable callback, the default selects asynchronous delivery. For an awaitable signal, an awaitable slot is awaited as part of emission.

### Default mode for shared objects {#signal-connect-object-default}

{{signature:riwo.toolkit.signal.connect.object-default}}

Uses the same default selection as the global-callable overload and stores a weak reference to the supplied object.

### Asynchronous mode with an explicit executor {#signal-connect-executor}

{{signature:riwo.toolkit.signal.connect.executor}}

Selects asynchronous delivery on the supplied executor. This overload is a shorthand for explicitly selecting `slot_mode::async`.

### Asynchronous mode for shared objects with an executor {#signal-connect-object-executor}

{{signature:riwo.toolkit.signal.connect.object-executor}}

Schedules compatible object slots on the supplied executor while holding the object weakly.

## Disconnect slots {#disconnect}

### Disconnect free functions or function objects {#signal-disconnect-slots}

{{signature:riwo.toolkit.signal.disconnect.slots}}

Removes matching global slots registered with the default mode selection.

### Disconnect selected slots on an object {#signal-disconnect-object-slots}

{{signature:riwo.toolkit.signal.disconnect.object-slots}}

Removes the matching slots for one shared object.

### Disconnect every slot {#signal-disconnect-all}

{{signature:riwo.toolkit.signal.disconnect.all}}

Removes all connections from this signal instance.

### Disconnect every slot on an object {#signal-disconnect-object}

{{signature:riwo.toolkit.signal.disconnect.object}}

Removes all connections associated with the supplied shared object.

An emission already in progress may hold a snapshot of the previous connections. A disconnection therefore affects subsequent snapshots and does not cancel a slot that has already been selected for invocation.

## Emit and block signals {#emit}

### `emit(args...)` {#signal-emit}

{{signature:riwo.toolkit.signal.emit}}

Publishes an event to the current connection set. For a non-awaitable signal, the call returns after synchronous slots finish, asynchronous slots are scheduled, and backpressure slots finish. For an awaitable signal, the returned awaitable completes after its connected slots complete.

### `operator()(args...)` {#signal-operator-call}

{{signature:riwo.toolkit.signal.operator-call}}

Provides call syntax for emitting a signal. Its behavior and return type match `emit()`.

### `block(bool)` {#signal-block}

{{signature:riwo.toolkit.signal.block}}

Suppresses emissions when called with `true`. Pass `false` to resume them. Blocking applies to this signal instance.

### `is_blocked()` {#signal-is-blocked}

{{signature:riwo.toolkit.signal.is-blocked}}

Reports whether emissions from this signal instance are currently suppressed.

## Ready-to-use alias {#alias}

### `signal<Func>` {#signal-alias}

{{signature:riwo.toolkit.signal.signal}}

Use this alias for an ordinary signal without defining a custom CRTP-derived type. For example, `signal<void(int, std::string_view)>` emits an integer and a string view.

## Example {#example}

The [signal and slot example]({{page:toolkit.example.signal-slot}}) connects a free function and a lambda, emits twice, and disconnects only the free-function slot between emissions. The first call reaches both slots. The second reaches only the lambda.

## Errors, threading, and lifetime {#errors}

The connection constraints reject incompatible slots at compile time. Passing an empty `std::shared_ptr` to an object connection or disconnection throws `riwo::invalid_argument`. A slot whose runtime `std::any` or `std::variant` value cannot be converted is skipped.

Synchronous slots run on the emitting thread. Asynchronous slots use their configured executor, or the default Riwo I/O context when none is supplied. Keep that context running until queued work completes. Backpressure can deadlock if the emitter blocks the only executor thread. Shared objects connected through `std::shared_ptr` are weakly held. Keep captured references, pointers, and views valid while a slot can still run, and synchronize state accessed by concurrent emissions.

For an awaitable signal, exceptions from slots are observed when the result of `emit()` is awaited. An asynchronous slot attached to a non-awaitable signal is scheduled independently, so its completion and exceptions are not reported through the emitting call.

## Related pages {#related}

- {{page:toolkit.example.signal-slot}}
- {{page:api.toolkit.observer}}
- {{page:api.toolkit.configuration}}
- {{page:module.toolkit}}
