`riwo::http::fields` stores HTTP fields in insertion order. It preserves duplicate names and performs lookups without regard to ASCII case.

## Header and CMake {#header-and-cmake}

Include `<riwo/http/protocol/fields.h>`, or use `<riwo/http/protocol.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description {#behavior}

Use `add()` for a new field line, including fields such as `Set-Cookie` that can occur more than once. Use `set()` to replace every occurrence with one value and `erase()` to remove all occurrences. Use `find_first()` to borrow one value, `find_all()` to iterate matching entries, or iterate the container to inspect all occurrences in order.

The container owns its field values. Complete iteration and use of borrowed views before modifying, moving, or destroying the container.

## Example {#example}

```cpp
riwo::http::fields headers;
headers.add("Set-Cookie", "a=1");
headers.add("set-cookie", "b=2");
for(const auto &item : headers.find_all("SET-COOKIE"))
{
	auto value = item.value.to_string();  // copy the text if it must survive a mutation
}
```

## Public API {#declarations}

### `riwo::http::fields` {#fields}

{{signature:riwo.http.fields}}

An owning sequence of field entries. Field names are compared case-insensitively by the container.

### `fields::container_t` {#container-type}

{{signature:riwo.http.fields.container-type}}

Underlying sequence type, `std::vector<field>`.

### `fields::const_iterator` {#iterator-type}

{{signature:riwo.http.fields.iterator-type}}

Const iterator over all entries in the underlying sequence.

### `fields()` {#default}

{{signature:riwo.http.fields.default}}

Creates an empty field list.

### `~fields()` {#destructor}

{{signature:riwo.http.fields.destructor}}

Destroys the container and invalidates all references, iterators, and views into its contents.

### `fields(const fields&)` {#copy}

{{signature:riwo.http.fields.copy}}

Copies the entries, preserving order and duplicates.

### `operator=(const fields&)` {#copy-assign}

{{signature:riwo.http.fields.copy-assign}}

Replaces the current entries with copies of the source entries.

### `fields(fields&&)` {#move}

{{signature:riwo.http.fields.move}}

Transfers the entries and leaves `other` empty.

### `operator=(fields&&)` {#move-assign}

{{signature:riwo.http.fields.move-assign}}

Replaces the current entries by moving from `other`. A distinct source becomes empty.

### `add(name, value)` {#add}

{{signature:riwo.http.fields.add}}

Validates and appends one field at the end. Existing matches are preserved. Returns this container for chaining.

### `set(name, value)` {#set}

{{signature:riwo.http.fields.set}}

Validates the entry, replaces the first match in its current position, and removes later matches. Appends when none match. Returns this container.

### `erase(name)` {#erase}

{{signature:riwo.http.fields.erase}}

Removes all case-insensitive matches, leaving the other entries in order. Returns this container.

### `find_all(name)` {#find-all}

{{signature:riwo.http.fields.find-all}}

Returns a range that owns a copy of the lookup name and borrows this container's entries. It yields matching entries in their current order.

### `find_first(name)` {#find-first}

{{signature:riwo.http.fields.find-first}}

Returns an optional view into the first matching value's text. It returns an empty optional if no field matches.

### `begin()` {#begin}

{{signature:riwo.http.fields.begin}}

Returns the iterator to the first stored entry, or `end()` when empty.

### `end()` {#end}

{{signature:riwo.http.fields.end}}

Returns the past-the-end iterator for the stored entries.

### `empty()` {#empty}

{{signature:riwo.http.fields.empty}}

Returns whether the container contains zero entries.

### `size()` {#size}

{{signature:riwo.http.fields.size}}

Counts all stored field entries, including duplicates.

## Errors {#errors}

`add()` and `set()` throw `riwo::invalid_argument` for an empty name, a name containing a non-token character, or a value containing CR, LF, or NUL. A failed lookup yields an empty optional or an empty range.

## See also {#related}

See {{api:riwo.http.field}}, {{api:riwo.http.field-range}}, and [request fields]({{page:api.http.request}}).
