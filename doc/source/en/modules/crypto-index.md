The Crypto module provides byte-oriented hashing, message authentication, encoding, random-number, and UUID utilities.

## Overview {#overview}

Crypto provides SHA-1 and SHA-256, HMAC-SHA256, Base64 and Base64URL operations, secure random bytes, and UUID types. It depends on [Core]({{page:module.core}}), is enabled by default with `RIWO_BUILD_CRYPTO=ON`, and exports the `Riwo::crypto` target. Include `<riwo/crypto.h>` for the aggregate header or include a focused header from `<riwo/crypto/...>`.

## Using Crypto {#behavior}

Configure with `-DRIWO_BUILD_CRYPTO=ON` and link the `crypto` component. The `riwo.example.crypto.algorithms` example demonstrates hashing, incremental SHA-256, Base64 round trips, HMAC generation and verification, and UUID generation. Inspect the [Crypto example source]({{repo:examples/crypto/algorithms.cpp}}).

Cryptographic functions operate on bytes, so applications should define how text is encoded before hashing or authentication. Keep secret keys under application control and use constant-time verification provided by the relevant API when comparing authentication tags. The [hash, encode, and verify tutorial]({{page:crypto.hash-encode-verify}}) walks through the algorithms example. Browse {{page:api.crypto.base64}} for declarations and usage. Browse {{page:api.index.crypto}} for public symbols and their reference pages.

The [algorithms example walkthrough]({{page:crypto.example.algorithms}}) explains the runnable target. The [example catalog]({{page:examples.catalog}}) maps all current example targets to their sources.

## Related pages {#related}

- {{page:getting-started.build-install}} explains how to build and install Crypto.
- {{page:cmake.options}} lists the `RIWO_BUILD_CRYPTO` option and defaults.
- {{page:module.core}} describes the shared Core dependency.
