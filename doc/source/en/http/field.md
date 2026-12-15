`riwo::http::field` is one HTTP field name and value. Read it while iterating a field collection, or copy it to keep the entry independently.

## Header and CMake {#header-and-cmake}

Include `<riwo/http/protocol/fields.h>`, or use `<riwo/http/protocol.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description {#behavior}

A field value stores its name and value text. The original name spelling remains available for inspection. Use {{api:riwo.http.fields.add}} or {{api:riwo.http.fields.set}} to validate and insert a new field into a collection.

## Example {#example}

```cpp
riwo::http::fields headers;
headers.add("Content-Type", "text/plain");
const riwo::http::field entry = *headers.begin();
```

## Public API {#declarations}

### `riwo::http::field` {#field}

{{signature:riwo.http.field}}

Aggregate value containing one name and its corresponding value.

### `field::name` {#name}

{{signature:riwo.http.field.name}}

Field name with its stored casing.

### `field::value` {#value}

{{signature:riwo.http.field.value}}

Value object that owns the field text. Use `value.to_string()` to inspect it.

### `operator==(field, field)` {#equals}

{{signature:riwo.http.field.equals}}

Compares both stored members. The name comparison is case-sensitive, independently of collection lookups.

## Errors {#errors}

The aggregate does not validate names or values. Invalid arguments are reported at the point where a field is added to a collection through its validating interface.

## See also {#related}

See {{api:riwo.http.fields}} and {{api:riwo.http.field-range}}.
