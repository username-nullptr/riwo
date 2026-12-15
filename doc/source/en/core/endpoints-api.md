`tcp_endpoint_wrapper` and `udp_endpoint_wrapper` make Asio endpoints easy to construct from an address, port, or address-selection value. The wrappers retain an endpoint by value and expose it through conversion, dereference, and arrow operators.

## Header and CMake {#header-and-cmake}

Include `<riwo/core/asio/endpoint.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Declarations {#declarations}

```cpp
riwo::tcp_endpoint_wrapper endpoint(riwo::ip_type::v4, 8080);
service.bind({riwo::ip_type::v4, 8080});
```

Address-only constructors use port zero. `ip_type::loopback` currently selects IPv4 loopback, including when used with a generic protocol wrapper.

See the [HTTP server example]({{page:http.example.server}}) and [WebSocket server example]({{page:websocket.example.server}}) for endpoint binding in context.

### Choose an IP address {#ip-address-selection}

#### `ip_type` {#ip-type}

{{signature:riwo.core.asio.ip-type}}

Selects the address used by the address-selection endpoint constructors. `v4` selects the IPv4 any-address, `v6` the IPv6 any-address, and `loopback` the IPv4 loopback address.

#### `v4` {#ip-type-v4}

{{signature:riwo.core.asio.ip-type-v4}}

Selects the IPv4 any-address.

#### `v6` {#ip-type-v6}

{{signature:riwo.core.asio.ip-type-v6}}

Selects the IPv6 any-address.

#### `loopback` {#ip-type-loopback}

{{signature:riwo.core.asio.ip-type-loopback}}

Selects the IPv4 loopback address.

### Endpoint types {#endpoint-types}

#### `basic_endpoint_wrapper<Protocol>` {#basic-endpoint-wrapper}

{{signature:riwo.core.asio.basic-endpoint-wrapper}}

Wraps an `asio::ip::basic_endpoint<Protocol>`. The public `value` member stores the endpoint. Constructors accept an address and optional port, an `ip_type` and optional port, or arguments accepted by the underlying endpoint.

#### `protocol_t` {#basic-endpoint-protocol-type}

{{signature:riwo.core.asio.basic-endpoint-protocol-type}}

Names the protocol template argument.

#### `endpoint_t` {#basic-endpoint-type}

{{signature:riwo.core.asio.basic-endpoint-type}}

Names the Asio endpoint type stored by the wrapper.

#### `tcp_endpoint_wrapper` {#tcp-endpoint-wrapper}

{{signature:riwo.core.asio.tcp-endpoint-wrapper}}

The TCP specialization of `basic_endpoint_wrapper`.

#### `udp_endpoint_wrapper` {#udp-endpoint-wrapper}

{{signature:riwo.core.asio.udp-endpoint-wrapper}}

The UDP specialization of `basic_endpoint_wrapper`.

### Construct an endpoint {#endpoint-constructors}

#### `Default constructor` {#basic-endpoint-default-constructor}

{{signature:riwo.core.asio.basic-endpoint-default-constructor}}

Default-constructs the underlying endpoint.

#### `Construct from address and port` {#basic-endpoint-address-port-constructor}

{{signature:riwo.core.asio.basic-endpoint-address-port-constructor}}

Parses the address and constructs the endpoint with the supplied port. The address must be valid for Asio's address parser.

#### `Construct from address` {#basic-endpoint-address-constructor}

{{signature:riwo.core.asio.basic-endpoint-address-constructor}}

Parses the address and uses port zero. Use the two-argument overload to select a listening or destination port.

#### `Construct from ip_type and port` {#basic-endpoint-ip-type-port-constructor}

{{signature:riwo.core.asio.basic-endpoint-ip-type-port-constructor}}

Uses the IPv4 any-address for `v4`, the IPv6 any-address for `v6`, and IPv4 loopback for `loopback`, then applies the supplied port.

#### `Construct from ip_type` {#basic-endpoint-ip-type-constructor}

{{signature:riwo.core.asio.basic-endpoint-ip-type-constructor}}

Selects the address using `type` and sets the port to zero.

#### `Forward endpoint constructor arguments` {#basic-endpoint-forwarding-constructor}

{{signature:riwo.core.asio.basic-endpoint-forwarding-constructor}}

Constructs the underlying endpoint from arguments accepted by `endpoint_t`. With two arguments, the second argument is converted to `uint16_t` before construction.

#### `Convert to endpoint_t &` {#basic-endpoint-mutable-conversion}

{{signature:riwo.core.asio.basic-endpoint-mutable-conversion}}

Provides mutable access to the stored endpoint through a reference conversion.

#### `Convert to const endpoint_t &` {#basic-endpoint-const-conversion}

{{signature:riwo.core.asio.basic-endpoint-const-conversion}}

Provides read-only access to the stored endpoint through a reference conversion.

#### `operator*` {#basic-endpoint-dereference}

{{signature:riwo.core.asio.basic-endpoint-dereference}}

Returns a mutable reference to the stored endpoint.

#### `operator->` {#basic-endpoint-arrow}

{{signature:riwo.core.asio.basic-endpoint-arrow}}

Returns a pointer to the stored endpoint, allowing endpoint member access with `->`.

## Behavior {#behavior}

The wrapper owns its `endpoint_t` value. Copying a wrapper copies the endpoint, and mutating the result of `operator*()`, `operator->()`, or the mutable reference conversion changes the value held by that wrapper. Use the const conversion when passing a read-only endpoint to an API that accepts `endpoint_t` directly.

The address constructors parse the supplied text with `asio::ip::make_address`. The `ip_type` constructors select an any-address for `v4` or `v6`, and the IPv4 loopback address for `loopback`. Constructors that omit a port use zero. The forwarding constructor delegates to `endpoint_t`; when it receives two arguments, Riwo converts the second argument to `uint16_t` first.

## Errors and constraints {#errors}

An invalid address string follows `asio::ip::make_address` error behavior and reports a `std::system_error`. The forwarding constructor inherits the accepted argument combinations and failure behavior of the underlying Asio endpoint. A two-argument forwarding call narrows its second argument to `uint16_t`, so validate values before construction when truncation would be incorrect.

## Related documentation {#related}

- {{page:http.example.server}}
- {{page:websocket.example.server}}
- {{page:api.core.execution-scheduling}}
