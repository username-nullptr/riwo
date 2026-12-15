To retain data after a subscription callback returns, copy the `payload`. Copies share the underlying bytes. See [messages and publish receipts](messaging-api.md) for the source address and message ID.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/msgbus/message.h>`. For payloads alone, include `<riwo/msgbus/payload.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS msgbus)
target_link_libraries(app PRIVATE Riwo::msgbus)
```

## Views and ownership <a name="behavior"></a>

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

## Declarations <a name="declarations"></a>

### Address and acknowledgement <a name="members-address"></a>

#### `address::operator<=>` <a name="address.move-assignment"></a>

<!-- signature:riwo.msgbus.address.move-assignment -->

Compares `domain` first and then `topic` using the strings’ ordering. Two addresses are equal when both fields match.

#### `acknowledgement::backend_accepted` <a name="acknowledgement.backend-accepted"></a>

<!-- signature:riwo.msgbus.acknowledgement.backend-accepted -->

The backend accepted the publication. This level gives no guarantee that a subscriber has queued or processed it.

#### `acknowledgement::subscribers_enqueued` <a name="acknowledgement.subscribers-enqueued"></a>

<!-- signature:riwo.msgbus.acknowledgement.subscribers-enqueued -->

The backend confirms enqueueing for matching subscribers. A successful reliable publication on the local backend reports this level. The callbacks may still be pending.

### `riwo::msgbus::message` <a name="members-message"></a>

#### `message()` <a name="message.message"></a>

<!-- signature:riwo.msgbus.message.message -->

Creates an empty message with an empty source address, a zero-initialized ID and no payload bytes.

#### `message(address, message_id, std::string)` <a name="message.message.overload-2"></a>

<!-- signature:riwo.msgbus.message.message.overload-2 -->

Moves the string parameter into payload storage. Embedded nulls count toward the message size.

#### `message(address, message_id, std::vector<std::byte>)` <a name="message.message.overload-3"></a>

<!-- signature:riwo.msgbus.message.message.overload-3 -->

Moves the byte vector parameter into the payload. Pass an rvalue to transfer an existing vector without first copying it into the parameter.

#### `message(address, message_id, std::span<const std::byte>)` <a name="message.message.overload-4"></a>

<!-- signature:riwo.msgbus.message.message.overload-4 -->

Copies the selected bytes before returning. The caller can reuse the source buffer after construction.

#### `message(address, message_id, payload)` <a name="message.message.overload-5"></a>

<!-- signature:riwo.msgbus.message.message.overload-5 -->

Stores the supplied payload together with `source` and `id`. Passing an existing payload by copy shares its immutable bytes.

#### `message::bytes()` <a name="message.bytes"></a>

<!-- signature:riwo.msgbus.message.bytes -->

Returns a read-only span of the stored payload. Copy the payload if the span must remain usable after the message is destroyed.

#### `message::text()` <a name="message.text"></a>

<!-- signature:riwo.msgbus.message.text -->

Returns a string view over the same bytes as `bytes()`. Use its length when passing data that can contain null characters.

#### `message::payload()` <a name="message.payload"></a>

<!-- signature:riwo.msgbus.message.payload -->

Returns a const reference to the payload member. `auto saved = item.payload()` creates a separate owner, while `const auto &saved` borrows the member.

### `riwo::msgbus::payload` <a name="members-payload"></a>

#### `payload()` <a name="payload.payload"></a>

<!-- signature:riwo.msgbus.payload.payload -->

Creates a payload whose `empty()` is true and whose views have length zero.

#### `payload(std::string)` <a name="payload.payload.overload-2"></a>

<!-- signature:riwo.msgbus.payload.payload.overload-2 -->

Takes the string parameter by value and moves a nonempty string into shared immutable storage. No encoding conversion occurs.

#### `payload(std::vector<std::byte>)` <a name="payload.payload.overload-3"></a>

<!-- signature:riwo.msgbus.payload.payload.overload-3 -->

Takes ownership of the byte vector parameter. Copying the resulting payload shares its storage.

#### `payload(std::span<const std::byte>)` <a name="payload.payload.overload-4"></a>

<!-- signature:riwo.msgbus.payload.payload.overload-4 -->

Copies the bytes in the supplied range. Use this overload for a temporary buffer or a subrange of a larger allocation.

#### `payload::bytes()` <a name="payload.bytes"></a>

<!-- signature:riwo.msgbus.payload.bytes -->

Returns a read-only span covering exactly `size()` bytes. An empty payload yields an empty span.

#### `payload::text()` <a name="payload.text"></a>

<!-- signature:riwo.msgbus.payload.text -->

Views the original bytes as characters without copying or validating their encoding. A terminating null is not required.

#### `payload::size()` <a name="payload.size"></a>

<!-- signature:riwo.msgbus.payload.size -->

Returns the byte count. A multibyte character can contribute more than one byte.

#### `payload::empty()` <a name="payload.empty"></a>

<!-- signature:riwo.msgbus.payload.empty -->

Returns `true` when `size()` is zero. A payload containing a single zero byte is nonempty.

#### `payload::operator==` <a name="payload.move-assignment"></a>

<!-- signature:riwo.msgbus.payload.move-assignment -->

Compares byte sequences. Payloads with identical bytes compare equal even when they own different storage.

## Errors and lifetime <a name="errors"></a>

Constructing a nonempty payload can throw if memory allocation fails. View access and payload comparisons are `noexcept`. Validate the bytes before parsing if the application protocol requires UTF-8. Check for publication errors before interpreting the acknowledgement in a receipt.

## See also <a name="related"></a>

- [Message values and publish receipts](messaging-api.md)
- [Backends](backends-api.md)
- [Publish and subscribe with Msgbus](publish-subscribe.md)
