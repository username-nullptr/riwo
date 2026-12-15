Use the incremental hash classes when input arrives in pieces, and use the one-shot HMAC functions when a message must be authenticated with a key. The hash objects accept both byte spans and text views, so choose the overload that represents the bytes you intend to process.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/crypto/sha1.h>`, `<riwo/crypto/sha256.h>`, or `<riwo/crypto/hmac_sha256.h>` and link Crypto.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS crypto)
target_link_libraries(app PRIVATE Riwo::crypto)
```

## Declarations <a name="declarations"></a>

### Byte span input type <a name="byte-span"></a>

#### `span_t<Size>` <a name="span-type"></a>

<!-- signature:riwo.crypto.span-t -->

An immutable byte span used by binary overloads. The span borrows its storage, so keep the buffer alive through the call. The default extent is dynamic, which accepts buffers of different sizes.

### SHA-1 <a name="sha1"></a>

#### `sha1` <a name="sha1-class"></a>

<!-- signature:riwo.crypto.sha1 -->

Maintains an incremental SHA-1 computation. The class owns its internal state and supports copying that state to continue two independent computations from the same prefix.

#### `sha1(text)` <a name="sha1-text-constructor"></a>

<!-- signature:riwo.crypto.sha1.construct-text -->

Creates a hash and appends the bytes represented by `text`. The view's length is used, so embedded null bytes are included.

#### `sha1()` <a name="sha1-constructor"></a>

<!-- signature:riwo.crypto.sha1.construct -->

Creates an empty incremental hash. Append all message bytes before calling `finalize()`.

#### Copy constructor <a name="sha1-copy-constructor"></a>

<!-- signature:riwo.crypto.sha1.copy-construct -->

Copies the current internal state so the destination can continue hashing independently.

#### Move constructor <a name="sha1-move-constructor"></a>

<!-- signature:riwo.crypto.sha1.move-construct -->

Transfers the current hash state to the destination object.

#### Destructor <a name="sha1-destructor"></a>

<!-- signature:riwo.crypto.sha1.destroy -->

Releases the hash state owned by this object.

#### Copy assignment <a name="sha1-copy-assign"></a>

<!-- signature:riwo.crypto.sha1.copy-assign -->

Replaces this object's state with a copy of `other`.

#### Move assignment <a name="sha1-move-assign"></a>

<!-- signature:riwo.crypto.sha1.move-assign -->

Transfers the state from `other` and returns this object by reference.

#### Append one byte <a name="sha1-append-byte"></a>

<!-- signature:riwo.crypto.sha1.append-byte -->

Appends the byte value itself. Use this overload when the input is already represented as one `uint8_t`.

#### Append one character <a name="sha1-append-char"></a>

<!-- signature:riwo.crypto.sha1.append-char -->

Converts the character to `uint8_t` and appends that single byte. This does not encode a Unicode code point.

#### Append a pointer and length <a name="sha1-append-pointer"></a>

<!-- signature:riwo.crypto.sha1.append-pointer -->

Reads `size` bytes from `data` during the call. The pointer must refer to at least that many readable bytes. The implementation rejects a null pointer.

#### Append a byte span <a name="sha1-append-span"></a>

<!-- signature:riwo.crypto.sha1.append-span -->

Use this overload for binary data. The span is borrowed only for the duration of the call.

#### Append text <a name="sha1-append-text"></a>

<!-- signature:riwo.crypto.sha1.append-text -->

Hashes the exact bytes in the view. It does not interpret or normalize text encoding.

#### `operator+=(uint8_t)` <a name="sha1-append-operators"></a>

<!-- signature:riwo.crypto.sha1.plus-byte -->

Appends one byte to the hash state. The operator returns `void`.

#### `operator+=(char)` <a name="sha1-plus-char"></a>

<!-- signature:riwo.crypto.sha1.plus-char -->

Converts the character to `uint8_t` before appending it.

#### `operator+=(span_t<>)` <a name="sha1-plus-span"></a>

<!-- signature:riwo.crypto.sha1.plus-span -->

Appends the bytes in the borrowed span. The span's buffer must be valid for the duration of the call.

#### `operator+=(std::string_view)` <a name="sha1-plus-text"></a>

<!-- signature:riwo.crypto.sha1.plus-text -->

Appends the exact bytes in the text view. An empty view adds no data.

