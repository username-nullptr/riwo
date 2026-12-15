Use `expected<Value, Error>` when an operation can either produce a value or fail with a recoverable error. Use `optional<Value>` when absence is the only alternate state. The `sys_expected` aliases carry `riwo::error_code` through the same result model.

- Header: `<riwo/core/expected.h>`
- Header: `<riwo/core/optional.h>`
- Header: `<riwo/core/sys_expected.h>`
- Include the relevant public header and link the Core component.

## Declarations {#declarations}

### `expected` {#expected-class}

{{signature:riwo.core.expected-class}}

A result that stores either a value or an error.

### `value_type` {#expected-value-type}

{{signature:riwo.core.expected-value-type}}

Names the success value type.

### `error_type` {#expected-error-type}

{{signature:riwo.core.expected-error-type}}

Names the error type stored in this result.

### `unexpected_type` {#expected-unexpected-type}

{{signature:riwo.core.expected-unexpected-type}}

Names the error wrapper accepted by the constructors.

### `unexpected` {#unexpected-class}

{{signature:riwo.core.unexpected-class}}

Wraps an error so overload resolution selects the error state.

### `error` {#unexpected-error-const}

{{signature:riwo.core.unexpected-error-const}}

Returns a read-only reference to the stored error.

### `error` {#unexpected-error-mut}

{{signature:riwo.core.unexpected-error-mut}}

Returns a mutable reference to the stored error.

### `is_error` {#expected-is-error}

{{signature:riwo.core.expected-is-error}}

Returns true when the result contains an error.

### `despair` {#expected-despair-error}

{{signature:riwo.core.expected-despair-error}}

Replaces the current state with the supplied error.

### `value_or` {#expected-value-or-const}

{{signature:riwo.core.expected-value-or-const}}

Returns the value, or a default constructed value when in the error state.

### `value_or` {#expected-value-or-move}

{{signature:riwo.core.expected-value-or-move}}

Returns the value by moving it when possible, or a default constructed value.

### `and_then` {#expected-and-then-lvalue}

{{signature:riwo.core.expected-and-then-lvalue}}

Invokes the callback with a mutable lvalue only when the result has a value.

### `and_then` {#expected-and-then-const}

{{signature:riwo.core.expected-and-then-const}}

Invokes the callback with a const lvalue and propagates the existing error.

### `and_then` {#expected-and-then-rvalue}

{{signature:riwo.core.expected-and-then-rvalue}}

Invokes the callback with a movable value and propagates the existing error.

### `transform` {#expected-transform-lvalue}

{{signature:riwo.core.expected-transform-lvalue}}

Maps the success value while retaining the current error type.

### `transform` {#expected-transform-const}

{{signature:riwo.core.expected-transform-const}}

Maps a read-only success value.

### `transform` {#expected-transform-rvalue}

{{signature:riwo.core.expected-transform-rvalue}}

Maps a movable success value without requiring a copy.

### `or_else` {#expected-or-else-lvalue}

{{signature:riwo.core.expected-or-else-lvalue}}

Runs the callback only for the error state and preserves the value state.

### `or_else` {#expected-or-else-const}

{{signature:riwo.core.expected-or-else-const}}

Handles an error using a read-only result.

### `or_else` {#expected-or-else-rvalue}

{{signature:riwo.core.expected-or-else-rvalue}}

Handles an error and allows the result to be moved.

### `transform_error` {#expected-transform-error-lvalue}

{{signature:riwo.core.expected-transform-error-lvalue}}

Transforms the error value while leaving a successful value unchanged.

### `transform_error` {#expected-transform-error-const}

{{signature:riwo.core.expected-transform-error-const}}

Transforms a read-only error value.

### `optional` {#optional-class}

{{signature:riwo.core.optional-class}}

An optional value with monadic operations and std::optional interoperability.

### `value_or` {#optional-value-or}

{{signature:riwo.core.optional-value-or}}

Returns the stored value, or a default constructed value when empty.

### `and_then` {#optional-and-then}

{{signature:riwo.core.optional-and-then}}

Runs a value-dependent operation only when the optional is engaged.

### `transform` {#optional-transform}

{{signature:riwo.core.optional-transform}}

Maps an engaged value into another optional value.

### `or_else` {#optional-or-else}

{{signature:riwo.core.optional-or-else}}

Creates a fallback optional only when the current object is empty.

### `sys_expected` {#sys-expected-alias}

{{signature:riwo.core.sys-expected-alias}}

Uses error_code as the error type for system and library operations.

