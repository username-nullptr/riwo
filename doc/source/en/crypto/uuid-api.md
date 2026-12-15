Use `basic_uuid<CharT>` when the string character type matters, or use the `uuid` alias for the common narrow-character form. A UUID can hold parsed text, raw 16-byte data, or a generated identifier; check validity before reading its data or version.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/crypto/uuid.h>` and link Crypto.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS crypto)
target_link_libraries(app PRIVATE Riwo::crypto)
```

## Declarations <a name="declarations"></a>

### Versions and storage <a name="versions"></a>

#### `uuid_version::enumeration` <a name="version-enumeration"></a>

<!-- signature:riwo.crypto.uuid-version.enumeration -->

Identifies the recognized version nibble. `none` means that the value is invalid or its version/variant bits do not identify one of the supported versions.

#### `uuid_version::none` <a name="version-values"></a>

<!-- signature:riwo.crypto.uuid-version.none -->

Has numeric value 0. The version query returns it for absent data, an unsupported variant or an unrecognized version.

#### `uuid_version::v4` <a name="version-v4"></a>

<!-- signature:riwo.crypto.uuid-version.v4 -->

Has numeric value 4 and identifies the random-data version.

#### `uuid_version::v5` <a name="version-v5"></a>

<!-- signature:riwo.crypto.uuid-version.v5 -->

Has numeric value 5 and identifies the version derived from a namespace and name.

#### `uuid_version::v6` <a name="version-v6"></a>

<!-- signature:riwo.crypto.uuid-version.v6 -->

Has numeric value 6 and identifies a version with time-ordered fields.

#### `uuid_version::v7` <a name="version-v7"></a>

<!-- signature:riwo.crypto.uuid-version.v7 -->

Has numeric value 7 and identifies the version with a Unix timestamp field.

#### `uuid_version_enum` <a name="version-alias"></a>

<!-- signature:riwo.crypto.uuid-version-alias -->

Conveniently names the enum type nested under `uuid_version`.

#### `uuid_data_t` <a name="data-type"></a>

<!-- signature:riwo.crypto.uuid-data-type -->

Stores the 16 bytes of a UUID. It is useful when integrating with binary protocols or APIs that do not use the textual form.

### `basic_uuid<CharT>` <a name="basic-uuid"></a>

<!-- signature:riwo.crypto.basic-uuid -->

The character type is constrained by `riwo::concepts::character`. `string_t` and `string_view_t` follow it, while `data_t` is the same 16-byte representation for every character type.

#### `basic_uuid::char_t` <a name="basic-uuid-types"></a>

<!-- signature:riwo.crypto.basic-uuid.char-type -->

Names `CharT`, the character type used by textual input and output.

#### `basic_uuid::string_t` <a name="uuid-string-type"></a>

<!-- signature:riwo.crypto.basic-uuid.string-type -->

Names the owning string type returned by text conversion.

#### `basic_uuid::string_view_t` <a name="uuid-string-view-type"></a>

<!-- signature:riwo.crypto.basic-uuid.string-view-type -->

Names the borrowed string view type accepted by the parsing and name-based generation interfaces.

#### `basic_uuid::data_t` <a name="uuid-byte-data-type"></a>

<!-- signature:riwo.crypto.basic-uuid.data-type -->

Aliases `uuid_data_t`, the 16-byte representation shared by every character specialization.

#### `basic_uuid()` <a name="constructors"></a>

<!-- signature:riwo.crypto.basic-uuid.construct-default -->

Constructs an invalid UUID with no stored bytes.

#### `basic_uuid(data)` <a name="uuid-data-constructor"></a>

<!-- signature:riwo.crypto.basic-uuid.construct-data -->

Copies the 16 bytes into a valid UUID. Version recognition still depends on the input bits.

#### `basic_uuid(text)` <a name="uuid-text-constructor"></a>

<!-- signature:riwo.crypto.basic-uuid.construct-text -->

Parses 36-character hyphenated text, with optional surrounding braces. Malformed text yields an invalid UUID.

#### `basic_uuid(const basic_uuid&)` <a name="uuid-copy-constructor"></a>

<!-- signature:riwo.crypto.basic-uuid.construct-copy -->

Copies the stored bytes or preserves the invalid state of the source.

#### `operator=(const basic_uuid&)` <a name="assignment"></a>

<!-- signature:riwo.crypto.basic-uuid.copy-assign -->

Copies the stored bytes or invalid state into this object and returns it by reference.

#### `basic_uuid(const basic_uuid<CharT0>&)` <a name="uuid-cross-char-constructor"></a>

<!-- signature:riwo.crypto.basic-uuid.construct-cross-char -->

Copies the source UUID's bytes into this character specialization. An invalid source produces an invalid UUID.

#### `operator=(const basic_uuid<CharT0>&)` <a name="uuid-cross-char-assignment"></a>

