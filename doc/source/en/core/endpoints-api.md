`tcp_endpoint_wrapper` and `udp_endpoint_wrapper` make Asio endpoints easy to construct from an address, port, or address-selection value. The wrappers retain an endpoint by value and expose it through conversion, dereference, and arrow operators.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/core/asio/endpoint.h>` and link the Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Declarations <a name="declarations"></a>

```cpp
riwo::tcp_endpoint_wrapper endpoint(riwo::ip_type::v4, 8080);
service.bind({riwo::ip_type::v4, 8080});
```

Address-only constructors use port zero. `ip_type::loopback` currently selects IPv4 loopback, including when used with a generic protocol wrapper.

See the [HTTP server example](../http/server-example.md) and [WebSocket server example](../websocket/server-example.md) for endpoint binding in context.

### Choose an IP address <a name="ip-address-selection"></a>

#### `ip_type` <a name="ip-type"></a>

<!-- signature:riwo.core.asio.ip-type -->

Selects the address used by the address-selection endpoint constructors. `v4` selects the IPv4 any-address, `v6` the IPv6 any-address, and `loopback` the IPv4 loopback address.

#### `v4` <a name="ip-type-v4"></a>

<!-- signature:riwo.core.asio.ip-type-v4 -->

Selects the IPv4 any-address.

#### `v6` <a name="ip-type-v6"></a>

<!-- signature:riwo.core.asio.ip-type-v6 -->

Selects the IPv6 any-address.

#### `loopback` <a name="ip-type-loopback"></a>

<!-- signature:riwo.core.asio.ip-type-loopback -->

Selects the IPv4 loopback address.

### Endpoint types <a name="endpoint-types"></a>

#### `basic_endpoint_wrapper<Protocol>` <a name="basic-endpoint-wrapper"></a>

<!-- signature:riwo.core.asio.basic-endpoint-wrapper -->

Wraps an `asio::ip::basic_endpoint<Protocol>`. The public `value` member stores the endpoint. Constructors accept an address and optional port, an `ip_type` and optional port, or arguments accepted by the underlying endpoint.

#### `protocol_t` <a name="basic-endpoint-protocol-type"></a>

<!-- signature:riwo.core.asio.basic-endpoint-protocol-type -->

Names the protocol template argument.

#### `endpoint_t` <a name="basic-endpoint-type"></a>

<!-- signature:riwo.core.asio.basic-endpoint-type -->

Names the Asio endpoint type stored by the wrapper.

#### `tcp_endpoint_wrapper` <a name="tcp-endpoint-wrapper"></a>

<!-- signature:riwo.core.asio.tcp-endpoint-wrapper -->

The TCP specialization of `basic_endpoint_wrapper`.

#### `udp_endpoint_wrapper` <a name="udp-endpoint-wrapper"></a>

<!-- signature:riwo.core.asio.udp-endpoint-wrapper -->

The UDP specialization of `basic_endpoint_wrapper`.

### Construct an endpoint <a name="endpoint-constructors"></a>

#### `Default constructor` <a name="basic-endpoint-default-constructor"></a>

<!-- signature:riwo.core.asio.basic-endpoint-default-constructor -->

Default-constructs the underlying endpoint.

#### `Construct from address and port` <a name="basic-endpoint-address-port-constructor"></a>

<!-- signature:riwo.core.asio.basic-endpoint-address-port-constructor -->

Parses the address and constructs the endpoint with the supplied port. The address must be valid for Asio's address parser.

#### `Construct from address` <a name="basic-endpoint-address-constructor"></a>

<!-- signature:riwo.core.asio.basic-endpoint-address-constructor -->

Parses the address and uses port zero. Use the two-argument overload to select a listening or destination port.

#### `Construct from ip_type and port` <a name="basic-endpoint-ip-type-port-constructor"></a>

<!-- signature:riwo.core.asio.basic-endpoint-ip-type-port-constructor -->

Uses the IPv4 any-address for `v4`, the IPv6 any-address for `v6`, and IPv4 loopback for `loopback`, then applies the supplied port.

#### `Construct from ip_type` <a name="basic-endpoint-ip-type-constructor"></a>

<!-- signature:riwo.core.asio.basic-endpoint-ip-type-constructor -->

Selects the address using `type` and sets the port to zero.

#### `Forward endpoint constructor arguments` <a name="basic-endpoint-forwarding-constructor"></a>

<!-- signature:riwo.core.asio.basic-endpoint-forwarding-constructor -->

Constructs the underlying endpoint from arguments accepted by `endpoint_t`. With two arguments, the second argument is converted to `uint16_t` before construction.

#### `Convert to endpoint_t &` <a name="basic-endpoint-mutable-conversion"></a>

<!-- signature:riwo.core.asio.basic-endpoint-mutable-conversion -->

Provides mutable access to the stored endpoint through a reference conversion.

#### `Convert to const endpoint_t &` <a name="basic-endpoint-const-conversion"></a>

<!-- signature:riwo.core.asio.basic-endpoint-const-conversion -->

Provides read-only access to the stored endpoint through a reference conversion.

#### `operator*` <a name="basic-endpoint-dereference"></a>

<!-- signature:riwo.core.asio.basic-endpoint-dereference -->

Returns a mutable reference to the stored endpoint.

#### `operator->` <a name="basic-endpoint-arrow"></a>

<!-- signature:riwo.core.asio.basic-endpoint-arrow -->

Returns a pointer to the stored endpoint, allowing endpoint member access with `->`.

## Behavior <a name="behavior"></a>

The wrapper owns its `endpoint_t` value. Copying a wrapper copies the endpoint, and mutating the result of `operator*()`, `operator->()`, or the mutable reference conversion changes the value held by that wrapper. Use the const conversion when passing a read-only endpoint to an API that accepts `endpoint_t` directly.

The address constructors parse the supplied text with `asio::ip::make_address`. The `ip_type` constructors select an any-address for `v4` or `v6`, and the IPv4 loopback address for `loopback`. Constructors that omit a port use zero. The forwarding constructor delegates to `endpoint_t`; when it receives two arguments, Riwo converts the second argument to `uint16_t` first.

## Errors and constraints <a name="errors"></a>

An invalid address string follows `asio::ip::make_address` error behavior and reports a `std::system_error`. The forwarding constructor inherits the accepted argument combinations and failure behavior of the underlying Asio endpoint. A two-argument forwarding call narrows its second argument to `uint16_t`, so validate values before construction when truncation would be incorrect.

## Related documentation <a name="related"></a>

- [HTTP server example](../http/server-example.md)
- [WebSocket echo server example](../websocket/server-example.md)
- [Execution scheduling functions](execution-scheduling-api.md)