### `make_sys_expected` {#make-sys-expected}

{{signature:riwo.core.make-sys-expected}}

Creates a successful void system result.

### `sys_expected_loc_throw` {#sys-expected-throw}

{{signature:riwo.core.sys-expected-throw}}

Throws for an error result and includes the supplied source location.

### `sys_unexpected` {#sys-unexpected}

{{signature:riwo.core.sys-unexpected}}

Stores a `riwo::error_code` for constructing or returning a failed system result.

### `make_sys_expected(value)` {#make-sys-expected-value}

{{signature:riwo.core.make-sys-expected-value}}

Forwards the input into the value of a successful system result. The result stores the input type with cv and reference qualifiers removed.

### `sys_expected_loc_throw(result, message, location)` {#sys-expected-throw-message}

{{signature:riwo.core.sys-expected-throw-message}}

Throws a `riwo::system_error` when the result contains an error and includes the supplied message and source location. A successful result returns normally.

### `io_expected` {#io-expected}

{{signature:riwo.core.io-expected}}

A system result with a `size_t` value, typically used for a byte or item count.

### `io_unexpected` {#io-unexpected}

{{signature:riwo.core.io-unexpected}}

Names the same error wrapper as `sys_unexpected` for an I/O result.

### `make_io_expected(count)` {#make-io-expected}

{{signature:riwo.core.make-io-expected}}

Constructs a successful `io_expected` with the supplied count. Zero is also a successful result.

## Behavior {#behavior}

Propagate failures with `and_then()` when the next operation also returns an expected value. Use `transform()` to map a successful value, and `transform_error()` to translate only the error. `or_else()` handles the error state while preserving an existing success value. The ref-qualified overloads pass lvalues or rvalues to the callback, so moving a result can avoid copying its contained value.

A return of zero can still be a successful result. This example distinguishes an error from the success path before mapping the value.

```cpp
#include <riwo/core/expected.h>

enum class count_error { unavailable };

riwo::expected<int, count_error> read_count(bool available)
{
	if( not available )
		return riwo::unexpected{count_error::unavailable};
	return 0;
}

auto count = read_count(true).transform([](int value) { return value + 1; });
```

## Errors and boundary cases {#errors}

Accessing the value of an error result through the inherited expected interface throws `riwo::bad_expected_access<Error>`. Prefer checking `is_error()` or composing with the monadic operations when the error is part of normal control flow. `sys_expected_loc_throw()` is available when a call site intentionally converts an operating-system result into an exception.

## Tags and exceptions {#tags-and-exceptions}

`bad_expected_access<Error>` retains the error and derives from `bad_expected_access<void>`. Catch the void specialization to handle any error type, or the typed specialization to inspect `error()`. The fallback base provides `what()` for its exception message.

### `riwo::bad_expected_access` {#result-bad-expected-access}

{{signature:riwo.core.result.bad-expected-access}}

Exception family thrown by expected::value() in the error state. It is the standard type when the standard implementation is selected, otherwise Riwo provides an equivalent base and typed exception.

### `riwo::unexpect_t` {#result-unexpect-type}

{{signature:riwo.core.result.unexpect-type}}

Tag type for constructing an expected in the error state. Use the named unexpect constant at call sites.

### `riwo::unexpect` {#result-unexpect}

{{signature:riwo.core.result.unexpect}}

Tag for constructing an expected error in place with forwarded constructor arguments.

### `riwo::bad_optional_access` {#result-bad-optional-access}

{{signature:riwo.core.result.bad-optional-access}}

Alias for std::bad_optional_access, thrown by optional::value() when no value is stored.

### `riwo::nullopt_t` {#result-nullopt-type}

{{signature:riwo.core.result.nullopt-type}}

Tag type for the disengaged state of optional.

### `riwo::nullopt` {#result-nullopt}

{{signature:riwo.core.result.nullopt}}

Use this tag to construct or assign an empty optional, or to return absence from an optional-returning function.

### `riwo::bad_expected_access::bad_expected_access` {#result-bad-expected-access-construct}

{{signature:riwo.core.result.bad-expected-access.construct}}

Constructs the typed Riwo fallback exception, moving the supplied error into it.

### `riwo::bad_expected_access::error` {#result-bad-expected-access-error-const}

{{signature:riwo.core.result.bad-expected-access.error-const}}

Returns a read-only reference to the stored error.

### `riwo::bad_expected_access::error` {#result-bad-expected-access-error-mutable}

