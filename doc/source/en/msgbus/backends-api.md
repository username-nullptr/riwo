A backend implements the message transport for one domain. Backend capabilities define which reliability and wildcard-subscription behavior the domain can provide. Local, UDP, shared-memory and D-Bus factories expose different process, host and platform scopes.

## Declarations <a name="declarations"></a>

### `riwo::msgbus` <a name="riwo-msgbus-api"></a>

#### `backend` <a name="backend"></a>

<!-- signature:riwo.msgbus.backend -->

Abstract transport interface owned by a domain. A backend must complete each initiated operation exactly once. Initiation, completion and delivery run on the supplied serial executor; `async_close()` cancels and drains outstanding operations.

#### `status_handler_t` <a name="status-handler-t"></a>

<!-- signature:riwo.msgbus.status-handler-t -->

Completes a backend operation with its final error code. Invoke the handler exactly once on the backend executor.

#### `start_handler_t` <a name="start-handler-t"></a>

<!-- signature:riwo.msgbus.start-handler-t -->

Completes backend startup with either an error or the capabilities supported by the opened transport.

#### `send_handler_t` <a name="send-handler-t"></a>

<!-- signature:riwo.msgbus.send-handler-t -->

Completes a publication with an error or the acknowledgement level reported by the backend.

#### `deliver_handler_t` <a name="deliver-handler-t"></a>

<!-- signature:riwo.msgbus.deliver-handler-t -->

Delivers an incoming message to the domain and returns an error if the domain cannot accept it.

#### `backend_diagnostic_t` <a name="backend-diagnostic-t"></a>

<!-- signature:riwo.msgbus.backend-diagnostic-t -->

Receives a backend diagnostic with an optional affected address and message ID. Diagnostics do not replace operation completion handlers.

#### `capabilities` <a name="capabilities"></a>

<!-- signature:riwo.msgbus.capabilities -->

Reports reliable-delivery support, the optional maximum payload size and wildcard-subscription support returned by `async_start()`.

#### `backend_context` <a name="backend-context"></a>

<!-- signature:riwo.msgbus.backend-context -->

Supplies a backend with its serial I/O executor, domain name, message-delivery callback and diagnostic callback.

#### `backend_ptr` <a name="backend-ptr"></a>

<!-- signature:riwo.msgbus.backend-ptr -->

Owns a backend implementation with `std::unique_ptr`.

The `backend_factory` alias used to create a fresh backend instance for each domain is documented with domain options and callbacks.

### `riwo::msgbus::backend` <a name="riwo-msgbus-backend-api"></a>

#### `backend()` <a name="backend.backend"></a>

<!-- signature:riwo.msgbus.backend.backend -->

The default constructor creates the interface base. A concrete backend usually relies on this constructor when deriving from `backend`.

#### `~backend()` <a name="backend.-backend"></a>

<!-- signature:riwo.msgbus.backend.-backend -->

The virtual destructor allows a backend implementation to be destroyed through `backend_ptr`.

#### `async_start` <a name="backend.async-start"></a>

<!-- signature:riwo.msgbus.backend.async-start -->

Starts the transport with its domain name, serial executor, delivery callback and diagnostics callback. Complete with the transport capabilities or an error.

#### `async_close` <a name="backend.async-close"></a>

<!-- signature:riwo.msgbus.backend.async-close -->

Stops the backend, cancels outstanding work and drains completions before reporting closure.

#### `async_publish` <a name="backend.async-publish"></a>

<!-- signature:riwo.msgbus.backend.async-publish -->

Sends one message with a requested reliability level and deadline options. The completion reports whether the backend accepted the publication.

#### `async_subscribe` <a name="backend.async-subscribe"></a>

<!-- signature:riwo.msgbus.backend.async-subscribe -->

Registers a topic with the transport. Backends advertising wildcard support also receive the special `*` or `#` domain-wide registration.

#### `async_unsubscribe` <a name="backend.async-unsubscribe"></a>

