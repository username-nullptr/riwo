`riwo::http::field` is one HTTP field name and value. Read it while iterating a field collection, or copy it to keep the entry independently.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/http/protocol/fields.h>`, or use `<riwo/http/protocol.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description <a name="behavior"></a>

A field value stores its name and value text. The original name spelling remains available for inspection. Use [`riwo::http::fields::add`](fields.md#add) or [`riwo::http::fields::set`](fields.md#set) to validate and insert a new field into a collection.

## Example <a name="example"></a>

```cpp
riwo::http::fields headers;
headers.add("Content-Type", "text/plain");
const riwo::http::field entry = *headers.begin();
```

## Public API <a name="declarations"></a>

### `riwo::http::field` <a name="field"></a>

<!-- signature:riwo.http.field -->

Aggregate value containing one name and its corresponding value.

### `field::name` <a name="name"></a>

<!-- signature:riwo.http.field.name -->

Field name with its stored casing.

### `field::value` <a name="value"></a>

<!-- signature:riwo.http.field.value -->

Value object that owns the field text. Use `value.to_string()` to inspect it.

### `operator==(field, field)` <a name="equals"></a>

<!-- signature:riwo.http.field.equals -->

Compares both stored members. The name comparison is case-sensitive, independently of collection lookups.

## Errors <a name="errors"></a>

The aggregate does not validate names or values. Invalid arguments are reported at the point where a field is added to a collection through its validating interface.

## See also <a name="related"></a>

See [`riwo::http::fields`](fields.md#fields) and [`riwo::http::field_range`](field-range.md#field-range).
