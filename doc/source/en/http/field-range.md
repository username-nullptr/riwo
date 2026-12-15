`riwo::http::field_range` provides a read-only range over the entries that match one field name.

## Header and CMake {#header-and-cmake}

Include `<riwo/http/protocol/fields.h>`, or use `<riwo/http/protocol.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description {#behavior}

Create a range with {{api:riwo.http.fields.find-all}}. It owns the lookup name and borrows the field collection. Traversal skips entries whose names do not match by case-insensitive ASCII comparison. The forward iterator also borrows the range's lookup string, so keep the container and the range alive and unchanged while iterating. A copied range has its own lookup string.

## Example {#example}

```cpp
riwo::http::fields headers;
headers.add("Set-Cookie", "a=1");
const auto cookies = headers.find_all("set-cookie");
for(const auto &entry : cookies)
{
	auto text = entry.value.to_string();
}
```

## Public API {#declarations}

### `riwo::http::field_range` {#field-range}

{{signature:riwo.http.field-range}}

Read-only filtered range whose field entries remain owned by the collection.

### `field_range(const field_range&)` {#copy}

{{signature:riwo.http.field-range.copy}}

Copies the query name and shares the same source collection.

### `operator=(const field_range&)` {#copy-assign}

{{signature:riwo.http.field-range.copy-assign}}

Replaces the query name and source collection with copies of the supplied range's values.

### `field_range(field_range&&)` {#move}

{{signature:riwo.http.field-range.move}}

Transfers the source and query name. Iterating a moved-from range yields no entries.

### `operator=(field_range&&)` {#move-assign}

{{signature:riwo.http.field-range.move-assign}}

Replaces the range by transfer. A distinct source becomes empty.

### `begin()` {#begin}

{{signature:riwo.http.field-range.begin}}

Returns an iterator to the first match or `end()` when none match.

### `end()` {#end}

{{signature:riwo.http.field-range.end}}

Returns the past-the-end iterator for this range.

### `field_range::const_iterator` {#iterator}

{{signature:riwo.http.field-range.iterator}}

Forward iterator that borrows the query and source collection. Use it to visit matching entries in insertion order.

### `const_iterator::iterator_category` {#iterator-category}

{{signature:riwo.http.field-range.iterator-category}}

Advertises the standard forward iterator category.

### `const_iterator::value_type` {#iterator-value}

{{signature:riwo.http.field-range.iterator-value}}

The iterated value type is `field`.

### `const_iterator::difference_type` {#iterator-difference}

{{signature:riwo.http.field-range.iterator-difference}}

Uses `std::ptrdiff_t` as the iterator difference type.

### `const_iterator::pointer` {#iterator-pointer}

{{signature:riwo.http.field-range.iterator-pointer}}

Pointer to a read-only field.

### `const_iterator::reference` {#iterator-reference}

{{signature:riwo.http.field-range.iterator-reference}}

Read-only reference to a field.

### `const_iterator()` {#iterator-default}

{{signature:riwo.http.field-range.iterator-default}}

Creates an unbound iterator. It can be copied or compared with another default iterator but not dereferenced.

### `~const_iterator()` {#iterator-destructor}

{{signature:riwo.http.field-range.iterator-destructor}}

Releases the iterator without changing the field collection.

### `const_iterator(const const_iterator&)` {#iterator-copy}

{{signature:riwo.http.field-range.iterator-copy}}

Copies the position and its borrowed state.

### `const_iterator::operator=(const const_iterator&)` {#iterator-copy-assign}

{{signature:riwo.http.field-range.iterator-copy-assign}}

Copies the position and borrowed state from `other`.

### `const_iterator(const_iterator&&)` {#iterator-move}

{{signature:riwo.http.field-range.iterator-move}}

Move-constructs the iterator. The destination refers to the source's old position.

### `const_iterator::operator=(const_iterator&&)` {#iterator-move-assign}

{{signature:riwo.http.field-range.iterator-move-assign}}

Move-assigns the iterator state.

### `const_iterator::operator*()` {#iterator-dereference}

{{signature:riwo.http.field-range.iterator-dereference}}

Returns a read-only reference to the current matching field.

### `const_iterator::operator->()` {#iterator-arrow}

{{signature:riwo.http.field-range.iterator-arrow}}

Returns a pointer to the current matching field.

### `const_iterator::operator++()` {#iterator-next}

{{signature:riwo.http.field-range.iterator-next}}

Advances to the next matching entry or the end. Returns this iterator.

### `const_iterator::operator++(int)` {#iterator-post-next}

{{signature:riwo.http.field-range.iterator-post-next}}

Advances to the next matching entry or the end. Returns a copy of the previous position.

### `operator==(const_iterator, const_iterator)` {#iterator-equals}

{{signature:riwo.http.field-range.iterator-equals}}

For iterators of one range, tests whether they designate the same position. Two default iterators also compare equal.

## Errors {#errors}

An unmatched or moved-from range has equal begin and end iterators. Dereference or advance only a valid, non-end iterator. Compare iterators within the same range.

## See also {#related}

See {{api:riwo.http.fields}} and {{api:riwo.http.field}}.
