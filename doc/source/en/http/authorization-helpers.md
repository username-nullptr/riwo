These helpers construct or parse HTTP authorization field values.

## Headers and CMake <a name="header-and-cmake"></a>

Include `<riwo/http/protocol/authentication.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description <a name="behavior"></a>

Use the setters to replace the authorization field in a fields object. A successful parse gives the credential data; validate credentials against your own authentication policy. Basic uses Base64 representation, so protect credentials with the transport.

## Public API <a name="declarations"></a>

### `riwo::http::basic_credentials` <a name="basic-credentials"></a>

<!-- signature:riwo.http.protocol.authorization-helpers.basic-credentials -->

An owning pair of credentials parsed from a Basic field value.

### `riwo::http::basic_credentials::username` <a name="basic-credentials-username"></a>

<!-- signature:riwo.http.protocol.authorization-helpers.basic-credentials-username -->

Decoded text before the first colon.

### `riwo::http::basic_credentials::password` <a name="basic-credentials-password"></a>

<!-- signature:riwo.http.protocol.authorization-helpers.basic-credentials-password -->

Decoded text after the first colon, which can itself contain a colon.

### `riwo::http::make_basic_authorization` <a name="make-basic-authorization"></a>

<!-- signature:riwo.http.protocol.authorization-helpers.make-basic-authorization -->

Encodes username, a colon and password into a Basic field value. Rejects colons in the username.

### `riwo::http::make_bearer_authorization` <a name="make-bearer-authorization"></a>

<!-- signature:riwo.http.protocol.authorization-helpers.make-bearer-authorization -->

Returns the Bearer scheme and its token. Rejects an empty token or line terminators.

### `riwo::http::parse_basic_authorization` <a name="parse-basic-authorization"></a>

<!-- signature:riwo.http.protocol.authorization-helpers.parse-basic-authorization -->

Checks a case-insensitive Basic scheme and decodes the first colon-delimited credential pair.

### `riwo::http::parse_bearer_authorization` <a name="parse-bearer-authorization"></a>

<!-- signature:riwo.http.protocol.authorization-helpers.parse-bearer-authorization -->

Checks a case-insensitive Bearer scheme and returns an owned copy of the token.

### `riwo::http::set_basic_authorization` <a name="set-basic-authorization"></a>

<!-- signature:riwo.http.protocol.authorization-helpers.set-basic-authorization -->

Replaces Authorization, or Proxy-Authorization when proxy is true, with a Basic value.

### `riwo::http::set_bearer_authorization` <a name="set-bearer-authorization"></a>

<!-- signature:riwo.http.protocol.authorization-helpers.set-bearer-authorization -->

Replaces Authorization, or Proxy-Authorization when proxy is true, with a Bearer value.

## Errors <a name="errors"></a>

Constructors may throw riwo::invalid_argument for an invalid credential token. Parsers return an empty optional on a wrong scheme or invalid input.

## See also <a name="related"></a>

[HTTP versions, feature flags and errors](protocol-api.md)
