Inspect and update named variables in the current process environment. Use a single-variable lookup for an application setting, or enumerate the environment when you need a map of all names and values.

- [Look up a variable]({{api:riwo.system.environment.get}})
- [Set a variable]({{api:riwo.system.environment.set}})
- [Enumerate variables]({{api:riwo.system.environment.all}})

## Header and CMake {#header-and-cmake}

Include `<riwo/system/environment.h>` and link the installed System component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS system)
target_link_libraries(app PRIVATE Riwo::system)
```

## Declarations {#declarations}

The following declarations are in namespace `riwo::system::environment`.

### `value_t` {#value-type}

{{signature:riwo.system.environment.value-type}}

A variable’s value as an owning string. A present variable can contain an empty string.

### `values_t` {#values-type}

{{signature:riwo.system.environment.values-type}}

A map of variable names to their values, returned by `all()`.

### `get` {#get}

{{signature:riwo.system.environment.get}}

Looks up `name`. Check the outer result for an operating-system error, then check the inner optional for the presence of the variable. An engaged optional holds the value, including an empty string.

### `set` {#set}

{{signature:riwo.system.environment.set}}

Creates `name` or replaces its value. Passing `false` for `overwrite` preserves an existing value. This is a change to the current process environment.

### `unset` {#unset}

{{signature:riwo.system.environment.unset}}

Removes `name`. Removing an already absent variable succeeds for a valid name.

### `all` {#all}

{{signature:riwo.system.environment.all}}

Enumerates the process environment into a new map. Later calls to `set()` or `unset()` leave that returned map independent of subsequent changes.

## Behavior {#behavior}

Set a variable, read its value, then remove it when its lifetime in the process ends. The example checks both levels of the lookup result before printing. A process started from a shell changes its own environment and the parent shell keeps its original values.

{{snippet:system.environment.set-read-unset}}

## Errors and boundary cases {#errors}

For a lookup, a failed outer result carries a system error in `result.error()`. A successful result with an empty inner optional means the variable is absent. For a write or removal, test the returned `sys_expected<>` and inspect its error on failure.

## Execution and lifetime {#execution-and-lifetime}

These are synchronous operations on process-wide state. The returned strings and map own their data. When multiple threads update the same name, coordinate the sequence if your application requires a read followed by a write to behave as one operation. In particular, the Windows implementation of `set(..., false)` first checks for the existing value, then issues a separate write if needed.

## Related documentation {#related}

- {{page:system.example.environment}}
- {{page:module.system}}
