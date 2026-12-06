# Crypto design and implementation

[Design and implementation](README.md) · [简体中文](../../zh_CN/detail/crypto.md)

Crypto supplies byte encodings, digests, authentication tags, operating-system randomness, and UUIDs through `riwo/crypto.h`. Hashers and UUID objects own their internal state. The one-shot encoders and HMAC functions consume caller-supplied bytes during the call. Randomness fills a caller-owned output buffer. [Application guidance](../advanced/crypto.md)

## Base64 input and result

Both encoders group up to three source bytes and emit six-bit digits from the selected alphabet. The standard form always pads a partial final group. Base64URL selects a different alphabet and takes a padding option.

The decoder separates digits from the first padding character. It first checks the remainder, expected padding count, and that the suffix contains only padding characters. It then maps each byte through a 256-entry lookup table and emits an octet whenever at least eight bits have accumulated. The final unused bits are discarded. The same decoded bytes may therefore have multiple accepted spellings. Successful empty input yields an engaged empty string. Length, padding, or alphabet errors yield a disengaged optional.

[Alphabets and decoding](../../../riwo/crypto/base64.cpp)

## Digest block processing and finalization

| Property | SHA-1 | SHA-256 |
| --- | --- | --- |
| Internal state | Five words, a 64-byte block buffer, and a bit count | Eight words, a 64-byte tail buffer, a size counter, and a finalized flag |
| Append | Fill a partial block, process whole blocks, and keep the remaining bytes | Complete the previous tail, process full blocks directly, and store the new tail |
| Finalize | Add a padding byte, zeros, and the big-endian bit count to mutate the current hash state | Add the same padding structure, compress a second final block when needed, and mark the state finalized |
| Output and later operations | Call `finalize` once before reading `hex` or `base64`. These accessors format the current state. | `digest` finalizes a snapshot. `hex` and `base64` use that digest. Explicit finalization is idempotent and appending afterward throws. |

Both consume the input's byte representation, so updating the same byte sequence in different chunk sizes yields the same digest. SHA-256 output serializes its words in big-endian order. Its accessors finalize a local snapshot so a caller can read a prefix digest and continue appending. The SHA-1 path is used by compatible protocols such as WebSocket's opening accept value and UUID v5.

[SHA-1 state and formatting](../../../riwo/crypto/sha1.cpp) · [SHA-256 state and formatting](../../../riwo/crypto/sha256.cpp) · [WebSocket handshake](../../../riwo/websocket/protocol/handshake.cpp)

## HMAC-SHA256

~~~mermaid
flowchart TB
    Key["Normalize key to a 64-byte block"] --> Inner["Hash inner padded key and message"]
    Inner --> Outer["Hash outer padded key and inner digest"]
    Outer --> Tag["Produce a 32-byte tag"]
    Tag --> Verify["Check tag length and compare bytes on verify"]
~~~

1. Build a zero-filled 64-byte key block. Copy a short key directly or hash an oversized key and copy its 32-byte digest.
2. XOR the block with the inner pad and compute the digest of the padded key followed by the message.
3. Reuse the key block for the outer pad, then hash it followed by the inner digest. The result has 32 bytes.
4. Verify the supplied length before hashing. With a full tag, accumulate the bytewise XOR differences across the whole tag and then check whether the accumulator is zero.

The comparison loop covers every tag byte regardless of the first difference. The surrounding application chooses the authenticated message bytes and holds key storage.

[HMAC implementation](../../../riwo/crypto/hmac_sha256.cpp)

## Random output and UUID state

`secure_random_bytes` accepts a writable buffer. A zero-sized buffer succeeds and a null pointer with a positive size produces an invalid-argument error. Windows uses BCrypt in chunks. Linux outside Android uses `getrandom`. Apple and the supported BSD targets use `arc4random_buf`, and other POSIX targets use `/dev/urandom`. The read paths advance by the bytes obtained, retry interruptions, and return the OS error or a no-progress I/O error. On failure the buffer can already contain a prefix of random bytes, so discard the attempted value.

A UUID instance holds an optional 16-byte value. The text parser checks lengths, optional braces, hyphen positions, and hex digits before publishing the parsed bytes. A valid nil UUID holds 16 zero bytes. A malformed string leaves the object without bytes. Version and ordering use the stored bytes.

| Generator | How it places the bytes |
| --- | --- |
| v4 | Fills bytes with a thread-local `std::random_device` and sets the version and variant bits. |
| v5 | Hashes the namespace bytes plus the name bytes with SHA-1, takes the first 16 digest bytes, then sets the version and variant. String-width adapters handle UTF-8 conversion for wide names. |
| v6 | Starts from random bytes and places Gregorian-epoch time in 100-nanosecond units in the high timestamp fields. The node field is marked as randomized. |
| v7 | Starts from random bytes and places Unix time in milliseconds in the leading 48 bits. Values in the same millisecond use random remaining bits. |

The UUID timestamp comes from the system clock. Applications needing a strict insertion order should carry a separate sequence. Use the secure-random API for secret material.

[Secure randomness](../../../riwo/crypto/secure_random.cpp) · [UUID generation](../../../riwo/crypto/uuid.cpp) · [UUID parsing and conversion](../../../riwo/crypto/detail/uuid.h)

## Verification

| Case | Expected result |
| --- | --- |
| Base64 variants with invalid alphabet or padding | Invalid data yields an empty optional. Empty valid data yields a value. |
| Digest across block boundaries | Incremental input agrees with the known vector, and SHA-256 snapshot reads preserve later append. |
| HMAC with a long key or modified tag | Key normalization matches the known vector, and a modified or truncated tag fails. |
| UUID parsing and name generation | Malformed values and the nil UUID are distinguishable. A fixed namespace and name give the same v5 bytes. |
| Random output arguments | Empty output succeeds and invalid nonempty output reports an error. |

[Crypto functional cases](../../../test/functional/crypto/basic.cpp) · [Public workflow](../../../examples/crypto/algorithms.cpp)