{{signature:riwo.core.result.bad-expected-access.error-mutable}}

Returns a mutable reference to the stored error.

### `riwo::bad_expected_access::error` {#result-bad-expected-access-error-rvalue}

{{signature:riwo.core.result.bad-expected-access.error-rvalue}}

Returns an rvalue reference to the stored error, permitting a move from a non-const exception.

### `riwo::bad_expected_access::error` {#result-bad-expected-access-error-const-rvalue}

{{signature:riwo.core.result.bad-expected-access.error-const-rvalue}}

Returns a const rvalue reference; the exception still owns the error.

### `RIWO_OPTIONAL_ERROR_IF` {#result-optional-require-value}

{{signature:riwo.core.result.optional.require-value}}

Tests the supplied expression in a Boolean context. On absence it throws riwo::runtime_error with a formatted message and source location. Pass a format string and at least one format argument, and use it as a standalone statement.

## Construction and assignment {#construction-and-assignment}

Construct an `expected` success value with a value argument or `std::in_place`. Use `unexpected{error}` or `unexpect` to request the error state explicitly, especially when `Value` and `Error` accept the same inputs. `unexpected{error}` deduces its error type. Both result classes inherit their base's ordinary constructors. Copy and move preserve the active alternative, with the underlying type determining whether the operation is available.

`optional{value}` deduces the stored type. An argument of type `std::optional<T>` deduces `optional<T>` and copies or moves its engaged state. Both classes have a public `base_t` alias for their implementation base. `value_t` and `error_t` name the same types as their longer forms. `unexpected` supplies `error_type` and `error_t` on both backends, and `base_t` on the standard backend.

Use unqualified `swap` with argument-dependent lookup to exchange two results when their base supports swapping. Equality of two compatible `expected` results compares their states and the relevant value or error. Comparing against a raw value requires success, and comparing against `unexpected` requires failure. Compatible optional values are comparable, including ordering when their value types support a three-way comparison.

### `riwo::expected::expected` {#result-expected-default}

{{signature:riwo.core.result.expected.default}}

Creates a success result with a default-constructed value, or a successful void result.

### `riwo::expected::expected` {#result-expected-copy-base}

{{signature:riwo.core.result.expected.copy-base}}

Copies the contained state from a const reference to base_t.

### `riwo::expected::expected` {#result-expected-move-base}

{{signature:riwo.core.result.expected.move-base}}

Moves the contained state from the base type.

### `riwo::expected::operator =` {#result-expected-assign-copy-base}

{{signature:riwo.core.result.expected.assign-copy-base}}

Replaces this object's state with a copy of the supplied base object and returns *this.

### `riwo::expected::operator =` {#result-expected-assign-move-base}

{{signature:riwo.core.result.expected.assign-move-base}}

Moves the supplied base object's state into this object and returns *this.

### `riwo::expected::operator =` {#result-expected-assign-value}

{{signature:riwo.core.result.expected.assign-value}}

Assigns a new value if one is stored, or constructs a value in place, and returns *this.

### `riwo::optional::optional` {#result-optional-default}

{{signature:riwo.core.result.optional.default}}

Creates an empty optional.

### `riwo::optional::optional` {#result-optional-copy-base}

{{signature:riwo.core.result.optional.copy-base}}

Copies the contained state from a const reference to base_t.

### `riwo::optional::optional` {#result-optional-move-base}

{{signature:riwo.core.result.optional.move-base}}

Moves the contained state from the base type.

### `riwo::optional::operator =` {#result-optional-assign-copy-base}

{{signature:riwo.core.result.optional.assign-copy-base}}

Replaces this object's state with a copy of the supplied base object and returns *this.

### `riwo::optional::operator =` {#result-optional-assign-move-base}

{{signature:riwo.core.result.optional.assign-move-base}}

Moves the supplied base object's state into this object and returns *this.

### `riwo::optional::operator =` {#result-optional-assign-value}

{{signature:riwo.core.result.optional.assign-value}}

Assigns a new value if one is stored, or constructs a value in place, and returns *this.

### `riwo::optional::operator =` {#result-optional-assign-nullopt}

{{signature:riwo.core.result.optional.assign-nullopt}}

Destroys any stored value and leaves the optional empty. Returns *this.

### `riwo::expected::expected` {#result-expected-error-wrapper-copy}

{{signature:riwo.core.result.expected.error-wrapper-copy}}

Constructs an error result by copying the wrapped error.

### `riwo::expected::expected` {#result-expected-error-wrapper-move}

