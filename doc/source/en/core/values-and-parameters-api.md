`basic_value<CharT>` owns a string and provides checked conversions for common scalar types. `value` is its narrow character alias. The parameter containers build an ordered key/value collection on top of this type, which is also the storage model used by URLs.

- Header: `<riwo/core/value.h>`
- Header: `<riwo/core/container.h>`
- Include the relevant public header and link the Core component.

## Declarations {#declarations}

### `basic_value` {#basic-value-class}

{{signature:riwo.core.basic-value-class}}

Owns text and offers conversions parameterized by its character type.

### `basic_value` {#basic-value-constructor}

{{signature:riwo.core.basic-value-constructor}}

Constructs the value from a supported scalar or text value.

### `basic_value` {#basic-value-format-constructor}

{{signature:riwo.core.basic-value-format-constructor}}

Formats arguments into the owned string at construction.

### `to_string` {#basic-value-to-string}

{{signature:riwo.core.basic-value-to-string}}

Returns a const reference to the stored string.

### `get` {#basic-value-get}

{{signature:riwo.core.basic-value-get}}

Requests a supported typed value using the value conversion concepts.

### `to_bool` {#basic-value-to-bool}

{{signature:riwo.core.basic-value-to-bool}}

Parses the text as a boolean value.

### `to_int` {#basic-value-to-int}

{{signature:riwo.core.basic-value-to-int}}

Parses a signed 32-bit integer using the requested base.

### `to_uint` {#basic-value-to-uint}

{{signature:riwo.core.basic-value-to-uint}}

Parses an unsigned 32-bit integer using the requested base.

### `to_long` {#basic-value-to-long}

{{signature:riwo.core.basic-value-to-long}}

Parses a signed 64-bit integer using the requested base.

### `to_ulong` {#basic-value-to-ulong}

{{signature:riwo.core.basic-value-to-ulong}}

Parses an unsigned 64-bit integer using the requested base.

### `to_double` {#basic-value-to-double}

{{signature:riwo.core.basic-value-to-double}}

Parses a floating-point value as double.

### `set` {#basic-value-set}

{{signature:riwo.core.basic-value-set}}

Replaces the owned text with a supported value.

### `is_alpha` {#basic-value-is-alpha}

{{signature:riwo.core.basic-value-is-alpha}}

Tests whether all relevant characters are alphabetic.

### `is_digit` {#basic-value-is-digit}

{{signature:riwo.core.basic-value-is-digit}}

Tests whether the text contains only digits.

### `value` {#value-alias}

{{signature:riwo.core.value-alias}}

The default narrow-character value type.

### `wvalue` {#wvalue-alias}

{{signature:riwo.core.wvalue-alias}}

The wide-character value type.

### `u8value` {#u8value-alias}

{{signature:riwo.core.u8value-alias}}

The UTF-8 code-unit value type.

### Value overloads and additional types {#value-overloads-and-types}

#### `riwo::basic_value::char_t` {#value-ref-char-t}

{{signature:riwo.core.value-ref.char-t}}

Names the value character type.

#### `riwo::basic_value::traits_t` {#value-ref-traits-t}

{{signature:riwo.core.value-ref.traits-t}}

Names the character traits used by its string and view types.

#### `riwo::basic_value::allocator_t` {#value-ref-allocator-t}

{{signature:riwo.core.value-ref.allocator-t}}

Names the allocator used by the owned string.

#### `riwo::basic_value::string_t` {#value-ref-string-t}

{{signature:riwo.core.value-ref.string-t}}

The owning standard string type with the selected traits and allocator.

#### `riwo::basic_value::str_view_t` {#value-ref-str-view-t}

{{signature:riwo.core.value-ref.str-view-t}}

The standard string view for these characters and traits.

#### `riwo::basic_value::format_string` {#value-ref-format-string}

{{signature:riwo.core.value-ref.format-string}}

Names the format-string type used by the formatting constructor and setter.

#### `basic_value (default)` {#value-ref-constructor-default}

{{signature:riwo.core.value-ref.constructor-default}}

Constructs an empty string value.

#### `basic_value (copy)` {#value-ref-constructor-copy}

{{signature:riwo.core.value-ref.constructor-copy}}

Copies the stored string.

#### `basic_value (move)` {#value-ref-constructor-move}

{{signature:riwo.core.value-ref.constructor-move}}

Move-constructs the stored string.

#### `to_string (lvalue)` {#value-ref-to-string-lvalue}

{{signature:riwo.core.value-ref.to-string-lvalue}}

Returns a reference to the owned string. Its lifetime is tied to this value.