<!-- signature:riwo.crypto.basic-uuid.cross-char-assign -->

Replaces the destination with the source bytes. Assigning an invalid source clears the destination bytes.

#### `operator=(const data_t&)` <a name="uuid-data-assignment"></a>

<!-- signature:riwo.crypto.basic-uuid.assign-data -->

Copies the 16 input bytes into the UUID and returns the updated object by reference.

#### `operator=(string_view_t)` <a name="uuid-text-assignment"></a>

<!-- signature:riwo.crypto.basic-uuid.assign-text -->

Replaces the UUID with the parsed text. Malformed text leaves the object invalid, even if it was valid before the assignment.

#### `operator==` <a name="comparison"></a>

<!-- signature:riwo.crypto.basic-uuid.equal -->

Compares stored bytes when both values are valid. Two invalid values are equal.

#### `operator<=>` <a name="uuid-compare"></a>

<!-- signature:riwo.crypto.basic-uuid.compare -->

Orders valid values lexicographically by their bytes. An invalid value sorts before a valid one.

#### Generate a random or time-based UUID <a name="generate"></a>

<!-- signature:riwo.crypto.basic-uuid.generate-template -->

Generates version 4 by default. The compile-time `Version` is constrained to 4, 6, or 7.

#### `generate_v5(const basic_uuid<CharT0>&, string_view_t)` <a name="generate-v5"></a>

<!-- signature:riwo.crypto.basic-uuid.generate-v5-uuid -->

Generates a version 5 UUID from the source namespace bytes and the UTF-8 name representation. An invalid namespace object yields an invalid UUID.

#### `generate_v5(const data_t&, string_view_t)` <a name="generate-v5-data"></a>

<!-- signature:riwo.crypto.basic-uuid.generate-v5-data -->

Derives version 5 using the supplied 16 namespace bytes. Failure to convert the name to UTF-8 yields an invalid UUID.

#### Generate from a runtime version <a name="generate-runtime"></a>

<!-- signature:riwo.crypto.basic-uuid.generate-runtime -->

Accepts versions 4, 6, or 7. Unsupported values return an invalid UUID.

#### `to_string(parcel)` <a name="inspect"></a>

<!-- signature:riwo.crypto.basic-uuid.to-string -->

Returns uppercase hyphenated text, with braces if `parcel` is true. An invalid UUID returns an empty string.

#### `operator string_t()` <a name="uuid-string-conversion"></a>

<!-- signature:riwo.crypto.basic-uuid.to-string-conversion -->

Returns the same owning string as `to_string()` with the default arguments.

#### `data()` <a name="uuid-data"></a>

<!-- signature:riwo.crypto.basic-uuid.data -->

Returns an optional copy of the 16 bytes. An invalid value returns an empty optional.

#### `operator*()` <a name="uuid-dereference"></a>

<!-- signature:riwo.crypto.basic-uuid.dereference -->

Returns the same optional byte copy as `data()`.

#### `version()` <a name="uuid-version"></a>

<!-- signature:riwo.crypto.basic-uuid.version -->

Checks the variant bits and version nibble. Returns `none` when the UUID has no recognized version.

#### `is_valid()` <a name="uuid-is-valid"></a>

<!-- signature:riwo.crypto.basic-uuid.is-valid -->

Reports whether the object contains bytes. Version recognition is a separate check.

#### `is_nil()` <a name="uuid-is-nil"></a>

<!-- signature:riwo.crypto.basic-uuid.is-nil -->

Returns true for a valid UUID whose 16 bytes are all zero.

#### `uuid` <a name="uuid-aliases"></a>

<!-- signature:riwo.crypto.uuid -->

Selects the `char` specialization of `basic_uuid`.

#### `wuuid` <a name="wuuid-alias"></a>

<!-- signature:riwo.crypto.wuuid -->

Selects the `wchar_t` specialization of `basic_uuid`.

## Behavior <a name="behavior"></a>

Parse external text and validate it before using bytes or a version. For example:

```cpp
riwo::crypto::uuid id("550e8400-e29b-41d4-a716-446655440000");
if( id.is_valid() )
{
	const auto text = id.to_string();
}
```

Generation and formatting do not require retaining caller buffers. Namespace based generation uses the exact name contents after converting them to UTF-8.

## Errors and lifetime <a name="errors"></a>

Invalid text, unsupported runtime versions, invalid namespace values and invalid character encodings produce an invalid UUID. These cases are reported through `is_valid()` and optional data rather than an exception. Input views are read during the call and are not retained. Version 4/6/7 generation uses `std::random_device` through the implementation's random engine. Use `secure_random_bytes()` when the application specifically requires bytes from the platform secure random source.

## Related documentation <a name="related"></a>

- [SHA hashes and HMAC-SHA-256](hash-api.md)
- [Hash, encode, and verify data](hash-encode-verify.md)
- [Crypto Module](../modules/crypto-index.md)