{{signature:riwo.core.result.expected.error-wrapper-move}}

Constructs an error result by moving the wrapped error.

### `riwo::expected::expected` {#result-expected-direct-error}

{{signature:riwo.core.result.expected.direct-error}}

Stores an error_type value as an error. This overload is available for void results or when the error is not convertible to the value type.

### `riwo::expected::expected` {#result-expected-convertible-error}

{{signature:riwo.core.result.expected.convertible-error}}

Forwards an input that can construct Error. The overload excludes candidates convertible to the non-void value type.

### `riwo::expected::operator =` {#result-expected-assign-error}

{{signature:riwo.core.result.expected.assign-error}}

Replaces the current state with a wrapped error and returns *this.

### `riwo::expected::despair` {#result-expected-despair-wrap}

{{signature:riwo.core.result.expected.despair-wrap}}

Moves the wrapped error into the result and returns *this.

### `riwo::expected::despair` {#result-expected-despair-in-place}

{{signature:riwo.core.result.expected.despair-in-place}}

Constructs Error in place from the forwarded arguments, then stores it and returns *this.

### `riwo::unexpected::unexpected` {#result-unexpected-from-error}

{{signature:riwo.core.result.unexpected.from-error}}

Forwards a supplied error and constructs the wrapper. It uses explicit construction when the conversion to Error is explicit.

### `riwo::unexpected::unexpected` {#result-unexpected-in-place}

{{signature:riwo.core.result.unexpected.in-place}}

Constructs Error directly from forwarded arguments.

### `riwo::unexpected::unexpected` {#result-unexpected-in-place-list}

{{signature:riwo.core.result.unexpected.in-place-list}}

Constructs Error from an initializer list and forwarded trailing arguments.

### `riwo::unexpected::error` {#result-unexpected-error-move}

{{signature:riwo.core.result.unexpected.error-move}}

Returns an rvalue reference to the stored error when the wrapper is an rvalue.

### `riwo::unexpected::error` {#result-unexpected-error-const-move}

{{signature:riwo.core.result.unexpected.error-const-move}}

Returns a const rvalue reference to the stored error.

### `riwo::unexpected::swap` {#result-unexpected-swap}

{{signature:riwo.core.result.unexpected.swap}}

Swaps the stored errors when Error is swappable.

### `riwo::operator==` {#result-unexpected-equal}

{{signature:riwo.core.result.unexpected.equal}}

Compares the wrapped errors when Error supports equality.

### `riwo::swap` {#result-unexpected-swap-free}

{{signature:riwo.core.result.unexpected.swap-free}}

Exchanges the two wrapped errors using the member swap.

## Aliases, factories and traits {#aliases-factories-traits}

### `riwo::expected::rebind` {#result-expected-rebind}

{{signature:riwo.core.result.expected.rebind}}

Changes the value type while retaining Error.

### `riwo::concepts::expected_value` {#result-expected-value-concept}

{{signature:riwo.core.result.expected.value-concept}}

Accepts Core optional value types and also void.

### `riwo::concepts::expected` {#result-expected-concept}

{{signature:riwo.core.result.expected.concept}}

Recognizes Riwo expected and the supported standard implementation; use expected_p for cv/ref-qualified inputs.

### `riwo::concepts::expected_p` {#result-expected-concept-p}

{{signature:riwo.core.result.expected.concept-p}}

Applies the expected concept after removing cv and reference qualifiers.

### `riwo::is_expected` {#result-expected-trait}

{{signature:riwo.core.result.expected.trait}}

Reports true for Riwo expected specializations and, when the standard implementation is enabled, for std::expected specializations.

### `riwo::is_expected_v` {#result-expected-trait-value}

{{signature:riwo.core.result.expected.trait-value}}

Compile-time Boolean value of is_expected<T>.

### `riwo::concepts::optional` {#result-optional-concept}

{{signature:riwo.core.result.optional.concept}}

Recognizes Riwo and standard optional specializations without removing cv/reference qualifiers.

### `riwo::concepts::optional_p` {#result-optional-concept-p}

{{signature:riwo.core.result.optional.concept-p}}

Checks for either supported optional specialization after removing cv/reference qualifiers.

### `riwo::is_optional` {#result-optional-trait}

{{signature:riwo.core.result.optional.trait}}

Evaluates to true for std::optional<Value> and riwo::optional<Value> specializations.

### `riwo::is_optional_v` {#result-optional-trait-value}

{{signature:riwo.core.result.optional.trait-value}}