<!-- signature:riwo.msgbus.backend.async-unsubscribe -->

Removes a topic registration and completes on the backend executor.

### `riwo::msgbus::local` <a name="riwo-msgbus-local-api"></a>

#### `make_backend` <a name="local.make-backend"></a>

<!-- signature:riwo.msgbus.local.make-backend -->

Creates an in-process backend. It is useful when communicating between endpoints in one process and requires no network or external service.

### `riwo::msgbus::udp` <a name="riwo-msgbus-udp-api"></a>

#### `config` <a name="udp.config"></a>

<!-- signature:riwo.msgbus.udp.config -->

Configures IPv4 multicast group and port, interface selection, multicast behavior, datagram size, reassembly budgets and receive rate limits. Peers that communicate must use matching group and port settings.

#### `make_backend` <a name="udp.make-backend"></a>

<!-- signature:riwo.msgbus.udp.make-backend -->

Creates a UDP multicast backend with the supplied limits or the documented defaults. UDP confirms backend acceptance and does not provide subscriber-queue acknowledgement.

### `riwo::msgbus::shm` <a name="riwo-msgbus-shm-api"></a>

#### `config` <a name="shm.config"></a>

<!-- signature:riwo.msgbus.shm.config -->

Sets the maximum payload, power-of-two queue depth and polling interval for the shared-memory transport.

#### `available` <a name="shm.available"></a>

<!-- signature:riwo.msgbus.shm.available -->

Reports whether this build has a shared-memory implementation for the current platform. Check it before selecting the backend.

#### `make_backend` <a name="shm.make-backend"></a>

<!-- signature:riwo.msgbus.shm.make-backend -->

Creates a shared-memory backend. Peers in one domain must use matching payload limits and queue depths.

### `riwo::msgbus::dbus` <a name="riwo-msgbus-dbus-api"></a>

#### `bus_type` <a name="dbus.bus-type"></a>

<!-- signature:riwo.msgbus.dbus.bus-type -->

Choose the same bus for peers that should exchange messages.

#### `session` <a name="dbus.bus-type.session"></a>

<!-- signature:riwo.msgbus.dbus.bus-type.session -->

Selects the user session bus for a D-Bus backend.

#### `system` <a name="dbus.bus-type.system"></a>

<!-- signature:riwo.msgbus.dbus.bus-type.system -->

Selects the machine-wide system bus for a D-Bus backend.

#### `config` <a name="dbus.config"></a>

<!-- signature:riwo.msgbus.dbus.config -->

Selects the bus, caps payload size and sets the polling interval used when the bus has no ready I/O.

#### `available` <a name="dbus.available"></a>

<!-- signature:riwo.msgbus.dbus.available -->

Reports compile-time D-Bus support. Opening a D-Bus backend also requires a reachable selected bus.

#### `make_backend` <a name="dbus.make-backend"></a>

<!-- signature:riwo.msgbus.dbus.make-backend -->

Creates a D-Bus backend with the supplied bus and limits. The `RIWO_MSGBUS_DBUS_SUPPORT` CMake option controls whether the implementation is built.

## Workflow and boundaries <a name="behavior"></a>

Select a backend before opening its domain. Inspect the returned capabilities and choose a reliability level that the backend supports. Local is limited to one process, shared memory is limited to compatible peers on one host, UDP uses multicast on the selected network, and D-Bus depends on a local bus service. A build can omit optional backends, so use `available()` where the API provides it and handle backend startup errors.

## Errors <a name="errors"></a>

Backend startup and asynchronous operations report failures through their completion result. `async_close()` must still drain outstanding operations before it completes. Check `available()` before selecting optional shared-memory or D-Bus implementations, and handle startup errors when the selected transport cannot be opened.

## Related documentation <a name="related"></a>

- [Msgbus backends example](backends-example.md)
- [Msgbus local example](local-example.md)
- [Domains and participants](domain-participant-api.md)
