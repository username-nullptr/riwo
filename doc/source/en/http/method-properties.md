`riwo::http::method_properties` describes safety and idempotency for a request method. Pass it when constructing an extension method with a known contract.

## Header and CMake {#header-and-cmake}

Include `<riwo/http/protocol/method.h>`, or use `<riwo/http/protocol.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description {#behavior}

Set `safe` for an operation whose intent is to retrieve information without requesting a state change. Set `idempotent` when repeating the same request is intended to have the same effect as a single request. A method copies and normalizes these flags when constructed. The input structure keeps its original values.

## Example {#example}

```cpp
riwo::http::method_properties props{.safe = false, .idempotent = true};
riwo::http::method replace("REPLACE", props);
bool idempotent = replace.is_idempotent();
```

## Public API {#declarations}

### `riwo::http::method_properties` {#method-properties}

{{signature:riwo.http.method-properties}}

Aggregate value with both flags initialized to `false`.

### `method_properties::safe` {#safe}

{{signature:riwo.http.method-properties.safe}}

Marks the method as safe. A method constructed with `safe = true` will also be idempotent.

### `method_properties::idempotent` {#idempotent}

{{signature:riwo.http.method-properties.idempotent}}

Marks the method as idempotent even when `safe` is false.

### `operator==(method_properties, method_properties)` {#equals}

{{signature:riwo.http.method-properties.equals}}

Compares the two stored flags directly, without normalizing them.

## Errors {#errors}

The fields are plain Boolean values. The {{api:riwo.http.method.from-properties}} constructor validates the method token and checks the normalized flags when a built-in spelling is used.

## See also {#related}

See {{api:riwo.http.method}} and the [retry configuration]({{page:api.http.client-policies}}).