#### `to_string (rvalue)` {#value-ref-to-string-rvalue}

{{signature:riwo.core.value-ref.to-string-rvalue}}

Moves the owned string into a result object.

#### `operator string_t& (lvalue)` {#value-ref-convert-string-lvalue}

{{signature:riwo.core.value-ref.convert-string-lvalue}}

Returns a reference to the owned string. Its lifetime is tied to this value.

#### `operator const string_t& (const-lvalue)` {#value-ref-convert-string-const-lvalue}

{{signature:riwo.core.value-ref.convert-string-const-lvalue}}

Returns a reference to the owned string. Its lifetime is tied to this value.

#### `operator string_t (rvalue)` {#value-ref-convert-string-rvalue}

{{signature:riwo.core.value-ref.convert-string-rvalue}}

Moves the owned string into a result object.

#### `get<T>() (lvalue)` {#value-ref-deserialize-lvalue}

{{signature:riwo.core.value-ref.deserialize-lvalue}}

Invokes the serializer with a mutable lvalue value object and forwards the extra arguments.

#### `get<T>() (rvalue)` {#value-ref-deserialize-rvalue}

{{signature:riwo.core.value-ref.deserialize-rvalue}}

Invokes the serializer with an rvalue value object and forwards the extra arguments.

#### `get<T>() (const-rvalue)` {#value-ref-deserialize-const-rvalue}

{{signature:riwo.core.value-ref.deserialize-const-rvalue}}

Invokes the serializer with a const rvalue value object and forwards the extra arguments.

#### `get (lvalue)` {#value-ref-get-lvalue}

{{signature:riwo.core.value-ref.get-lvalue}}

Returns a reference to the owned string. Its lifetime is tied to this value.

#### `get (const-lvalue)` {#value-ref-get-const-lvalue}

{{signature:riwo.core.value-ref.get-const-lvalue}}

Returns a reference to the owned string. Its lifetime is tied to this value.

#### `get (rvalue)` {#value-ref-get-rvalue}

{{signature:riwo.core.value-ref.get-rvalue}}

Returns a reference to the owned string. Its lifetime is tied to this value.

#### `riwo::basic_value::to_float` {#value-ref-to-float}

{{signature:riwo.core.value-ref.to-float}}

Parses the owned string as float and returns an optional result.

#### `riwo::basic_value::to_ldouble` {#value-ref-to-ldouble}

{{signature:riwo.core.value-ref.to-ldouble}}

Parses the owned string as long double and returns an optional result.

#### `riwo::basic_value::set` {#value-ref-set}

{{signature:riwo.core.value-ref.set}}

Replaces the stored text with the result of formatting the supplied arguments and returns this value.

#### `riwo::basic_value::is_rlnum` {#value-ref-is-rlnum}

{{signature:riwo.core.value-ref.is-rlnum}}

Recognizes an optional sign followed by a digit, then digits and at most one decimal point. The check excludes exponent syntax and leading whitespace.

#### `riwo::basic_value::is_alnum` {#value-ref-is-alnum}

{{signature:riwo.core.value-ref.is-alnum}}

Checks that every code unit passes the C alphanumeric predicate. Empty strings satisfy the all-character check.

#### `riwo::basic_value::is_ascii` {#value-ref-is-ascii}

{{signature:riwo.core.value-ref.is-ascii}}

Checks that each code unit has an unsigned value no greater than `0x7F`.

#### `operator* (lvalue)` {#value-ref-dereference-lvalue}

{{signature:riwo.core.value-ref.dereference-lvalue}}

Returns a reference to the owned string. Its lifetime is tied to this value.

#### `operator* (const-lvalue)` {#value-ref-dereference-const-lvalue}

{{signature:riwo.core.value-ref.dereference-const-lvalue}}

Returns a reference to the owned string. Its lifetime is tied to this value.

#### `operator* (rvalue)` {#value-ref-dereference-rvalue}

{{signature:riwo.core.value-ref.dereference-rvalue}}

Moves the owned string into a result object.

#### `operator-> (mutable-pointer)` {#value-ref-member-access-mutable-pointer}

{{signature:riwo.core.value-ref.member-access-mutable-pointer}}

Returns a pointer to the owned string.

#### `operator-> (const-pointer)` {#value-ref-member-access-const-pointer}

{{signature:riwo.core.value-ref.member-access-const-pointer}}

Returns a pointer to the owned string.

#### `operator== (value)` {#value-ref-equal-value}

{{signature:riwo.core.value-ref.equal-value}}

