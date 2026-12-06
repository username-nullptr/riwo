# Encoding, authentication, and identifiers

[Advanced guide](README.md) · [简体中文](../../zh_CN/advanced/crypto.md)

## Choose a byte or text representation

| Requirement | API | Handling rule |
| --- | --- | --- |
| Transfer bytes as standard Base64 | `base64_encode`, `base64_decode` | Preserve padding for a partial group. Check the optional result before using decoded data. |
| Transfer bytes as Base64URL | `base64url_encode`, `base64url_decode` | By default the encoder omits padding. The decoder accepts padded and unpadded input. Pick one form when the surrounding protocol needs a canonical spelling. |
| Digest input in multiple chunks | `sha256::append` and `digest` | The accessor snapshots the current digest. `finalize` is idempotent and later appends throw. |
| Authenticate bytes with a shared key | `hmac_sha256`, `hmac_sha256_verify` | Verify the full 32-byte tag. Agree on exactly which bytes to authenticate, including how fields are delimited. |
| Fill a key or nonce buffer | `secure_random_bytes` | Check the result and discard the attempted value on any OS failure. |

Both Base64 decoders reject whitespace and ignore the unused bits of the final digit. A valid empty encoding decodes successfully to an empty string. When textual identity matters, validate by comparing with a canonical re-encoding of the bytes. For a binary tag, verify the decoded bytes.

## Encode and verify an authentication tag

This example links against `Riwo::crypto`. It verifies a round trip through Base64URL and checks that changing the message makes the old tag fail.

~~~cpp
#include <riwo/crypto.h>
#include <iostream>
#include <span>
#include <string_view>

int main()
{
    using namespace riwo::crypto;
    constexpr std::string_view key = "example-only shared key";
    constexpr std::string_view message = "command=read";

    const auto encoded = base64url_encode(hmac_sha256(key, message));
    const auto decoded = base64url_decode(encoded);
    if (!decoded)
        return 1;

    const auto tag = std::as_bytes(std::span(decoded->data(), decoded->size()));
    if (!hmac_sha256_verify(key, message, tag))
        return 2;
    if (hmac_sha256_verify(key, "command=write", tag))
        return 3;

    std::cout << "Original verified; modified message rejected\n";
}
~~~

Use the same original bytes for tagging and verification. If an application authenticates structured input, define its encoding and field boundaries before computing the tag. Keep keys and replay policy in the enclosing protocol. Use SHA-1 for compatibility paths such as WebSocket handshakes or UUID v5. Call its `finalize` once before formatting. [Runnable algorithms example](../../../examples/crypto/algorithms.cpp)

## Choose a UUID and handle invalid values

- v4 produces a random identifier. v5 maps a namespace and name to a stable identifier, so agree on namespace and name bytes before independently generating it.
- v6 and v7 expose time in their byte layout. Multiple values in one time unit and system clock changes require a separate sequence if the application depends on strict order.
- Check `is_valid()` after parsing user input. A valid nil UUID has all bytes zero. If the application disallows nil identifiers, check `is_nil()` separately. For secret material, use `secure_random_bytes`.

[Crypto implementation](../detail/crypto.md) · [Verification vectors](../../../test/functional/crypto/basic.cpp)

## Preserve canonical encodings and stable identifiers

~~~mermaid
flowchart TB
    Enc["Base64URL text"] --> Raw["Decode to bytes"]
    Raw --> Form["Re-encode in the chosen form"]
    Form --> Check["Compare with input text"]
~~~

This example selects unpadded Base64URL. `Zg` is the canonical representation of the byte `f`. The decoder also accepts `Zh` because its unused bits differ and accepts `Zg==` because padding is optional. A protocol that compares IDs as text can require the precise re-encoding. The program prints `true false false` and then the known UUID for its namespace and name.

~~~cpp
#include <riwo/crypto.h>
#include <iostream>
#include <string_view>

int main()
{
    using namespace riwo::crypto;
    auto canonical = [](std::string_view text) {
        const auto bytes = base64url_decode(text);
        return bytes && base64url_encode(*bytes) == text;
    };
    std::cout << std::boolalpha << canonical("Zg") << ' '
              << canonical("Zh") << ' ' << canonical("Zg==") << '\n';

    const uuid dns("6ba7b810-9dad-11d1-80b4-00c04fd430c8");
    const auto stable = uuid::generate_v5(dns, "www.widgets.com");
    std::cout << stable.to_string() << '\n';
    return !stable.is_valid();
}
~~~

For UUID v5, agree on the namespace and exact name bytes before writing durable IDs. Decide whether case folding, Unicode normalization, or a qualifier belongs in the input and apply it consistently in every producer. On receipt, parse the UUID, check `is_valid()`, and use `to_string()` for a stable uppercase form if your protocol chooses that form.

With SHA-256, a caller can read `digest()` or `hex()` after a prefix and still append new bytes. Copy the prefix hasher when several variants share the same prefix. Append each suffix to its own copy, then call `finalize()` when the object will receive no more input. Hash immutable byte sequences and keep string encoding decisions outside the hasher.

[Base64 API](../../../riwo/crypto/base64.h) · [SHA-256 API](../../../riwo/crypto/sha256.h) · [UUID known vectors](../../../test/functional/crypto/basic.cpp)
