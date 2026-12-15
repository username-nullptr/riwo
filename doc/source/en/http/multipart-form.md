multipart_form builds a multipart/form-data message from named parts.

## Headers and CMake {#header-and-cmake}

Include `<riwo/http/protocol/multipart.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description {#behavior}

Add text fields and files, then use both content_type() and body() from the same form so the declared boundary matches the serialized bytes. parse_multipart_form() accepts a complete body and its Content-Type. Each parsed part owns its data.

## Public API {#declarations}

### `riwo::http::multipart_part` {#multipart-part}

{{signature:riwo.http.protocol.multipart-form.multipart-part}}

An individual form field or uploaded file with owned metadata and bytes.

### `riwo::http::multipart_part::headers` {#multipart-part-headers}

{{signature:riwo.http.protocol.multipart-form.multipart-part-headers}}

Per-part fields including Content-Disposition and any Content-Type.

### `riwo::http::multipart_part::name` {#multipart-part-name}

{{signature:riwo.http.protocol.multipart-form.multipart-part-name}}

Name of the form field.

### `riwo::http::multipart_part::filename` {#multipart-part-filename}

{{signature:riwo.http.protocol.multipart-form.multipart-part-filename}}

File name when the part carries an uploaded file, otherwise empty.

### `riwo::http::multipart_part::data` {#multipart-part-data}

{{signature:riwo.http.protocol.multipart-form.multipart-part-data}}

Unencoded bytes stored for this part.

### `riwo::http::multipart_form` {#multipart-form}

{{signature:riwo.http.protocol.multipart-form.multipart-form}}

Owning multipart/form-data builder with one boundary and an ordered part list.

### `riwo::http::multipart_form::multipart_form` {#multipart-form-multipart-form}

{{signature:riwo.http.protocol.multipart-form.multipart-form-multipart-form}}

Creates a form using the supplied legal boundary; an empty string selects a generated one.

### `riwo::http::multipart_form::multipart_form` {#multipart-form-multipart-form-2}

{{signature:riwo.http.protocol.multipart-form.multipart-form-multipart-form-2}}

Creates a form with a generated boundary.

### `riwo::http::multipart_form::add_field` {#multipart-form-add-field}

{{signature:riwo.http.protocol.multipart-form.multipart-form-add-field}}

Appends a named text field and returns the form for chaining.

### `riwo::http::multipart_form::add_file` {#multipart-form-add-file}

{{signature:riwo.http.protocol.multipart-form.multipart-form-add-file}}

Appends a named file part using application/octet-stream as its media type.

### `riwo::http::multipart_form::add_file` {#multipart-form-add-file-2}

{{signature:riwo.http.protocol.multipart-form.multipart-form-add-file-2}}

Appends a named file part with an explicit media type.

### `riwo::http::multipart_form::add_part` {#multipart-form-add-part}

{{signature:riwo.http.protocol.multipart-form.multipart-form-add-part}}

Adds a part by value and populates its Content-Disposition using its name and optional file name.

### `riwo::http::multipart_form::boundary` {#multipart-form-boundary}

{{signature:riwo.http.protocol.multipart-form.multipart-form-boundary}}

Borrows the boundary string owned by the form.

### `riwo::http::multipart_form::content_type` {#multipart-form-content-type}

{{signature:riwo.http.protocol.multipart-form.multipart-form-content-type}}

Returns the multipart Content-Type including this form's boundary.

### `riwo::http::multipart_form::body` {#multipart-form-body}

{{signature:riwo.http.protocol.multipart-form.multipart-form-body}}

Serializes all parts and the closing boundary. An embedded delimiter in part data causes an error.

### `riwo::http::multipart_form::parts` {#multipart-form-parts}

{{signature:riwo.http.protocol.multipart-form.multipart-form-parts}}

Borrows the form's ordered parts list.

### `riwo::http::multipart_boundary` {#multipart-boundary}

{{signature:riwo.http.protocol.multipart-form.multipart-boundary}}

Extracts a valid form-data boundary from Content-Type or returns an empty optional.

### `riwo::http::parse_multipart_form` {#parse-multipart-form}

{{signature:riwo.http.protocol.multipart-form.parse-multipart-form}}

Parses a complete form-data body into owned parts, using Content-Type to identify the boundary.

## Errors {#errors}

The builder can throw for invalid boundaries, invalid disposition parameters or a delimiter collision in part data. The parser returns expected errors for malformed media types or framing.

## See also {#related}

{{page:api.http.protocol}}
