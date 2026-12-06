# Crypto

[User guide](README.md) · [简体中文](../zh_CN/crypto.md)

Link `Riwo::crypto` and include `<riwo/crypto.h>`. The module is enabled by default. It accepts strings or byte buffers for most input operations.

## Pick the operation by result

| Need | Use | Result |
| --- | --- | --- |
| Display or transfer binary data as text | Base64 or Base64URL | An encoded string. Decode into bytes after checking the optional result. |
| Compare a content digest | SHA-256 | 32 digest bytes, with hex and Base64 formatting available. |
| Verify that a sender with a shared key authenticated bytes | HMAC-SHA256 | A 32-byte tag. Verify over the original bytes with the same key. |
| Give a record an ID | UUID | A parseable identifier in a chosen version, such as random v4. |
| Fill a secret or nonce buffer | `secure_random_bytes` | Written bytes and an expected result that must be checked. |

## Encode bytes and read a digest

~~~mermaid
flowchart TB
    Input["Original bytes abc"] --> Text["Base64 text YWJj"]
    Text --> Decode{"Decode succeeded?"}
    Decode -->|yes| Digest["Hash the recovered bytes"]
    Decode -->|no| Error["Report invalid input"]
~~~

This program prints `YWJj` and the SHA-256 digest of `abc`, starting with `ba7816bf`. The digest accessor can be called while the hash remains open for more input.

~~~cpp
#include <riwo/crypto.h>
#include <iostream>

int main()
{
    using namespace riwo::crypto;
    const auto wire = base64_encode("abc");
    const auto decoded = base64_decode(wire);
    if (!decoded)
        return 1;

    sha256 digest;
    digest.append(*decoded);
    std::cout << wire << '\n' << digest.hex(false) << '\n';
}
~~~

Use Base64 at a text boundary. Compute a digest over the original bytes. For an authentication tag, supply the original bytes and the shared key. Check Base64 decode failure before interpreting a tag, and parse UUID input before using its value.

## Run the algorithms example

~~~sh
cmake --build build --config Release --target riwo.example.crypto.algorithms
./build/output/examples/crypto/algorithms
~~~

With [examples enabled](build.md), the program prints digests, a Base64 round trip, `Verified HMAC-SHA256 tag (Base64URL)`, and a generated UUID. [Algorithms source](../../examples/crypto/algorithms.cpp) · [Advanced encoding, authentication, and IDs](advanced/crypto.md)
