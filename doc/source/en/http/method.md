`riwo::http::method` represents a case-sensitive request method. Use a named value such as `method::get` or an extension token.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/http/protocol/method.h>`, or use `<riwo/http/protocol.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description <a name="behavior"></a>

The token `GET` matches the built-in method. The token `get` is a distinct extension method, with both flags false by default. Pass [`riwo::http::method_properties`](method-properties.md#method-properties) to assign flags when you know the extension's semantics. Riwo's client can consult idempotency when deciding whether a request is eligible for retry. An idempotent method does not make the request body replayable.

## Example <a name="example"></a>

```cpp
using riwo::http::method;
method read = method::get;
method extension("PROPFIND", {.safe = true});
bool idempotent = extension.is_idempotent();
```

## Public API <a name="declarations"></a>

### `riwo::http::method` <a name="method"></a>

<!-- signature:riwo.http.method -->

Owns an extension token. Standard methods use built-in spellings and properties.

### `method::well_known` <a name="well-known"></a>

<!-- signature:riwo.http.method.well-known -->

Named values select uppercase wire spellings. PascalCase names are aliases for the lowercase names. Use `delete_` for `DELETE`.

| Method tokens | Safe | Idempotent |
| --- | --- | --- |
| GET, HEAD, OPTIONS, TRACE | Yes | Yes |
| PUT, DELETE | No | Yes |
| POST, PATCH, CONNECT | No | No |

### `method(well_known)` <a name="from-enumerator"></a>

<!-- signature:riwo.http.method.from-enumerator -->

Selects a built-in method and its fixed properties.

### `method(token)` <a name="from-token"></a>

<!-- signature:riwo.http.method.from-token -->

Copies or moves the input spelling. Exact standard spellings select built-in properties. Both properties are false for an extension token.

### `method(token, properties)` <a name="from-properties"></a>

<!-- signature:riwo.http.method.from-properties -->

Applies explicit properties. A safe method becomes idempotent. Built-in spellings require the normalized properties to match the built-in values.

### `method(const method&)` <a name="copy"></a>

<!-- signature:riwo.http.method.copy -->

Copies the token and flags. The copy owns its extension token independently.

### `operator=(const method&)` <a name="copy-assign"></a>

<!-- signature:riwo.http.method.copy-assign -->

Replaces this method with a copy of `other`.

### `method(method&&)` <a name="move"></a>

<!-- signature:riwo.http.method.move -->

Moves the token and flags, leaving `other` with empty text, no known method, and both flags false.

### `operator=(method&&)` <a name="move-assign"></a>

<!-- signature:riwo.http.method.move-assign -->

Replaces this method by moving from `other`. Self-assignment preserves the value.

### `text()` <a name="text"></a>

<!-- signature:riwo.http.method.text -->

Returns the exact token. Standard tokens refer to static storage. An extension view borrows the token until the method is changed, moved, or destroyed.

### `known()` <a name="known"></a>

<!-- signature:riwo.http.method.known -->

Returns the enumerator for an exact standard match or an empty optional for an extension or moved-from object.

### `is_safe()` <a name="is-safe"></a>

<!-- signature:riwo.http.method.is-safe -->

Returns the safety flag for this method. An extension is safe only when it was constructed with `safe = true`.

### `is_idempotent()` <a name="is-idempotent"></a>

<!-- signature:riwo.http.method.is-idempotent -->

Returns the idempotency flag. A safe extension is idempotent after normalization.

### `operator==(method, method)` <a name="equals"></a>

<!-- signature:riwo.http.method.equals -->

Compares the exact token texts. Equality and `std::hash<method>` both use the token independently of the property flags.

## Errors <a name="errors"></a>

The string constructors throw `riwo::invalid_argument` for an empty token or an invalid HTTP token character. The properties overload also throws when the normalized flags conflict with those of a built-in method. The enumerator overload expects a named `well_known` value.

## See also <a name="related"></a>

See [request construction](request.md), [retry configuration](client-policies-api.md), and [`riwo::http::method_properties`](method-properties.md#method-properties).
