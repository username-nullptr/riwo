The Crypto module provides byte-oriented hashing, message authentication, encoding, random-number, and UUID utilities.

## Overview <a name="overview"></a>

Crypto provides SHA-1 and SHA-256, HMAC-SHA256, Base64 and Base64URL operations, secure random bytes, and UUID types. It depends on [Core](core-index.md), is enabled by default with `RIWO_BUILD_CRYPTO=ON`, and exports the `Riwo::crypto` target. Include `<riwo/crypto.h>` for the aggregate header or include a focused header from `<riwo/crypto/...>`.

## Using Crypto <a name="behavior"></a>

Configure with `-DRIWO_BUILD_CRYPTO=ON` and link the `crypto` component. The `riwo.example.crypto.algorithms` example demonstrates hashing, incremental SHA-256, Base64 round trips, HMAC generation and verification, and UUID generation. Inspect the [Crypto example source](../../../../examples/crypto/algorithms.cpp).

Cryptographic functions operate on bytes, so applications should define how text is encoded before hashing or authentication. Keep secret keys under application control and use constant-time verification provided by the relevant API when comparing authentication tags. The [hash, encode, and verify tutorial](../crypto/hash-encode-verify.md) walks through the algorithms example. Browse [Base64 and Base64URL functions](../crypto/base64-api.md) for declarations and usage. Browse [Crypto API index](../reference/api-index-crypto.md) for public symbols and their reference pages.

The [algorithms example walkthrough](../crypto/algorithms-example.md) explains the runnable target. The [example catalog](../examples/catalog.md) maps all current example targets to their sources.

## Related pages <a name="related"></a>

- [Build and install Riwo](../getting-started/build-install.md) explains how to build and install Crypto.
- [CMake options and components](../cmake/options-reference.md) lists the `RIWO_BUILD_CRYPTO` option and defaults.
- [Core Module](core-index.md) describes the shared Core dependency.
