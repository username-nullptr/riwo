Convert binary data to standard Base64 or Base64URL, or recover the original bytes from either encoding. Choose the pair of functions matching the format expected by the protocol that carries the data.

- [Encode a string as Base64]({{api:riwo.crypto.base64-encode.text}})
- [Decode Base64]({{api:riwo.crypto.base64-decode}})
- [Decode Base64URL]({{api:riwo.crypto.base64url-decode}})

## Header and CMake {#header-and-cmake}

Include `<riwo/crypto/base64.h>` and link the installed Crypto component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS crypto)
target_link_libraries(app PRIVATE Riwo::crypto)
```

## Declarations {#declarations}

The following declarations are in namespace `riwo::crypto`.

### `base64_encode(span)` {#encode-bytes}

{{signature:riwo.crypto.base64-encode.bytes}}

Encodes the bytes of `input` using the standard alphabet. A final group of one or two bytes receives `=` padding.

### `base64_encode(string_view)` {#encode-text}

{{signature:riwo.crypto.base64-encode.text}}

Encodes exactly `input.size()` bytes. A string view with an explicit length can include embedded zero bytes.

### `base64_decode` {#decode}

{{signature:riwo.crypto.base64-decode}}

Decodes the standard alphabet with padding for partial groups. The resulting string holds the original bytes and can include `\0`.

### `base64url_encode(span)` {#url-encode-bytes}

{{signature:riwo.crypto.base64url-encode.bytes}}

Uses `-` and `_` in the URL-safe alphabet. The default omits trailing padding. Set `padded` to `true` to emit it.

### `base64url_encode(string_view)` {#url-encode-text}

{{signature:riwo.crypto.base64url-encode.text}}

Encodes the bytes of a string view with the URL-safe alphabet. The padding flag has the same meaning as for the byte-span overload.

### `base64url_decode` {#url-decode}

{{signature:riwo.crypto.base64url-decode}}

Accepts both padded and unpadded URL-safe input. For example, `Zg` and `Zg==` both decode to `f`.

## Behavior {#behavior}

For the two bytes `0xFF 0xEE`, standard encoding produces `/+4=`. URL-safe encoding produces `_-4` by default and `_-4=` with padding enabled. Pass the result to the decoder for the same alphabet. To pass decoded binary data to another API, use the returned string’s `data()` and `size()`.

```cpp
const auto encoded = riwo::crypto::base64url_encode("f");
const auto decoded = riwo::crypto::base64url_decode(encoded);
if( decoded and *decoded == "f" )
{
	// The single byte survived the round trip.
}
```

## Errors and boundary cases {#errors}

Check the outer optional before accessing its string. An empty input decodes successfully to an empty string. Wrong alphabet characters, whitespace or malformed padding produce an empty optional. For example, `base64_decode("Zg")` fails because standard Base64 requires `Zg==` for this final group.

## Execution and lifetime {#execution-and-lifetime}

Encoding and decoding finish during the call. Each invocation borrows the input view and builds its own owning result. The returned string remains valid after the input storage goes out of scope.

## Related documentation {#related}

- {{page:crypto.hash-encode-verify}}
- {{page:crypto.example.algorithms}}
- {{page:module.crypto}}
