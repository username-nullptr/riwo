The query parser builds an ordered, owning parameter collection.

## Headers and CMake <a name="header-and-cmake"></a>

Include `<riwo/http/protocol/parameters.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description <a name="behavior"></a>

Use `find_first()` for a single value or `find_all()` for repeated keys. Both return owning copies and match decoded keys by exact spelling. The parser removes an optional leading question mark, decodes percent escapes, and treats plus as a space in names and values.

## Public API <a name="declarations"></a>

### `riwo::http::parameter` <a name="parameter"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter -->

Owned name and value of one query parameter.

### `riwo::http::parameter::name` <a name="parameter-name"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-name -->

Decoded key text.

### `riwo::http::parameter::value` <a name="parameter-value"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-value -->

Decoded value stored as a Riwo value.

### `riwo::http::operator==` <a name="operator-equals"></a>

<!-- signature:riwo.http.protocol.query-parameters.operator-equals -->

Compares both stored members.

### `riwo::http::parameter_view` <a name="parameter-view"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-view -->

Ordered collection preserving repeated keys, with read-only lookup and iteration.

### `riwo::http::parameter_view::container_t` <a name="parameter-view-container-t"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-view-container-t -->

Storage type for the collected items.

### `riwo::http::parameter_view::const_iterator` <a name="parameter-view-const-iterator"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-view-const-iterator -->

Read-only iterator over collected items.

### `riwo::http::parameter_view::parameter_view` <a name="parameter-view-parameter-view"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-view-parameter-view -->

Constructs an empty collection.

### `riwo::http::parameter_view::parameter_view` <a name="parameter-view-parameter-view-2"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-view-parameter-view-2 -->

Takes ownership of the supplied parameter vector.

### `riwo::http::parameter_view::find_first` <a name="parameter-view-find-first"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-view-find-first -->

Copies the first matching value, or returns an empty optional.

### `riwo::http::parameter_view::find_all` <a name="parameter-view-find-all"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-view-find-all -->

Returns copies of all values for the key in their stored order.

### `riwo::http::parameter_view::contains` <a name="parameter-view-contains"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-view-contains -->

Tests whether a matching key is present.

### `riwo::http::parameter_view::empty` <a name="parameter-view-empty"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-view-empty -->

Tests whether no parameters are stored.

### `riwo::http::parameter_view::size` <a name="parameter-view-size"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-view-size -->

Returns the number of entries, including repeated keys.

### `riwo::http::parameter_view::begin` <a name="parameter-view-begin"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-view-begin -->

Borrows an iterator to the first entry or to end when empty.

### `riwo::http::parameter_view::end` <a name="parameter-view-end"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-view-end -->

Borrows the past-the-end iterator.

### `riwo::http::parameter_view::values` <a name="parameter-view-values"></a>

<!-- signature:riwo.http.protocol.query-parameters.parameter-view-values -->

Returns a const reference to the owned vector.

### `riwo::http::decode_uri_component` <a name="decode-uri-component"></a>

<!-- signature:riwo.http.protocol.query-parameters.decode-uri-component -->

Decodes percent escapes and optionally maps a plus to a space. Returns an empty optional for invalid input.

### `riwo::http::parse_query_parameters` <a name="parse-query-parameters"></a>

<!-- signature:riwo.http.protocol.query-parameters.parse-query-parameters -->

Splits on ampersands and the first equals sign in each item. Decodes names and values and preserves item order.

## Errors <a name="errors"></a>

Invalid percent escapes make the decoder or the entire query parse return an empty optional. A missing key returns an empty optional or an empty vector from lookup.

## See also <a name="related"></a>

[HTTP versions, feature flags and errors](protocol-api.md)
