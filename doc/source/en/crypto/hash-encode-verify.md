This tutorial hashes a message, performs Base64 round trips, and verifies an HMAC-SHA256 tag with the `riwo.example.crypto.algorithms` target.

## Before you start <a name="before-you-start"></a>

Use a C++20 compiler and CMake 3.23 or newer. Configure Riwo with `RIWO_BUILD_CRYPTO=ON` and `RIWO_BUILD_EXAMPLES=ON`. The aggregate header is `<riwo/crypto.h>`. The [Crypto module overview](../modules/crypto-index.md) describes the component and its [Core](../modules/core-index.md) dependency.

## Steps <a name="steps"></a>

1. Create a `riwo::crypto::sha1` object and append the message bytes. Call `finalize().hex()` to print a hexadecimal digest.
2. Build a SHA-256 digest incrementally with two `append()` calls, then finalize it.
3. Encode the message with [base64_encode()](base64-api.md#encode-text), decode it with [base64_decode()](base64-api.md#decode), and check the optional result before using the decoded value.
4. Generate an HMAC-SHA256 tag with `hmac_sha256()`. Encode the tag with [base64url_encode()](base64-api.md#url-encode-bytes), decode it with [base64url_decode()](base64-api.md#url-decode), and pass the complete byte span to `hmac_sha256_verify()`.
5. Generate a UUID with `uuid::generate()` and print its string representation.

The complete `main()` implementation is extracted from [`examples/crypto/algorithms.cpp`](../../../../examples/crypto/algorithms.cpp):

<!-- snippet:crypto.algorithms.hash-and-verify -->
[`examples/crypto/algorithms.cpp`](../../../../examples/crypto/algorithms.cpp)
<!-- /snippet -->

Define the message encoding explicitly when hashing text, and keep application keys under application control.

## Verify the result <a name="verify"></a>

Configure and build the example target:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build --config Release --target riwo.example.crypto.algorithms
./build/output/examples/crypto/algorithms
```

On Windows, run `build/output/examples/crypto/algorithms.exe` for a single-configuration build or `build/output/examples/crypto/Release/algorithms.exe` for Visual Studio. For shared builds, add `build/output/bin` or its `Release` subdirectory to `PATH`. The output includes `SHA-1:`, `SHA-256:`, a Base64 round trip, `Verified HMAC-SHA256 tag (Base64URL):`, and a generated `UUID:`.

## Troubleshooting <a name="troubleshooting"></a>

If CMake does not define the target, enable both `RIWO_BUILD_CRYPTO` and `RIWO_BUILD_EXAMPLES` and configure again. If decoding returns no value, inspect the encoded input before dereferencing the optional result. If HMAC verification fails, verify that the same key, message, and complete decoded tag bytes are used. If Windows cannot find a Riwo DLL, check that `PATH` includes the runtime directory for the selected configuration.