These operators append the same input forms as `append()`. Use `append()` when chaining the returned `sha1&` is useful.

#### `finalize()` <a name="sha1-finalize"></a>

<!-- signature:riwo.crypto.sha1.finalize -->

Completes padding and length encoding for the current message. Call it once after the final input, then read an encoding with `hex()` or `base64()`.

#### `hex(upper_case)` <a name="sha1-hex"></a>

<!-- signature:riwo.crypto.sha1.hex -->

Returns the 20-byte digest as 40 hexadecimal characters. The default uses uppercase letters; pass `false` for lowercase.

#### `base64()` <a name="sha1-base64"></a>

<!-- signature:riwo.crypto.sha1.base64 -->

Returns the digest bytes encoded as standard Base64.

### SHA-256 <a name="sha256"></a>

#### `sha256` <a name="sha256-class"></a>

<!-- signature:riwo.crypto.sha256 -->

Maintains an incremental SHA-256 computation. `digest()`, `hex()`, and `base64()` compute from a snapshot, so querying the digest does not finalize or mutate the original object.

#### `sha256::block_size` <a name="sha256-constants"></a>

<!-- signature:riwo.crypto.sha256.block-size -->

The 64-byte SHA-256 processing block size.

#### `sha256::digest_size` <a name="sha256-digest-size"></a>

<!-- signature:riwo.crypto.sha256.digest-size -->

The SHA-256 output size, 32 bytes.

#### `sha256::digest_t` <a name="sha256-digest-type"></a>

<!-- signature:riwo.crypto.sha256.digest-type -->

The owning fixed-size array used for raw SHA-256 digest bytes.

#### `sha256(span_t<>)` <a name="sha256-constructors"></a>

<!-- signature:riwo.crypto.sha256.construct-span -->

Creates an incremental hash and immediately appends the borrowed input bytes.

#### `sha256(std::string_view)` <a name="sha256-text-constructor"></a>

<!-- signature:riwo.crypto.sha256.construct-text -->

Creates an incremental hash and immediately appends the view's encoded bytes.

#### `sha256()` <a name="sha256-default-constructor"></a>

<!-- signature:riwo.crypto.sha256.construct-default -->

Creates the incremental hash state for an empty message.

#### Copy constructor <a name="sha256-copy-constructor"></a>

<!-- signature:riwo.crypto.sha256.construct-copy -->

Creates an independent copy of the current hash state.

#### Move constructor <a name="sha256-move-constructor"></a>

<!-- signature:riwo.crypto.sha256.construct-move -->

Transfers the current hash state to the destination object.

#### Destructor <a name="sha256-destructor"></a>

<!-- signature:riwo.crypto.sha256.destroy -->

Releases the hash state owned by this object.

#### Copy assignment <a name="sha256-copy-assign"></a>

<!-- signature:riwo.crypto.sha256.copy-assign -->

Replaces this object's state with a copy of `other`.

#### Move assignment <a name="sha256-move-assign"></a>

<!-- signature:riwo.crypto.sha256.move-assign -->

Transfers the state from `other` and returns this object by reference.

#### `append(uint8_t)` <a name="sha256-append"></a>

<!-- signature:riwo.crypto.sha256.append-byte -->

Declares single-byte append. The missing definition causes a link error when called.

#### `append(char)` <a name="sha256-append-char"></a>

<!-- signature:riwo.crypto.sha256.append-char -->

Declares single-character append. The missing definition causes a link error when called.

#### `append(const void*, size_t)` <a name="sha256-append-pointer"></a>

<!-- signature:riwo.crypto.sha256.append-pointer -->

Declares append from a pointer and byte count. The missing definition causes a link error when called.

#### `append(span_t<>)` <a name="sha256-append-span"></a>

<!-- signature:riwo.crypto.sha256.append-span -->

Appends bytes from the supplied span and returns the hash by reference.

#### `append(std::string_view)` <a name="sha256-append-text"></a>

<!-- signature:riwo.crypto.sha256.append-text -->

Appends the exact encoded bytes of the text view and returns the hash by reference.

The header also declares the byte, character, and pointer-and-size overloads above, but the current `sha256.cpp` defines only the span and text `append()` overloads. Calling one of the other declared `append()` overloads currently fails at link time. Use the span or text overload until the missing definitions are supplied.

