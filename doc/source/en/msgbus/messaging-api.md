Use an `address` to select the domain and topic for a publication. A subscriber receives a `message` with the source address, message ID and payload. A publisher receives a `publish_receipt` describing the acknowledgement.

## Header and CMake {#header-and-cmake}

Include `<riwo/msgbus/payload.h>` for `payload` or `<riwo/msgbus/message.h>` for the other types below. Link the `msgbus` component from an installed Riwo package.

```cmake
find_package(Riwo REQUIRED COMPONENTS msgbus)
target_link_libraries(my_app PRIVATE Riwo::msgbus)
```

## Declarations {#declarations}

### `riwo::msgbus::payload` {#payload}

```cpp
payload() = default;
explicit payload(std::string data);
explicit payload(std::vector<std::byte> data);
explicit payload(std::span<const std::byte> data);

[[nodiscard]] std::span<const std::byte> bytes() const noexcept;

[[nodiscard]] std::string_view text() const noexcept;

[[nodiscard]] size_t size() const noexcept;
[[nodiscard]] bool empty() const noexcept;

[[nodiscard]] bool operator==(const payload &other) const noexcept;
```

`payload` stores a sequence of bytes. Constructing it from a span copies the input bytes. Copies of the constructed payload share its backing storage. `size()` counts bytes and `empty()` reports whether that count is zero. Equality compares the contents.

### `riwo::msgbus::address` {#address}

```cpp
struct address
{
	std::string domain {};
	std::string topic {};

	auto operator<=>(const address &other) const = default;
};
```

`domain` selects the registered bus and `topic` names the channel within it. With the simple publish API, `.topic = "device/status"` alone selects this topic in the default domain.

### `riwo::msgbus::message_id` {#message-id}

{{signature:riwo.msgbus.message-id}}

A message and its publish receipt use the same value type for their identifiers. To correlate a received message with a successful publish, compare the two `id` members.

### `riwo::msgbus::message` {#message}

```cpp
message() = default;
message(address sour, message_id identity, std::string data);
message(address sour, message_id identity, std::vector<std::byte> data);
message(address sour, message_id identity, std::span<const std::byte> data);
message(address sour, message_id identity, payload data);

[[nodiscard]] std::span<const std::byte> bytes() const noexcept;
[[nodiscard]] std::string_view text() const noexcept;

[[nodiscard]] const msgbus::payload &payload() const noexcept;

address source {};
message_id id {};
```

The constructors store the supplied address and ID in the public `source` and `id` members. `message_id` is an alias for `std::array<std::byte, 16>`. `bytes()` and `text()` view the stored payload. `payload()` returns a reference to the payload member.

### `riwo::msgbus::acknowledgement` {#acknowledgement}

{{signature:riwo.msgbus.acknowledgement}}

`backend_accepted` records that the backend accepted the publication. `subscribers_enqueued` records that delivery reached subscriber queues. Subscriber callbacks can still be pending at that point.

### `riwo::msgbus::publish_receipt` {#publish-receipt}

```cpp
struct publish_receipt
{
	message_id id{};
	acknowledgement confirmed = acknowledgement::backend_accepted;
};
```

`id` identifies the publication. Read `confirmed` on a successful publish to see the acknowledgement reported by the backend.

## Reading and retaining a message {#behavior}

To use a message after its callback returns, copy the message or its payload. Here the returned `payload` keeps the bytes alive even after the callback releases its `message`.

```cpp
riwo::msgbus::payload retain_body(const riwo::msgbus::message &received)
{
	return received.payload();
}
```

`text()` exposes the original bytes as a length-delimited string view. It preserves embedded zero bytes. Use `bytes()` when the content is binary. Both views borrow storage. Keep at least one owner of that storage alive while using the view.

## Interpreting the result {#errors}

Handle a publishing error before examining the receipt. A default-constructed receipt has a zero-initialized ID and `confirmed == acknowledgement::backend_accepted`. Use the result of the publish operation to establish success. The local backend can report `subscribers_enqueued` for a reliable publish, while UDP reports `backend_accepted`.

## See also {#related}

The [message and payload reference]({{page:api.msgbus.message-details}}) compares the constructor overloads and shows how to keep a view valid after the message is destroyed.

[Publish and subscribe with Msgbus]({{page:msgbus.publish-subscribe}}) walks through receiving a message. The [local example]({{page:msgbus.local}}) and [backend example]({{page:msgbus.backends}}) show how to choose delivery options and transports.
