`riwo::http::status` stores an HTTP response status. Inspect it after the request operation succeeds to decide how to handle the response.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/http/protocol/status.h>`, or use `<riwo/http/protocol.h>`.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## Detailed description <a name="behavior"></a>

Build an outgoing response with a named constant such as `status::created`. Use `code()` for numeric comparisons when a peer may send a code outside the named set. The phrase from `text()` is Riwo's built-in English text, independent of text received from a server.

`allows_body()` checks the status code. Also consider the request method and response framing before reading or generating a body.

## Example <a name="example"></a>

```cpp
using riwo::http::status;
status result(599);
auto number = result.code();  // 599
bool service_unavailable = (result == status::service_unavailable);
```

## Public API <a name="declarations"></a>

### `riwo::http::status` <a name="status"></a>

<!-- signature:riwo.http.status -->

Copyable value storing a response code. Moving out of a status object resets the source code to zero.

### `status::well_known` <a name="well-known"></a>

<!-- signature:riwo.http.status.well-known -->

Lists the named values by numeric code. Use, for example, `status::no_content` for the named 204 result. Use the numeric constructor for valid codes without a named constant.

### `status(well_known)` <a name="from-enumerator"></a>

<!-- signature:riwo.http.status.from-enumerator -->

Stores the numeric value of a named constant. This overload does not range-check an integer cast to the enum.

### `status(uint16_t)` <a name="from-code"></a>

<!-- signature:riwo.http.status.from-code -->

Stores a code between 100 and 599 inclusive. This includes codes with no matching enumerator, such as 599.

### `status(const status&)` <a name="copy"></a>

<!-- signature:riwo.http.status.copy -->

Copies the stored code.

### `operator=(const status&)` <a name="copy-assign"></a>

<!-- signature:riwo.http.status.copy-assign -->

Replaces the stored code with the code from the supplied status.

### `status(status&&)` <a name="move"></a>

<!-- signature:riwo.http.status.move -->

Transfers the code and resets `other.code()` to zero.

### `operator=(status&&)` <a name="move-assign"></a>

<!-- signature:riwo.http.status.move-assign -->

Moves the code and resets the source to zero. Self-assignment preserves the current code.

### `enum_code()` <a name="enum-code"></a>

<!-- signature:riwo.http.status.enum-code -->

Casts the stored code to `well_known`. An unlisted code keeps its numeric value but has no matching enumerator.

### `code()` <a name="code"></a>

<!-- signature:riwo.http.status.code -->

Returns the stored number, including zero for a moved-from value.

### `text()` <a name="text"></a>

<!-- signature:riwo.http.status.text -->

Returns a static view of the built-in English phrase, such as `"No Content"` for 204. Returns `"Status"` for an unlisted code.

### `allows_body()` <a name="allows-body"></a>

<!-- signature:riwo.http.status.allows-body -->

Returns false below 200 and for 204, 205, and 304. Returns true for other valid codes. A response to HEAD omits the body independently of the status.

### `operator well_known()` <a name="to-enumerator"></a>

<!-- signature:riwo.http.status.to-enumerator -->

Implicit conversion with the same result as `enum_code()`.

### `operator uint16_t()` <a name="to-code"></a>

<!-- signature:riwo.http.status.to-code -->

Implicit conversion with the same result as `code()`.

### `operator==(status, well_known)` <a name="equals-enumerator"></a>

<!-- signature:riwo.http.status.equals-enumerator -->

Compares the stored code with the numeric value of the enumerator.

### `operator==(well_known, status)` <a name="enumerator-equals"></a>

<!-- signature:riwo.http.status.enumerator-equals -->

Compares the left enumerator with the right object's stored code.

### `operator==(status, status)` <a name="equals-status"></a>

<!-- signature:riwo.http.status.equals-status -->

Compares the two stored codes.

## Errors <a name="errors"></a>

The numeric constructor accepts 100 through 599, inclusive, and throws `riwo::invalid_argument` outside that range. A response with a status such as 404 may still be received successfully.

## See also <a name="related"></a>

See [HTTP replies](basic-reply.md), [protocol diagnostics](protocol-api.md), and [`riwo::http::method`](method.md#method).