#### `operator+=(uint8_t)` <a name="sha256-append-operators"></a>

<!-- signature:riwo.crypto.sha256.plus-byte -->

Declares single-byte append with a `void` return. The missing definition causes a link error when called.

#### `operator+=(char)` <a name="sha256-plus-char"></a>

<!-- signature:riwo.crypto.sha256.plus-char -->

Declares single-character append with a `void` return. The missing definition causes a link error when called.

#### `operator+=(span_t<>)` <a name="sha256-plus-span"></a>

<!-- signature:riwo.crypto.sha256.plus-span -->

Declares span append with a `sha256&` return. The missing definition causes a link error when called.

#### `operator+=(std::string_view)` <a name="sha256-plus-text"></a>

<!-- signature:riwo.crypto.sha256.plus-text -->

Declares text view append with a `sha256&` return. The missing definition causes a link error when called.

These operators append the corresponding input. The byte and character overloads return `void`; the span and text overloads return `sha256&` for chaining.

The header declares all four `operator+=` overloads, but the current `sha256.cpp` defines none of them. Calling any of these declarations currently fails at link time. Use the implemented `append()` overloads until the operator definitions are supplied.

#### `finalize()` <a name="sha256-finalize"></a>

<!-- signature:riwo.crypto.sha256.finalize -->

Finalizes the hash and may be called repeatedly. Once finalized, further `append()` calls throw `riwo::logic_error`.

#### `digest()` <a name="sha256-digest"></a>

<!-- signature:riwo.crypto.sha256.digest -->

Returns the raw 32-byte digest by value. It finalizes a copy internally, leaving the original available for further appends.

#### `hex(upper_case)` <a name="sha256-hex"></a>

<!-- signature:riwo.crypto.sha256.hex -->

Returns the digest as 64 hexadecimal characters. Uppercase is the default; pass `false` for lowercase.

#### `base64()` <a name="sha256-base64"></a>

<!-- signature:riwo.crypto.sha256.base64 -->

Returns the raw digest encoded with standard Base64.

### HMAC-SHA-256 <a name="hmac"></a>

#### `hmac_sha256(key, message)` with byte spans <a name="hmac-bytes"></a>

<!-- signature:riwo.crypto.hmac.bytes -->

Computes a 32-byte authentication tag from arbitrary binary key and message data.

#### `hmac_sha256(key, message)` with text views <a name="hmac-text"></a>

<!-- signature:riwo.crypto.hmac.text -->

Uses the exact bytes of the two string views. Prefer this overload for textual protocol fields whose encoding is already defined.

#### `hmac_sha256_verify(key, message, tag)` with byte spans <a name="hmac-verify-bytes"></a>

<!-- signature:riwo.crypto.hmac.verify-bytes -->

Returns whether the supplied tag matches the computed tag. The tag must contain exactly 32 bytes. The comparison processes the complete tag without a content-dependent early exit.

#### `hmac_sha256_verify(key, message, tag)` with a text key and message <a name="hmac-verify-text"></a>

<!-- signature:riwo.crypto.hmac.verify-text -->

Uses text views for the key and message while accepting the tag as raw bytes. A tag with the wrong size returns `false`.

## Behavior <a name="behavior"></a>

Append message chunks in order, finalize a SHA-1 object once, and choose the output representation required by the protocol. SHA-256 also allows `digest()` to snapshot the current input without ending the computation.

```cpp
riwo::crypto::sha256 hash;
hash.append("header:");
hash.append(payload_bytes);
const auto digest = hash.digest();
```

Use HMAC for authentication when both parties share a secret key. A plain hash does not authenticate its input. Do not compare tags with ordinary string equality; use `hmac_sha256_verify()`.

## Errors and lifetime <a name="errors"></a>

The hash classes consume input during each call and do not retain caller-owned spans or string views. SHA-1's pointer overload rejects null pointers. The implemented SHA-256 span and text overloads reject message lengths that exceed the representable bit count and reject append after finalization. Hash encoding methods return owning strings. HMAC functions return an owning fixed-size digest and borrow inputs only for the call.

## Related documentation <a name="related"></a>

- [Hash, encode, and verify data](hash-encode-verify.md)
- [Base64 and Base64URL functions](base64-api.md)
- [Crypto Module](../modules/crypto-index.md)