Compile-time Boolean value of is_optional<T>.

### `riwo::optional::value_type` {#result-optional-value-type}

{{signature:riwo.core.result.optional.value-type}}

Names the stored value type.

### `riwo::make_expected` {#result-expected-factory-value}

{{signature:riwo.core.result.expected.factory-value}}

Wraps a forwarded success value and strips its cv/reference qualifiers from the stored type. Supply Error as the first template argument.

### `riwo::make_expected` {#result-expected-factory-void}

{{signature:riwo.core.result.expected.factory-void}}

Creates a successful expected<void, Error>.

### `riwo::make_optional` {#result-optional-factory-value}

{{signature:riwo.core.result.optional.factory-value}}

Constructs an engaged optional from the forwarded value using its decayed type.

### `riwo::make_optional` {#result-optional-factory-in-place}

{{signature:riwo.core.result.optional.factory-in-place}}

Constructs Value in place from the forwarded arguments.

### `riwo::make_optional` {#result-optional-factory-list}

{{signature:riwo.core.result.optional.factory-list}}

Constructs Value in place from an initializer list and any trailing arguments.

## Values and fallback results {#values-and-fallback}

`value_or(fallback)` returns a plain value. For `optional`, the inherited standard overloads copy an engaged lvalue or move an engaged rvalue and convert the fallback if the object is empty. The no-argument `value_or()` uses a default-constructed value.

`or_else(fallback)` and `or_else()` instead return a result object with a value. A void `expected` uses the no-argument form to convert a failure to success. Use these forms only when replacing an absent value or an error is appropriate.

### `riwo::optional::value_or` {#result-optional-value-or-move}

{{signature:riwo.core.result.optional.value-or-move}}

Moves the stored value into the return object or returns a default-constructed value when empty.

### `riwo::expected::value_or` {#result-expected-value-or-fallback}

{{signature:riwo.core.result.expected.value-or-fallback}}

Returns a copy of the success value or converts fallback to the value type on failure.

### `riwo::expected::value_or` {#result-expected-value-or-fallback-move}

{{signature:riwo.core.result.expected.value-or-fallback-move}}

Moves the success value or converts fallback to the value type on failure.

### `riwo::expected::or_else` {#result-expected-fallback-value-copy}

{{signature:riwo.core.result.expected.fallback-value-copy}}

Returns a success result. If a value already exists it copies that value; otherwise it stores the supplied fallback.

### `riwo::expected::or_else` {#result-expected-fallback-default-copy}

{{signature:riwo.core.result.expected.fallback-default-copy}}

Returns a success result. If a value already exists it copies that value; otherwise it stores a default-constructed value.

### `riwo::expected::or_else` {#result-expected-fallback-value-move}

{{signature:riwo.core.result.expected.fallback-value-move}}

Returns a success result. If a value already exists it moves that value; otherwise it stores the supplied fallback.

### `riwo::expected::or_else` {#result-expected-fallback-default-move}

{{signature:riwo.core.result.expected.fallback-default-move}}

Returns a success result. If a value already exists it moves that value; otherwise it stores a default-constructed value.

### `riwo::optional::or_else` {#result-optional-fallback-value-copy}

{{signature:riwo.core.result.optional.fallback-value-copy}}

Returns a engaged result. If a value already exists it copies that value; otherwise it stores the supplied fallback.

### `riwo::optional::or_else` {#result-optional-fallback-default-copy}

{{signature:riwo.core.result.optional.fallback-default-copy}}

Returns a engaged result. If a value already exists it copies that value; otherwise it stores a default-constructed value.

### `riwo::optional::or_else` {#result-optional-fallback-value-move}

{{signature:riwo.core.result.optional.fallback-value-move}}

Returns a engaged result. If a value already exists it moves that value; otherwise it stores the supplied fallback.

### `riwo::optional::or_else` {#result-optional-fallback-default-move}

{{signature:riwo.core.result.optional.fallback-default-move}}

Returns a engaged result. If a value already exists it moves that value; otherwise it stores a default-constructed value.

### `riwo::expected::or_else` {#result-expected-fallback-void-copy}

{{signature:riwo.core.result.expected.fallback-void-copy}}

Always produces a successful expected<void, Error>. An existing failure is replaced with void success.

### `riwo::expected::or_else` {#result-expected-fallback-void-move}

{{signature:riwo.core.result.expected.fallback-void-move}}

Always produces a successful expected<void, Error>. An existing failure is replaced with void success.

## Callback overloads {#callback-overloads}