Checks equality of the stored text and the operand text.

#### `operator== (view)` {#value-ref-equal-view}

{{signature:riwo.core.value-ref.equal-view}}

Checks equality of the stored text and the operand text.

#### `operator== (string)` {#value-ref-equal-string}

{{signature:riwo.core.value-ref.equal-string}}

Checks equality of the stored text and the operand text.

#### `operator== (character-pointer)` {#value-ref-equal-character-pointer}

{{signature:riwo.core.value-ref.equal-character-pointer}}

Checks equality of the stored text and the operand text.

#### `operator<=> (value)` {#value-ref-compare-value}

{{signature:riwo.core.value-ref.compare-value}}

Compares the stored text and the operand lexicographically.

#### `operator<=> (view)` {#value-ref-compare-view}

{{signature:riwo.core.value-ref.compare-view}}

Compares the stored text and the operand lexicographically.

#### `operator<=> (string)` {#value-ref-compare-string}

{{signature:riwo.core.value-ref.compare-string}}

Compares the stored text and the operand lexicographically.

#### `operator<=> (character-pointer)` {#value-ref-compare-character-pointer}

{{signature:riwo.core.value-ref.compare-character-pointer}}

Compares the stored text and the operand lexicographically.

#### `operator= (serialize)` {#value-ref-assign-serialize}

{{signature:riwo.core.value-ref.assign-serialize}}

Serializes the supplied argument into new string content and returns the destination.

#### `operator= (copy)` {#value-ref-assign-copy}

{{signature:riwo.core.value-ref.assign-copy}}

Copies the stored string and returns the destination.

#### `operator= (move)` {#value-ref-assign-move}

{{signature:riwo.core.value-ref.assign-move}}

Move-assigns the stored string and returns the destination.

#### `riwo::u16value` {#value-ref-u16value}

{{signature:riwo.core.value-ref.u16value}}

Owning value using char16_t code units.

#### `riwo::u32value` {#value-ref-u32value}

{{signature:riwo.core.value-ref.u32value}}

Owning value using char32_t code units.

#### `riwo::basic_value_optl` {#value-ref-optional-template}

{{signature:riwo.core.value-ref.optional-template}}

Aliases optional<basic_value<CharT, StrArgs...>>.

#### `riwo::value_optl` {#value-ref-value-optl}

{{signature:riwo.core.value-ref.value-optl}}

Optional value using char code units.

#### `riwo::wvalue_optl` {#value-ref-wvalue-optl}

{{signature:riwo.core.value-ref.wvalue-optl}}

Optional value using wchar_t code units.

#### `riwo::u8value_optl` {#value-ref-u8value-optl}

{{signature:riwo.core.value-ref.u8value-optl}}

Optional value using char8_t code units.

#### `riwo::u16value_optl` {#value-ref-u16value-optl}

{{signature:riwo.core.value-ref.u16value-optl}}

Optional value using char16_t code units.

#### `riwo::u32value_optl` {#value-ref-u32value-optl}

{{signature:riwo.core.value-ref.u32value-optl}}

Optional value using char32_t code units.

### `parameter_map` {#parameter-map-class}

{{signature:riwo.core.parameter-map-class}}

An ordered vector-backed collection of string key/value pairs.

### `find` {#parameter-map-find}

{{signature:riwo.core.parameter-map-find}}

Finds a key without inserting it.

### `find` {#parameter-map-find-const}

{{signature:riwo.core.parameter-map-find-const}}

Performs a read-only lookup and returns end when the key is absent.

### `operator[]` {#parameter-map-subscript}

{{signature:riwo.core.parameter-map-subscript}}

Returns the value or inserts an empty value for a missing key.

### `operator[]` {#parameter-map-subscript-const}

{{signature:riwo.core.parameter-map-subscript-const}}

Returns the existing value and throws if the key is missing.

### `const_parameters` {#const-parameters-class}

{{signature:riwo.core.const-parameters-class}}

Provides read-only parameter lookup through a CRTP interface.

### `parameter` {#const-parameters-lookup}

{{signature:riwo.core.const-parameters-lookup}}

Returns the first matching parameter, or an empty optional.

### `contains_parameter` {#const-parameters-contains}

{{signature:riwo.core.const-parameters-contains}}

Checks whether a key is present.

### `parameter` {#const-parameters-index}

{{signature:riwo.core.const-parameters-index}}

Looks up the parameter at an ordered position.

### `parameters` {#const-parameters-items}

{{signature:riwo.core.const-parameters-items}}

Returns the underlying ordered parameter collection.

### `mutable_parameters` {#mutable-parameters-class}

