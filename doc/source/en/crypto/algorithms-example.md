The Crypto `algorithms` example hashes byte sequences, encodes and decodes Base64 data, verifies an HMAC-SHA256 tag, and generates a UUID.

## What this example does <a name="what-it-does"></a>

The program creates SHA-1 and SHA-256 digests, performs a Base64 round trip, computes and verifies an HMAC-SHA256 tag, and prints a generated UUID. The excerpt below shows the digest, encoding, and authentication-tag operations from the runnable source.

<!-- snippet:crypto.algorithms.hash-and-verify -->
[`examples/crypto/algorithms.cpp`](../../../../examples/crypto/algorithms.cpp)
<!-- /snippet -->

The target is `riwo.example.crypto.algorithms`, links `riwo.crypto`, accepts no arguments, and writes the results to standard output. Its HMAC key is a fixed demonstration value. The [Crypto tutorial](hash-encode-verify.md) explains the steps and verification result.

## Build and run <a name="build-and-run"></a>

Configure Crypto and examples, then build the named target from the repository root:

```sh
cmake -S . -B build-crypto-example -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-crypto-example --config Release --target riwo.example.crypto.algorithms --parallel
./build-crypto-example/output/examples/crypto/algorithms
```

On Windows, run `build-crypto-example/output/examples/crypto/algorithms.exe`. Multi-configuration generators place it in `build-crypto-example/output/examples/crypto/Release/`. Add the matching `output/bin` directory to `PATH` when using shared libraries.

The program prints `SHA-1`, `SHA-256`, Base64 round-trip, HMAC verification, and UUID results, then exits with status 0. Digest text is deterministic for the fixed input, while the generated UUID changes between runs.

## Follow the control flow <a name="control-flow"></a>

The source updates a SHA-1 digest with the message bytes and prints its hexadecimal representation. It builds SHA-256 incrementally, encodes and decodes the message with Base64, and checks the optional decoded value before use. It then computes an HMAC-SHA256 tag, encodes and decodes the tag using Base64URL, and verifies the complete decoded byte span. Finally it generates and prints a UUID.

The runnable source is [`examples/crypto/algorithms.cpp`](../../../../examples/crypto/algorithms.cpp). The [Crypto module overview](../modules/crypto-index.md) describes its dependencies and facilities.
