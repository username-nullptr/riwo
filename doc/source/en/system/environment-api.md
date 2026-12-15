Inspect and update named variables in the current process environment. Use a single-variable lookup for an application setting, or enumerate the environment when you need a map of all names and values.

- [Look up a variable](environment-api.md#get)
- [Set a variable](environment-api.md#set)
- [Enumerate variables](environment-api.md#all)

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/system/environment.h>` and link the installed System component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS system)
target_link_libraries(app PRIVATE Riwo::system)
```

## Declarations <a name="declarations"></a>

The following declarations are in namespace `riwo::system::environment`.

### `value_t` <a name="value-type"></a>

<!-- signature:riwo.system.environment.value-type -->

A variable’s value as an owning string. A present variable can contain an empty string.

### `values_t` <a name="values-type"></a>

<!-- signature:riwo.system.environment.values-type -->

A map of variable names to their values, returned by `all()`.

### `get` <a name="get"></a>

<!-- signature:riwo.system.environment.get -->

Looks up `name`. Check the outer result for an operating-system error, then check the inner optional for the presence of the variable. An engaged optional holds the value, including an empty string.

### `set` <a name="set"></a>

<!-- signature:riwo.system.environment.set -->

Creates `name` or replaces its value. Passing `false` for `overwrite` preserves an existing value. This is a change to the current process environment.

### `unset` <a name="unset"></a>

<!-- signature:riwo.system.environment.unset -->

Removes `name`. Removing an already absent variable succeeds for a valid name.

### `all` <a name="all"></a>

<!-- signature:riwo.system.environment.all -->

Enumerates the process environment into a new map. Later calls to `set()` or `unset()` leave that returned map independent of subsequent changes.

## Behavior <a name="behavior"></a>

Set a variable, read its value, then remove it when its lifetime in the process ends. The example checks both levels of the lookup result before printing. A process started from a shell changes its own environment and the parent shell keeps its original values.

<!-- snippet:system.environment.set-read-unset -->
[`examples/system/environment.cpp`](../../../../examples/system/environment.cpp)
<!-- /snippet -->

## Errors and boundary cases <a name="errors"></a>

For a lookup, a failed outer result carries a system error in `result.error()`. A successful result with an empty inner optional means the variable is absent. For a write or removal, test the returned `sys_expected<>` and inspect its error on failure.

## Execution and lifetime <a name="execution-and-lifetime"></a>

These are synchronous operations on process-wide state. The returned strings and map own their data. When multiple threads update the same name, coordinate the sequence if your application requires a read followed by a write to behave as one operation. In particular, the Windows implementation of `set(..., false)` first checks for the existing value, then issues a separate write if needed.

## Related documentation <a name="related"></a>

- [System environment example](environment-example.md)
- [System Module](../modules/system-index.md)