{{signature:riwo.core.mutable-parameters-class}}

Adds mutation operations to the read-only parameter interface.

### `set_parameter` {#mutable-parameters-set}

{{signature:riwo.core.mutable-parameters-set}}

Sets or replaces a named value and returns the derived object for chaining.

### `unset_parameter` {#mutable-parameters-unset}

{{signature:riwo.core.mutable-parameters-unset}}

Removes the named parameter when present.

### Parameter containers and access overloads {#parameter-additional-types}

#### `riwo::key_t` {#parameter-ref-key-t}

{{signature:riwo.core.parameter-ref.key-t}}

Aliases `std::string`, the owning key type.

#### `riwo::kv_vector` {#parameter-ref-kv-vector}

{{signature:riwo.core.parameter-ref.kv-vector}}

Aliases the ordered vector of string/value pairs underlying `parameter_map`.

#### `parameter_map::operator[](std::string&&)` {#parameter-ref-subscript-move-key}

{{signature:riwo.core.parameter-ref.subscript-move-key}}

Looks up a matching key or appends an empty value, moving the string key on insertion. Reallocation can invalidate existing references and iterators.

#### `riwo::const_parameters::derived_t` {#parameter-ref-derived-t}

{{signature:riwo.core.parameter-ref.derived-t}}

Names the CRTP derived type used by mutable member return values.

#### `riwo::const_parameters::parameters_t` {#parameter-ref-parameters-t}

{{signature:riwo.core.parameter-ref.parameters-t}}

Aliases `parameter_map`, the borrowed collection type.

#### `riwo::const_parameters::value_t` {#parameter-ref-value-t}

{{signature:riwo.core.parameter-ref.value-t}}

Aliases `riwo::value`, the mapped type.

#### `riwo::const_parameters::const_parameters` {#parameter-ref-const-parameters}

{{signature:riwo.core.parameter-ref.const-parameters}}

Binds to the supplied parameter map without taking ownership. Supply a live map before calling any accessor.

#### `~const_parameters()` {#parameter-ref-const-parameters-destructor}

{{signature:riwo.core.parameter-ref.const-parameters-destructor}}

Destroys the wrapper. The caller continues to own the backing parameter map.

#### `riwo::const_parameters::contains_parameter` {#parameter-ref-contains-parameter-match}

{{signature:riwo.core.parameter-ref.contains-parameter-match}}

Finds the first matching key and compares its stored value with `expected_value`.

#### `riwo::const_parameters::contains_parameter` {#parameter-ref-contains-parameter-index}

{{signature:riwo.core.parameter-ref.contains-parameter-index}}

Returns whether the index is less than the number of pairs.

#### `riwo::mutable_parameters::parameters` {#parameter-ref-parameters}

{{signature:riwo.core.parameter-ref.parameters}}

Returns the backing map by mutable reference. The bound map must have been created as a mutable object and outlive the wrapper.

## Behavior {#behavior}

Construct a value from a supported scalar or formatted text, then use a `to_*()` function when parsing untrusted input. Each conversion returns an `optional`, so malformed or out-of-range input is reported as absence instead of an exception. `parameter_map::operator[]` inserts a missing key in the mutable overload, while lookup with `find()` never inserts.

{{snippet:core.value.convert-and-format}}

### Value storage and derived access {#value-storage-and-access}

`basic_value` owns the text in its protected `m_str`. `get()`, `to_string()`, conversions and dereference overloads expose the string with the value category described by their declarations. Copy or move the string out when it needs to outlive the value. `get<T>(args...)` selects `value_serializer<std::remove_cvref_t<T>, CharT>` and forwards the object and extra arguments. Its result type and conversions follow that serializer.

### Ordered parameter storage {#ordered-parameter-storage}

`parameter_map` inherits vector constructors and positional subscripting, and adds linear lookup by key. Lookup uses the first matching pair. A mutable lookup of a missing key appends an empty value. The const string lookup throws when the key is missing. As with the underlying vector, structural changes can invalidate references and iterators.

`const_parameters` stores its borrowed pointer in protected member `m_parameters`. `mutable_parameters` inherits its constructor and the const `parameters()` overload. Supply a live, writable backing map before using the mutable interface.

## Errors and boundary cases {#errors}

Numeric conversion failures produce an empty optional. The const `parameter_map::operator[]` overload throws `std::out_of_range` when the key is absent, so use `find()` or `const_parameters::parameter()` for a non-throwing lookup.

## Related documentation {#related}

- {{page:core.example.value}}
- {{page:module.core}}
