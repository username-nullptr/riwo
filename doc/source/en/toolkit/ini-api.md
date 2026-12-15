`basic_ini` stores named INI groups and keys, converts values through `basic_value`, and reads or writes a file through the associated executor.

## Header and CMake {#header-and-cmake}

Include `<riwo/toolkit/ini.h>` or `<riwo/toolkit.h>`, then link the Toolkit component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS toolkit)
target_link_libraries(app PRIVATE Riwo::toolkit)
```

## Types and value access {#declarations}

### `basic_ini` and character aliases {#ref-basic-ini}

{{signature:riwo.toolkit.basic-ini}}

`ini`, `u8ini`, `u16ini`, `u32ini`, and `wini` select `char`, `char8_t`, `char16_t`, `char32_t`, and `wchar_t` respectively. The second template argument selects the executor used for file operations. The default is `asio::any_io_executor`.

### Group and key pairs {#ref-basic-ini-group-key}

{{signature:riwo.toolkit.basic-ini.group-key}}

Use `group_key{group, key}` to address one entry. A pair or two element tuple can also be converted to this value. `read()` returns an empty optional when a key has no value. `write()` inserts or replaces it.

`operator[](group_key)` returns the stored value. A non-const subscript inserts a default value when the entry is absent. Use `read()` when absence must remain distinct from a default constructed value. The string overloads of `read()` and `write()` accept a `group/key` path containing exactly one slash.

The two-argument `operator[]` overloads are available only when `RIWO_CPLUSPLUS >= 202100L`. In earlier language modes, pass a `group_key` instead.

### Group key collections {#ref-basic-ini-keys}

{{signature:riwo.toolkit.basic-ini-keys}}

`basic_ini_keys` represents one group's key/value map. Its const subscript and `read()` return an optional. A mutable subscript inserts a value. Iterate a group to enumerate its entries, or use `find()` and `size()` for lookup and inspection.

## Load and save a file {#file-operations}

### `load()` and `load_or()` {#ref-basic-ini-load}

{{signature:riwo.toolkit.basic-ini.load}}

Pass a file path to read a specific file, or use the overload without a path to read the filename stored in the object. `load()` reports a missing or unreadable file through the selected completion token. `load_or()` succeeds with an empty data set when the file does not exist. After parsing succeeds, both methods merge the loaded entries into the current data. Loaded values replace matching group/key entries, while entries absent from the file remain in memory. In particular, `load_or()` on a missing file leaves existing data unchanged.

By default, `load()`, `load_or()` and `sync()` run synchronously, return `void` on success and throw `riwo::system_error` on a file error. Pass a writable error code to handle failures explicitly, as in the example below. For asynchronous work, use a supported token such as `riwo::use_future` and keep the executor running. The public overloads exclude `detached`.

### `sync()` {#ref-basic-ini-sync}

{{signature:riwo.toolkit.basic-ini.sync}}

`sync()` writes the current data to the stored filename, or to the supplied path. It creates or replaces the file contents. The call is synchronous by default and reports file errors through its completion token.

### Periodic saving and cancellation {#ref-basic-ini-set-sync-period}

{{signature:riwo.toolkit.basic-ini.set-sync-period}}

`set_sync_period()` converts the duration to milliseconds before scheduling periodic saves. A positive duration shorter than one millisecond becomes zero and disables the timer. `set_sync_on_delete()` opts into saving during destruction. Periodic work is not a substitute for an explicit `sync()` when the application needs to observe a write result. `cancel()` cancels outstanding file operations accepted by the object.

## Build an INI file {#behavior}

This example loads an optional file, updates a few values, and reports write errors from an explicit save.

{{snippet:toolkit.ini.load-sync}}

Use `data()` to copy the complete map. `set_data()` merges the supplied entries into the current map, replacing matching group/key values and preserving entries that were not supplied. `clear()` empties the current map. `file_name()` returns the currently associated path. `get_executor()` returns the executor used for file work.

## Threading and errors {#errors}

Different `basic_ini` objects can be used independently. File jobs for one object are serialized internally. Concurrent calls and completion handlers that access the same object's mutable state must still be serialized by the application. The returned iterators and references are invalidated by mutations that alter their underlying maps.

Validate a textual `group/key` path before calling `read()` or `write()`, or pass a `group_key` directly. Both path overloads are `noexcept`. If the internal parser throws because the path fails to split into two components, the process calls `std::terminate()`. A missing key on a valid path returns an empty optional from `read()`. Calling `group()` for an absent group throws `riwo::runtime_error`.

The selected completion token controls how file errors are reported. Cancellation can interrupt pending asynchronous work.

## Complete public declarations {#full-declarations}

The blocks below list the complete public signatures, including overloads. The sections above explain how the APIs behave and how to use them.

### INI types and operations {#reference-ini}

#### `riwo::toolkit::basic_ini_keys::char_t` {#ref-basic-ini-keys-char-t}

{{signature:riwo.toolkit.basic-ini-keys.char-t}}

Character type used for key names and value text.

#### `riwo::toolkit::basic_ini_keys::string_t` {#ref-basic-ini-keys-string-t}

{{signature:riwo.toolkit.basic-ini-keys.string-t}}

Owning string type used to store normalized keys.

#### `riwo::toolkit::basic_ini_keys::value_t` {#ref-basic-ini-keys-value-t}

{{signature:riwo.toolkit.basic-ini-keys.value-t}}

Stored value type with the conversions provided by `basic_value`.

#### `riwo::toolkit::basic_ini_keys::map_t` {#ref-basic-ini-keys-map-t}

{{signature:riwo.toolkit.basic-ini-keys.map-t}}

Backing map from normalized key strings to values, parameterized by `Map` and `MapArgs...`.

#### `riwo::toolkit::basic_ini_keys::format_string` {#ref-basic-ini-keys-format-string}

{{signature:riwo.toolkit.basic-ini-keys.format-string}}

Format-string type used to construct a stored value from formatted text and its arguments.

#### `riwo::toolkit::basic_ini_keys::basic_ini_keys` {#ref-basic-ini-keys-constructor}

{{signature:riwo.toolkit.basic-ini-keys.constructor}}

Constructs a key collection with no entries.

#### `riwo::toolkit::basic_ini_keys::~basic_ini_keys` {#ref-basic-ini-keys-destructor}

{{signature:riwo.toolkit.basic-ini-keys.destructor}}

Destroys the collection and releases its stored values.

#### `riwo::toolkit::basic_ini_keys::read` {#ref-basic-ini-keys-read-path}

{{signature:riwo.toolkit.basic-ini-keys.read.path}}

Returns a copy of the value for one key, or an empty optional if missing. Spaces in the key name are converted to underscores.

#### `riwo::toolkit::basic_ini_keys::write` {#ref-basic-ini-keys-write-path}

{{signature:riwo.toolkit.basic-ini-keys.write.path}}

Inserts or replaces one value. Spaces in the key name are converted to underscores before lookup.

#### `riwo::toolkit::basic_ini_keys::operator[]` {#ref-basic-ini-keys-key-subscript-const}

{{signature:riwo.toolkit.basic-ini-keys.key-subscript.const}}

Looks up one key without inserting it and returns the same optional copy as `read()`.

#### `riwo::toolkit::basic_ini_keys::operator[]` {#ref-basic-ini-keys-key-subscript-mutable}

{{signature:riwo.toolkit.basic-ini-keys.key-subscript.mutable}}

Returns a reference to the stored value, inserting a default-constructed value if the key is absent.

#### `riwo::toolkit::basic_ini_keys::iterator` {#ref-basic-ini-keys-iterator}

{{signature:riwo.toolkit.basic-ini-keys.iterator}}

Iterator over the key collection that allows changing mapped values.

#### `riwo::toolkit::basic_ini_keys::const_iterator` {#ref-basic-ini-keys-const-iterator}

{{signature:riwo.toolkit.basic-ini-keys.const-iterator}}

Read-only iterator over the key collection.

#### `riwo::toolkit::basic_ini_keys::reverse_iterator` {#ref-basic-ini-keys-reverse-iterator}

{{signature:riwo.toolkit.basic-ini-keys.reverse-iterator}}

Reverse iterator over the key collection with mutable access to mapped values.

#### `riwo::toolkit::basic_ini_keys::const_reverse_iterator` {#ref-basic-ini-keys-const-reverse-iterator}

{{signature:riwo.toolkit.basic-ini-keys.const-reverse-iterator}}

Read-only reverse iterator over the key collection.

#### `riwo::toolkit::basic_ini_keys::begin` {#ref-basic-ini-keys-begin-overload-1}

{{signature:riwo.toolkit.basic-ini-keys.begin.overload-1}}

Returns the mutable overload's iterator for the first entry in the key collection.

#### `riwo::toolkit::basic_ini_keys::cbegin` {#ref-basic-ini-keys-cbegin}

{{signature:riwo.toolkit.basic-ini-keys.cbegin}}

Explicitly requests a read-only iterator for the first entry, even on a mutable key collection.

#### `riwo::toolkit::basic_ini_keys::begin` {#ref-basic-ini-keys-begin-overload-2}

{{signature:riwo.toolkit.basic-ini-keys.begin.overload-2}}

Returns a read-only iterator for the first entry in a const key collection.

#### `riwo::toolkit::basic_ini_keys::end` {#ref-basic-ini-keys-end-overload-1}

{{signature:riwo.toolkit.basic-ini-keys.end.overload-1}}

Returns the mutable overload's iterator for the forward past-the-end position in the key collection.

#### `riwo::toolkit::basic_ini_keys::cend` {#ref-basic-ini-keys-cend}

{{signature:riwo.toolkit.basic-ini-keys.cend}}

Explicitly requests a read-only iterator for the forward past-the-end position, even on a mutable key collection.

#### `riwo::toolkit::basic_ini_keys::end` {#ref-basic-ini-keys-end-overload-2}

{{signature:riwo.toolkit.basic-ini-keys.end.overload-2}}

Returns a read-only iterator for the forward past-the-end position in a const key collection.

#### `riwo::toolkit::basic_ini_keys::rbegin` {#ref-basic-ini-keys-rbegin-overload-1}

{{signature:riwo.toolkit.basic-ini-keys.rbegin.overload-1}}

Returns the mutable overload's iterator for the first entry in reverse order in the key collection.

#### `riwo::toolkit::basic_ini_keys::crbegin` {#ref-basic-ini-keys-crbegin}

{{signature:riwo.toolkit.basic-ini-keys.crbegin}}

Explicitly requests a read-only iterator for the first entry in reverse order, even on a mutable key collection.

#### `riwo::toolkit::basic_ini_keys::rbegin` {#ref-basic-ini-keys-rbegin-overload-2}

{{signature:riwo.toolkit.basic-ini-keys.rbegin.overload-2}}

Returns a read-only iterator for the first entry in reverse order in a const key collection.

#### `riwo::toolkit::basic_ini_keys::rend` {#ref-basic-ini-keys-rend-overload-1}

{{signature:riwo.toolkit.basic-ini-keys.rend.overload-1}}

Returns the mutable overload's iterator for the reverse past-the-end position in the key collection.

#### `riwo::toolkit::basic_ini_keys::crend` {#ref-basic-ini-keys-crend}

{{signature:riwo.toolkit.basic-ini-keys.crend}}

Explicitly requests a read-only iterator for the reverse past-the-end position, even on a mutable key collection.

#### `riwo::toolkit::basic_ini_keys::rend` {#ref-basic-ini-keys-rend-overload-2}

{{signature:riwo.toolkit.basic-ini-keys.rend.overload-2}}

Returns a read-only iterator for the reverse past-the-end position in a const key collection.

#### `riwo::toolkit::basic_ini_keys::find` {#ref-basic-ini-keys-find-overload-1}

{{signature:riwo.toolkit.basic-ini-keys.find.overload-1}}

Looks up a normalized key name without inserting an entry. Returns a mutable iterator or `end()` if absent.

#### `riwo::toolkit::basic_ini_keys::find` {#ref-basic-ini-keys-find-overload-2}

{{signature:riwo.toolkit.basic-ini-keys.find.overload-2}}

Looks up a normalized key name in a const collection, returning a read-only iterator or `end()`.

#### `riwo::toolkit::basic_ini_keys::clear` {#ref-basic-ini-keys-clear}

{{signature:riwo.toolkit.basic-ini-keys.clear}}

Removes every key and value in this group.

#### `riwo::toolkit::basic_ini_keys::size` {#ref-basic-ini-keys-size}

{{signature:riwo.toolkit.basic-ini-keys.size}}

Returns the number of keys currently stored in this group.

#### `riwo::toolkit::basic_ini::char_t` {#ref-basic-ini-char-t}

{{signature:riwo.toolkit.basic-ini.char-t}}

Character type for group names, key names and INI values.

#### `riwo::toolkit::basic_ini::executor_type` {#ref-basic-ini-executor-type}

{{signature:riwo.toolkit.basic-ini.executor-type}}

Executor type supplied as the `Exec` template argument.

#### `riwo::toolkit::basic_ini::executor_t` {#ref-basic-ini-executor-t}

{{signature:riwo.toolkit.basic-ini.executor-t}}

Alias for `executor_type`, used by the constructor constraints and executor getter.

#### `riwo::toolkit::basic_ini::map_temp` {#ref-basic-ini-map-temp}

{{signature:riwo.toolkit.basic-ini.map-temp}}

Rebinds the configured map template to the supplied key, value and policy arguments.

#### `riwo::toolkit::basic_ini::ini_keys_t` {#ref-basic-ini-ini-keys-t}

{{signature:riwo.toolkit.basic-ini.ini-keys-t}}

Key collection stored for each INI group.

#### `riwo::toolkit::basic_ini::string_t` {#ref-basic-ini-string-t}

{{signature:riwo.toolkit.basic-ini.string-t}}

Owning string type for names and other INI text.

#### `riwo::toolkit::basic_ini::group_map_t` {#ref-basic-ini-group-map-t}

{{signature:riwo.toolkit.basic-ini.group-map-t}}

Backing map from normalized group names to the associated key collections.

#### `riwo::toolkit::basic_ini::string_vector_t` {#ref-basic-ini-string-vector-t}

{{signature:riwo.toolkit.basic-ini.string-vector-t}}

Character-matched string collection used when splitting a textual group/key path.

#### `riwo::toolkit::basic_ini::path_t` {#ref-basic-ini-path-t}

{{signature:riwo.toolkit.basic-ini.path-t}}

Filesystem path type used by the INI file operations.

#### `riwo::toolkit::basic_ini::value_t` {#ref-basic-ini-value-t}

{{signature:riwo.toolkit.basic-ini.value-t}}

Value type stored under each key.

#### `riwo::toolkit::basic_ini::unit_data_t` {#ref-basic-ini-unit-data-t}

{{signature:riwo.toolkit.basic-ini.unit-data-t}}

Map of key names to values in one group of a data snapshot.

#### `riwo::toolkit::basic_ini::data_t` {#ref-basic-ini-data-t}

{{signature:riwo.toolkit.basic-ini.data-t}}

Snapshot representation mapping group names to their key/value maps. Used by `data()` and `set_data()`.

#### `riwo::toolkit::basic_ini::group_key::group_key` {#ref-basic-ini-group-key-constructor}

{{signature:riwo.toolkit.basic-ini.group-key.constructor}}

Copies the two names in group-then-key order and replaces spaces in each with underscores.

#### `riwo::toolkit::basic_ini::group_key::group_key` {#ref-basic-ini-group-key-constructor-pair}

{{signature:riwo.toolkit.basic-ini.group-key.constructor.pair}}

Uses `pair.first` for the group and `pair.second` for the key, normalizing spaces in both names.

#### `riwo::toolkit::basic_ini::group_key::group_key` {#ref-basic-ini-group-key-constructor-tuple}

{{signature:riwo.toolkit.basic-ini.group-key.constructor.tuple}}

Uses tuple element zero for the group and element one for the key, normalizing both names.

#### `riwo::toolkit::basic_ini::basic_ini` {#ref-basic-ini-context-constructor}

{{signature:riwo.toolkit.basic-ini.context-constructor}}

Takes the executor from the supplied context and associates an optional path. Call `load()` to read the file.

#### `riwo::toolkit::basic_ini::basic_ini` {#ref-basic-ini-executor-constructor}

{{signature:riwo.toolkit.basic-ini.executor-constructor}}

Uses a compatible executor directly and associates an optional path without loading data.

#### `riwo::toolkit::basic_ini::basic_ini` {#ref-basic-ini-file-name-constructor}

{{signature:riwo.toolkit.basic-ini.file-name-constructor}}

Uses Riwo's default I/O context and associates the path for later file operations.

#### `riwo::toolkit::basic_ini::basic_ini` {#ref-basic-ini-context-data-constructor}

{{signature:riwo.toolkit.basic-ini.context-data-constructor}}

Gets the executor from a context and initializes the in-memory groups and keys from the supplied data.

#### `riwo::toolkit::basic_ini::basic_ini` {#ref-basic-ini-executor-data-constructor}

{{signature:riwo.toolkit.basic-ini.executor-data-constructor}}

Uses the supplied compatible executor and initializes the in-memory data. The optional filename is available for later file operations.

#### `riwo::toolkit::basic_ini::basic_ini` {#ref-basic-ini-data-constructor}

{{signature:riwo.toolkit.basic-ini.data-constructor}}

Uses the default I/O context and initializes the in-memory data, with an optional associated path.

#### `riwo::toolkit::basic_ini::~basic_ini` {#ref-basic-ini-destructor}

{{signature:riwo.toolkit.basic-ini.destructor}}

If saving on destruction was enabled, attempts one synchronous save and discards its error. Save explicitly when the result matters.

#### `riwo::toolkit::basic_ini::basic_ini` {#ref-basic-ini-move-constructor}

{{signature:riwo.toolkit.basic-ini.move-constructor}}

Transfers the INI state and leaves the source with an empty implementation using the same executor.

#### `riwo::toolkit::basic_ini::operator =` {#ref-basic-ini-move-assignment}

{{signature:riwo.toolkit.basic-ini.move-assignment}}

Replaces the current state with the source state. The source is then reset to an empty implementation with the same executor.

#### `riwo::toolkit::basic_ini::basic_ini` {#ref-basic-ini-compatible-executor-constructor}

{{signature:riwo.toolkit.basic-ini.compatible-executor-constructor}}

Moves INI state into a specialization with a different compatible executor type.

#### `riwo::toolkit::basic_ini::operator =` {#ref-basic-ini-compatible-executor-assignment}

{{signature:riwo.toolkit.basic-ini.compatible-executor-assignment}}

Replaces current INI state with state moved from a specialization using a compatible executor type.

#### `riwo::toolkit::basic_ini::read` {#ref-basic-ini-read-group-key}

{{signature:riwo.toolkit.basic-ini.read.group-key}}

Finds the normalized group and key. Returns an optional copy, empty if either name is absent.

#### `riwo::toolkit::basic_ini::read` {#ref-basic-ini-read-path}

{{signature:riwo.toolkit.basic-ini.read.path}}

Splits a `group/key` path and returns an optional copy of the value. Supply exactly one slash and use this overload when the target is already expressed as text.

#### `riwo::toolkit::basic_ini::write` {#ref-basic-ini-write-group-key}

{{signature:riwo.toolkit.basic-ini.write.group-key}}

Inserts or replaces the value at the supplied group/key and creates a missing group if needed.

#### `riwo::toolkit::basic_ini::write` {#ref-basic-ini-write-path}

{{signature:riwo.toolkit.basic-ini.write.path}}

Splits a `group/key` path with one slash, then inserts or replaces that entry.

#### `riwo::toolkit::basic_ini::group` {#ref-basic-ini-group-const}

{{signature:riwo.toolkit.basic-ini.group.const}}

Borrows an existing group's key collection for read-only access. A missing group raises `riwo::runtime_error`.

#### `riwo::toolkit::basic_ini::group` {#ref-basic-ini-group-mutable}

{{signature:riwo.toolkit.basic-ini.group.mutable}}

Borrows a mutable key collection from an existing group. A missing group raises `riwo::runtime_error`. Use the mutable subscript to create it.

#### `riwo::toolkit::basic_ini::operator[]` {#ref-basic-ini-group-subscript-const}

{{signature:riwo.toolkit.basic-ini.group-subscript.const}}

Returns a read-only reference to an existing group, with the same missing-group behavior as `group()`.

#### `riwo::toolkit::basic_ini::operator[]` {#ref-basic-ini-group-subscript-mutable}

{{signature:riwo.toolkit.basic-ini.group-subscript.mutable}}

Returns a mutable reference, creating an empty group if the name was absent.

#### `riwo::toolkit::basic_ini::operator[]` {#ref-basic-ini-group-key-subscript-const}

{{signature:riwo.toolkit.basic-ini.group-key-subscript.const}}

Reads through the const group lookup and returns a value by copy. Prefer `read()` to represent absence explicitly.

#### `riwo::toolkit::basic_ini::operator[]` {#ref-basic-ini-group-key-subscript-mutable}

{{signature:riwo.toolkit.basic-ini.group-key-subscript.mutable}}

Returns the stored value by reference, creating a missing group or key before returning.

#### `riwo::toolkit::basic_ini::operator[]` {#ref-basic-ini-two-key-subscript-const}

{{signature:riwo.toolkit.basic-ini.two-key-subscript.const}}

Takes separate group and key arguments and returns a value copy using the const lookup. Available in the supported language modes with multidimensional subscripting.

#### `riwo::toolkit::basic_ini::operator[]` {#ref-basic-ini-two-key-subscript-mutable}

{{signature:riwo.toolkit.basic-ini.two-key-subscript.mutable}}

Takes separate group and key arguments and returns a mutable reference, inserting missing entries. Available in supported language modes with multidimensional subscripting.

#### `riwo::toolkit::basic_ini::iterator` {#ref-basic-ini-iterator}

{{signature:riwo.toolkit.basic-ini.iterator}}

Iterator over the group map that allows changing mapped values.

#### `riwo::toolkit::basic_ini::const_iterator` {#ref-basic-ini-const-iterator}

{{signature:riwo.toolkit.basic-ini.const-iterator}}

Read-only iterator over the group map.

#### `riwo::toolkit::basic_ini::reverse_iterator` {#ref-basic-ini-reverse-iterator}

{{signature:riwo.toolkit.basic-ini.reverse-iterator}}

Reverse iterator over the group map with mutable access to mapped values.

#### `riwo::toolkit::basic_ini::const_reverse_iterator` {#ref-basic-ini-const-reverse-iterator}

{{signature:riwo.toolkit.basic-ini.const-reverse-iterator}}

Read-only reverse iterator over the group map.

#### `riwo::toolkit::basic_ini::begin` {#ref-basic-ini-begin-overload-1}

{{signature:riwo.toolkit.basic-ini.begin.overload-1}}

Returns the mutable overload's iterator for the first entry in the group map.

#### `riwo::toolkit::basic_ini::cbegin` {#ref-basic-ini-cbegin}

{{signature:riwo.toolkit.basic-ini.cbegin}}

Explicitly requests a read-only iterator for the first entry, even on a mutable group map.

#### `riwo::toolkit::basic_ini::begin` {#ref-basic-ini-begin-overload-2}

{{signature:riwo.toolkit.basic-ini.begin.overload-2}}

Returns a read-only iterator for the first entry in a const group map.

#### `riwo::toolkit::basic_ini::end` {#ref-basic-ini-end-overload-1}

{{signature:riwo.toolkit.basic-ini.end.overload-1}}

Returns the mutable overload's iterator for the forward past-the-end position in the group map.

#### `riwo::toolkit::basic_ini::cend` {#ref-basic-ini-cend}

{{signature:riwo.toolkit.basic-ini.cend}}

Explicitly requests a read-only iterator for the forward past-the-end position, even on a mutable group map.

#### `riwo::toolkit::basic_ini::end` {#ref-basic-ini-end-overload-2}

{{signature:riwo.toolkit.basic-ini.end.overload-2}}

Returns a read-only iterator for the forward past-the-end position in a const group map.

#### `riwo::toolkit::basic_ini::rbegin` {#ref-basic-ini-rbegin-overload-1}

{{signature:riwo.toolkit.basic-ini.rbegin.overload-1}}

Returns the mutable overload's iterator for the first entry in reverse order in the group map.

#### `riwo::toolkit::basic_ini::crbegin` {#ref-basic-ini-crbegin}

{{signature:riwo.toolkit.basic-ini.crbegin}}

Explicitly requests a read-only iterator for the first entry in reverse order, even on a mutable group map.

#### `riwo::toolkit::basic_ini::rbegin` {#ref-basic-ini-rbegin-overload-2}

{{signature:riwo.toolkit.basic-ini.rbegin.overload-2}}

Returns a read-only iterator for the first entry in reverse order in a const group map.

#### `riwo::toolkit::basic_ini::rend` {#ref-basic-ini-rend-overload-1}

{{signature:riwo.toolkit.basic-ini.rend.overload-1}}

Returns the mutable overload's iterator for the reverse past-the-end position in the group map.

#### `riwo::toolkit::basic_ini::crend` {#ref-basic-ini-crend}

{{signature:riwo.toolkit.basic-ini.crend}}

Explicitly requests a read-only iterator for the reverse past-the-end position, even on a mutable group map.

#### `riwo::toolkit::basic_ini::rend` {#ref-basic-ini-rend-overload-2}

{{signature:riwo.toolkit.basic-ini.rend.overload-2}}

Returns a read-only iterator for the reverse past-the-end position in a const group map.

#### `riwo::toolkit::basic_ini::load_or` {#ref-basic-ini-load-or}

{{signature:riwo.toolkit.basic-ini.load-or}}

Uses the supplied nonempty path as the stored filename. Loads and merges file entries if it exists. A missing file succeeds without changing the in-memory data.

#### `riwo::toolkit::basic_ini::load` {#ref-basic-ini-load-stored-path}

{{signature:riwo.toolkit.basic-ini.load-stored-path}}

Loads the associated filename and merges the parsed entries. A missing file is reported through the completion token.

#### `riwo::toolkit::basic_ini::load_or` {#ref-basic-ini-load-or-stored-path}

{{signature:riwo.toolkit.basic-ini.load-or-stored-path}}

Loads from the stored filename if the file exists. A missing file counts as success and preserves existing entries.

#### `riwo::toolkit::basic_ini::sync` {#ref-basic-ini-sync-stored-path}

{{signature:riwo.toolkit.basic-ini.sync-stored-path}}

Writes the current data to the associated path. Use the completion result to check for file errors.

#### `riwo::toolkit::basic_ini::set_sync_on_delete` {#ref-basic-ini-set-sync-on-delete}

{{signature:riwo.toolkit.basic-ini.set-sync-on-delete}}

Enables or disables an attempted save during destruction. Calling without an argument enables it.

#### `riwo::toolkit::basic_ini::sync_period` {#ref-basic-ini-sync-period}

{{signature:riwo.toolkit.basic-ini.sync-period}}

Returns the periodic save interval in milliseconds. Zero means no periodic save is configured.

#### `riwo::toolkit::basic_ini::sync_on_delete` {#ref-basic-ini-sync-on-delete}

{{signature:riwo.toolkit.basic-ini.sync-on-delete}}

Reports whether saving on destruction is enabled. It starts disabled.

#### `riwo::toolkit::basic_ini::cancel` {#ref-basic-ini-cancel}

{{signature:riwo.toolkit.basic-ini.cancel}}

Requests cancellation of pending file operations tracked by this object.

#### `riwo::toolkit::basic_ini::find` {#ref-basic-ini-find-overload-1}

{{signature:riwo.toolkit.basic-ini.find.overload-1}}

Looks up a normalized group name without inserting an entry. Returns a mutable iterator or `end()` if absent.

#### `riwo::toolkit::basic_ini::find` {#ref-basic-ini-find-overload-2}

{{signature:riwo.toolkit.basic-ini.find.overload-2}}

Looks up a normalized group name in a const collection, returning a read-only iterator or `end()`.

#### `riwo::toolkit::basic_ini::clear` {#ref-basic-ini-clear}

{{signature:riwo.toolkit.basic-ini.clear}}

Removes all groups and keys from memory. Call `sync()` to write the resulting state to disk.

#### `riwo::toolkit::basic_ini::size` {#ref-basic-ini-size}

{{signature:riwo.toolkit.basic-ini.size}}

Returns the number of INI groups rather than the total number of keys.

#### `riwo::toolkit::basic_ini::set_data` {#ref-basic-ini-set-data}

{{signature:riwo.toolkit.basic-ini.set-data}}

Merges the supplied group/key mappings, overwriting matching values and preserving keys not supplied.

#### `riwo::toolkit::basic_ini::data` {#ref-basic-ini-data}

{{signature:riwo.toolkit.basic-ini.data}}

Returns an owning copy of the complete group/key mapping.

#### `riwo::toolkit::basic_ini::file_name` {#ref-basic-ini-file-name}

{{signature:riwo.toolkit.basic-ini.file-name}}

Returns a copy of the path associated with later file operations.

#### `riwo::toolkit::basic_ini::get_executor` {#ref-basic-ini-get-executor}

{{signature:riwo.toolkit.basic-ini.get-executor}}

Returns the associated executor by value.

#### `riwo::toolkit::ini` {#ref-ini}

{{signature:riwo.toolkit.ini}}

The `char` specialization using the default INI executor and map types.

#### `riwo::toolkit::u8ini` {#ref-u8ini}

{{signature:riwo.toolkit.u8ini}}

The `char8_t` specialization for INI text using UTF-8 code units.

#### `riwo::toolkit::u16ini` {#ref-u16ini}

{{signature:riwo.toolkit.u16ini}}

The `char16_t` specialization using 16-bit text code units.

#### `riwo::toolkit::u32ini` {#ref-u32ini}

{{signature:riwo.toolkit.u32ini}}

The `char32_t` specialization using 32-bit text code units.

#### `riwo::toolkit::wini` {#ref-wini}

{{signature:riwo.toolkit.wini}}

The `wchar_t` specialization using the platform's wide character type.

## Related pages {#related}

- {{page:toolkit.example.ini}} demonstrates loading, editing, and saving values.
- {{page:api.toolkit.configuration}} uses INI values as one source for application configuration.
- {{page:module.toolkit}} lists the Toolkit module APIs.
