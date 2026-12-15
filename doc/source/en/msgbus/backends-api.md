A backend implements the message transport for one domain. Backend capabilities define which reliability and wildcard-subscription behavior the domain can provide. Local, UDP, shared-memory and D-Bus factories expose different process, host and platform scopes.

## Declarations {#declarations}

### `riwo::msgbus` {#riwo-msgbus-api}

#### `backend` {#backend}

{{signature:riwo.msgbus.backend}}

Abstract transport interface owned by a domain. A backend must complete each initiated operation exactly once. Initiation, completion and delivery run on the supplied serial executor; `async_close()` cancels and drains outstanding operations.

#### `status_handler_t` {#status-handler-t}

{{signature:riwo.msgbus.status-handler-t}}

Completes a backend operation with its final error code. Invoke the handler exactly once on the backend executor.

#### `start_handler_t` {#start-handler-t}

{{signature:riwo.msgbus.start-handler-t}}

Completes backend startup with either an error or the capabilities supported by the opened transport.

#### `send_handler_t` {#send-handler-t}

{{signature:riwo.msgbus.send-handler-t}}

Completes a publication with an error or the acknowledgement level reported by the backend.

#### `deliver_handler_t` {#deliver-handler-t}

{{signature:riwo.msgbus.deliver-handler-t}}

Delivers an incoming message to the domain and returns an error if the domain cannot accept it.

#### `backend_diagnostic_t` {#backend-diagnostic-t}

{{signature:riwo.msgbus.backend-diagnostic-t}}

Receives a backend diagnostic with an optional affected address and message ID. Diagnostics do not replace operation completion handlers.

#### `capabilities` {#capabilities}

{{signature:riwo.msgbus.capabilities}}

Reports reliable-delivery support, the optional maximum payload size and wildcard-subscription support returned by `async_start()`.

#### `backend_context` {#backend-context}

{{signature:riwo.msgbus.backend-context}}

Supplies a backend with its serial I/O executor, domain name, message-delivery callback and diagnostic callback.

#### `backend_ptr` {#backend-ptr}

{{signature:riwo.msgbus.backend-ptr}}

Owns a backend implementation with `std::unique_ptr`.

The `backend_factory` alias used to create a fresh backend instance for each domain is documented with domain options and callbacks.

### `riwo::msgbus::backend` {#riwo-msgbus-backend-api}

#### `backend()` {#backend.backend}

{{signature:riwo.msgbus.backend.backend}}

The default constructor creates the interface base. A concrete backend usually relies on this constructor when deriving from `backend`.

#### `~backend()` {#backend.-backend}

{{signature:riwo.msgbus.backend.-backend}}

The virtual destructor allows a backend implementation to be destroyed through `backend_ptr`.

#### `async_start` {#backend.async-start}

{{signature:riwo.msgbus.backend.async-start}}

Starts the transport with its domain name, serial executor, delivery callback and diagnostics callback. Complete with the transport capabilities or an error.

#### `async_close` {#backend.async-close}

{{signature:riwo.msgbus.backend.async-close}}

Stops the backend, cancels outstanding work and drains completions before reporting closure.

#### `async_publish` {#backend.async-publish}

{{signature:riwo.msgbus.backend.async-publish}}

Sends one message with a requested reliability level and deadline options. The completion reports whether the backend accepted the publication.

#### `async_subscribe` {#backend.async-subscribe}

{{signature:riwo.msgbus.backend.async-subscribe}}

Registers a topic with the transport. Backends advertising wildcard support also receive the special `*` or `#` domain-wide registration.

#### `async_unsubscribe` {#backend.async-unsubscribe}

{{signature:riwo.msgbus.backend.async-unsubscribe}}

Removes a topic registration and completes on the backend executor.

### `riwo::msgbus::local` {#riwo-msgbus-local-api}

#### `make_backend` {#local.make-backend}

{{signature:riwo.msgbus.local.make-backend}}

Creates an in-process backend. It is useful when communicating between endpoints in one process and requires no network or external service.

### `riwo::msgbus::udp` {#riwo-msgbus-udp-api}

#### `config` {#udp.config}

{{signature:riwo.msgbus.udp.config}}

Configures IPv4 multicast group and port, interface selection, multicast behavior, datagram size, reassembly budgets and receive rate limits. Peers that communicate must use matching group and port settings.

#### `make_backend` {#udp.make-backend}

{{signature:riwo.msgbus.udp.make-backend}}

Creates a UDP multicast backend with the supplied limits or the documented defaults. UDP confirms backend acceptance and does not provide subscriber-queue acknowledgement.

### `riwo::msgbus::shm` {#riwo-msgbus-shm-api}

#### `config` {#shm.config}

{{signature:riwo.msgbus.shm.config}}

Sets the maximum payload, power-of-two queue depth and polling interval for the shared-memory transport.

#### `available` {#shm.available}

{{signature:riwo.msgbus.shm.available}}

Reports whether this build has a shared-memory implementation for the current platform. Check it before selecting the backend.

#### `make_backend` {#shm.make-backend}

{{signature:riwo.msgbus.shm.make-backend}}

Creates a shared-memory backend. Peers in one domain must use matching payload limits and queue depths.

### `riwo::msgbus::dbus` {#riwo-msgbus-dbus-api}

#### `bus_type` {#dbus.bus-type}

{{signature:riwo.msgbus.dbus.bus-type}}

Choose the same bus for peers that should exchange messages.

#### `session` {#dbus.bus-type.session}

{{signature:riwo.msgbus.dbus.bus-type.session}}

Selects the user session bus for a D-Bus backend.

#### `system` {#dbus.bus-type.system}

{{signature:riwo.msgbus.dbus.bus-type.system}}

Selects the machine-wide system bus for a D-Bus backend.

#### `config` {#dbus.config}

{{signature:riwo.msgbus.dbus.config}}

Selects the bus, caps payload size and sets the polling interval used when the bus has no ready I/O.

#### `available` {#dbus.available}

{{signature:riwo.msgbus.dbus.available}}

Reports compile-time D-Bus support. Opening a D-Bus backend also requires a reachable selected bus.

#### `make_backend` {#dbus.make-backend}

{{signature:riwo.msgbus.dbus.make-backend}}

Creates a D-Bus backend with the supplied bus and limits. The `RIWO_MSGBUS_DBUS_SUPPORT` CMake option controls whether the implementation is built.

## Workflow and boundaries {#behavior}

Select a backend before opening its domain. Inspect the returned capabilities and choose a reliability level that the backend supports. Local is limited to one process, shared memory is limited to compatible peers on one host, UDP uses multicast on the selected network, and D-Bus depends on a local bus service. A build can omit optional backends, so use `available()` where the API provides it and handle backend startup errors.

## Errors {#errors}

Backend startup and asynchronous operations report failures through their completion result. `async_close()` must still drain outstanding operations before it completes. Check `available()` before selecting optional shared-memory or D-Bus implementations, and handle startup errors when the selected transport cannot be opened.

## Related documentation {#related}

- {{page:msgbus.backends}}
- {{page:msgbus.local}}
- {{page:api.msgbus.domain-participant}}