The qualifiers `&`, `const&`, `&&` and `const&&` determine the value category exposed to the callback and whether an alternative is copied or moved when propagated. If a branch is skipped, its callback is not called. The fourth qualifier keeps an rvalue const, which can prevent moving a move-only payload.

### `riwo::optional::and_then` {#result-optional-and-then-const}

{{signature:riwo.core.result.optional.and-then-const}}

Calls the function only when a value exists. The callback must return a Riwo or standard optional specialization. Empty input yields an empty result of the callback's optional type. The callback receives the value as a const lvalue.

### `riwo::optional::transform` {#result-optional-transform-const}

{{signature:riwo.core.result.optional.transform-const}}

Calls the function only when a value exists. A callback must produce a non-array object value. The result is a Riwo optional, and an empty input stays empty. The callback receives the value as a const lvalue.

### `riwo::optional::or_else` {#result-optional-or-else-const}

{{signature:riwo.core.result.optional.or-else-const}}

Calls a no-argument callback only on absence. The callback can return void or an optional with the same value type. A void callback leaves the result empty. This overload is for a const lvalue optional.

### `riwo::optional::and_then` {#result-optional-and-then-rvalue}

{{signature:riwo.core.result.optional.and-then-rvalue}}

Calls the function only when a value exists. The callback must return a Riwo or standard optional specialization. Empty input yields an empty result of the callback's optional type. The callback receives the value as a mutable rvalue.

### `riwo::optional::transform` {#result-optional-transform-rvalue}

{{signature:riwo.core.result.optional.transform-rvalue}}

Calls the function only when a value exists. A callback must produce a non-array object value. The result is a Riwo optional, and an empty input stays empty. The callback receives the value as a mutable rvalue.

### `riwo::optional::or_else` {#result-optional-or-else-rvalue}

{{signature:riwo.core.result.optional.or-else-rvalue}}

Calls a no-argument callback only on absence. The callback can return void or an optional with the same value type. A void callback leaves the result empty. This overload is for a mutable rvalue optional.

### `riwo::expected::transform_error` {#result-expected-transform-error-rvalue}

{{signature:riwo.core.result.expected.transform-error-rvalue}}

On failure maps the stored error to a new error type. A success value is preserved. This overload forwards the mutable rvalue result's value or error as appropriate.

### `riwo::optional::and_then` {#result-optional-and-then-const-rvalue}

{{signature:riwo.core.result.optional.and-then-const-rvalue}}

Calls the function only when a value exists. The callback must return a Riwo or standard optional specialization. Empty input yields an empty result of the callback's optional type. The callback receives the value as a const rvalue.

### `riwo::optional::transform` {#result-optional-transform-const-rvalue}

{{signature:riwo.core.result.optional.transform-const-rvalue}}

Calls the function only when a value exists. A callback must produce a non-array object value. The result is a Riwo optional, and an empty input stays empty. The callback receives the value as a const rvalue.

### `riwo::optional::or_else` {#result-optional-or-else-const-rvalue}

{{signature:riwo.core.result.optional.or-else-const-rvalue}}

Calls a no-argument callback only on absence. The callback can return void or an optional with the same value type. A void callback leaves the result empty. This overload is for a const rvalue optional.

### `riwo::expected::and_then` {#result-expected-and-then-const-rvalue}

{{signature:riwo.core.result.expected.and-then-const-rvalue}}

On success calls a function returning an expected with the same error type. For void success the callback takes no argument. On failure propagates the stored error. This overload forwards the const rvalue result's value or error as appropriate.

### `riwo::expected::transform` {#result-expected-transform-const-rvalue}

{{signature:riwo.core.result.expected.transform-const-rvalue}}

On success maps the value to another successful result, including void. On failure propagates the original error. This overload forwards the const rvalue result's value or error as appropriate.

### `riwo::expected::or_else` {#result-expected-or-else-const-rvalue}

{{signature:riwo.core.result.expected.or-else-const-rvalue}}

On failure invokes a callback with the error when accepted, or without arguments. A void callback preserves the original error result. An expected return must retain the value type. This overload forwards the const rvalue result's value or error as appropriate.

### `riwo::expected::transform_error` {#result-expected-transform-error-const-rvalue}

{{signature:riwo.core.result.expected.transform-error-const-rvalue}}

On failure maps the stored error to a new error type. A success value is preserved. This overload forwards the const rvalue result's value or error as appropriate.

## Related documentation {#related}

- {{page:core.example.algorithms}}
- {{page:module.core}}
