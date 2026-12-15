To retain data after a subscription callback returns, copy the `payload`. Copies share the underlying bytes. See [messages and publish receipts]({{page:api.msgbus.messaging}}) for the source address and message ID.

## Header and CMake {#header-and-cmake}

Include `<riwo/msgbus/message.h>`. For payloads alone, include `<riwo/msgbus/payload.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS msgbus)
target_link_libraries(app PRIVATE Riwo::msgbus)
```

## Views and ownership {#behavior}

The views returned by `bytes()` and `text()` borrow the payload storage. Keep an owner alive for as long as you use either view. In this example, the copied payload keeps all three bytes accessible after the message is destroyed.

```cpp
#include <riwo/msgbus/message.h>
#include <cassert>
#include <string>

int main()
{
	riwo::msgbus::payload retained;
	{
		riwo::msgbus::message item(
			{"factory", "state"}, {}, std::string("A\0B", 3));
		retained = item.payload();
	}

	const auto text = retained.text();
	assert(text.size() == 3);
	assert(text[1] == '\0');
}
```

## Declarations {#declarations}

### Address and acknowledgement {#members-address}

#### `address::operator<=>` {#address.move-assignment}

{{signature:riwo.msgbus.address.move-assignment}}

Compares `domain` first and then `topic` using the strings’ ordering. Two addresses are equal when both fields match.

#### `acknowledgement::backend_accepted` {#acknowledgement.backend-accepted}

{{signature:riwo.msgbus.acknowledgement.backend-accepted}}

The backend accepted the publication. This level gives no guarantee that a subscriber has queued or processed it.

#### `acknowledgement::subscribers_enqueued` {#acknowledgement.subscribers-enqueued}

{{signature:riwo.msgbus.acknowledgement.subscribers-enqueued}}

The backend confirms enqueueing for matching subscribers. A successful reliable publication on the local backend reports this level. The callbacks may still be pending.

### `riwo::msgbus::message` {#members-message}

#### `message()` {#message.message}

{{signature:riwo.msgbus.message.message}}

Creates an empty message with an empty source address, a zero-initialized ID and no payload bytes.

#### `message(address, message_id, std::string)` {#message.message.overload-2}

{{signature:riwo.msgbus.message.message.overload-2}}

Moves the string parameter into payload storage. Embedded nulls count toward the message size.

#### `message(address, message_id, std::vector<std::byte>)` {#message.message.overload-3}

{{signature:riwo.msgbus.message.message.overload-3}}

Moves the byte vector parameter into the payload. Pass an rvalue to transfer an existing vector without first copying it into the parameter.

#### `message(address, message_id, std::span<const std::byte>)` {#message.message.overload-4}

{{signature:riwo.msgbus.message.message.overload-4}}

Copies the selected bytes before returning. The caller can reuse the source buffer after construction.

#### `message(address, message_id, payload)` {#message.message.overload-5}

{{signature:riwo.msgbus.message.message.overload-5}}

Stores the supplied payload together with `source` and `id`. Passing an existing payload by copy shares its immutable bytes.

#### `message::bytes()` {#message.bytes}

{{signature:riwo.msgbus.message.bytes}}

Returns a read-only span of the stored payload. Copy the payload if the span must remain usable after the message is destroyed.

#### `message::text()` {#message.text}

{{signature:riwo.msgbus.message.text}}

Returns a string view over the same bytes as `bytes()`. Use its length when passing data that can contain null characters.

#### `message::payload()` {#message.payload}

{{signature:riwo.msgbus.message.payload}}

Returns a const reference to the payload member. `auto saved = item.payload()` creates a separate owner, while `const auto &saved` borrows the member.

### `riwo::msgbus::payload` {#members-payload}

#### `payload()` {#payload.payload}

{{signature:riwo.msgbus.payload.payload}}

Creates a payload whose `empty()` is true and whose views have length zero.

#### `payload(std::string)` {#payload.payload.overload-2}

{{signature:riwo.msgbus.payload.payload.overload-2}}

Takes the string parameter by value and moves a nonempty string into shared immutable storage. No encoding conversion occurs.

#### `payload(std::vector<std::byte>)` {#payload.payload.overload-3}

{{signature:riwo.msgbus.payload.payload.overload-3}}

Takes ownership of the byte vector parameter. Copying the resulting payload shares its storage.

#### `payload(std::span<const std::byte>)` {#payload.payload.overload-4}

{{signature:riwo.msgbus.payload.payload.overload-4}}

Copies the bytes in the supplied range. Use this overload for a temporary buffer or a subrange of a larger allocation.

#### `payload::bytes()` {#payload.bytes}

{{signature:riwo.msgbus.payload.bytes}}

Returns a read-only span covering exactly `size()` bytes. An empty payload yields an empty span.

#### `payload::text()` {#payload.text}

{{signature:riwo.msgbus.payload.text}}

Views the original bytes as characters without copying or validating their encoding. A terminating null is not required.

#### `payload::size()` {#payload.size}

{{signature:riwo.msgbus.payload.size}}

Returns the byte count. A multibyte character can contribute more than one byte.

#### `payload::empty()` {#payload.empty}

{{signature:riwo.msgbus.payload.empty}}

Returns `true` when `size()` is zero. A payload containing a single zero byte is nonempty.

#### `payload::operator==` {#payload.move-assignment}

{{signature:riwo.msgbus.payload.move-assignment}}

Compares byte sequences. Payloads with identical bytes compare equal even when they own different storage.

## Errors and lifetime {#errors}

Constructing a nonempty payload can throw if memory allocation fails. View access and payload comparisons are `noexcept`. Validate the bytes before parsing if the application protocol requires UTF-8. Check for publication errors before interpreting the acknowledgement in a receipt.

## See also {#related}

- {{page:api.msgbus.messaging}}
- {{page:api.msgbus.backends}}
- {{page:msgbus.publish-subscribe}}
