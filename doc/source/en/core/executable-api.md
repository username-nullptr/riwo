Locate a configuration or resource file relative to the running program. These functions use the process executable as their reference even when the application was launched from another working directory.

- [Resolve a relative path](executable-api.md#resolve)
- [Find the executable directory](executable-api.md#directory)

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/core/executable.h>` and link the installed Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Declarations <a name="declarations"></a>

The following declarations are in namespace `riwo::executable`.

### `path_t` <a name="path-type"></a>

<!-- signature:riwo.core.executable.path-type -->

The path type used by these functions. Use filesystem operations such as `parent_path()` or `filename()` directly on a successful result.

### `path` <a name="path"></a>

<!-- signature:riwo.core.executable.path -->

Returns the operating system’s path to the executable of the current process.

### `directory` <a name="directory"></a>

<!-- signature:riwo.core.executable.directory -->

Returns the parent directory of the path obtained from `path()`. Use it as the base directory for resources distributed with the application.

### `resolve` <a name="resolve"></a>

<!-- signature:riwo.core.executable.resolve -->

For a relative `value`, joins it to the executable directory. For an absolute `value`, uses the supplied path directly. Both forms apply `lexically_normal()`, which processes components such as `.` and `..` without querying the target file.

## Behavior <a name="behavior"></a>

To locate `config/app.ini` distributed alongside the executable, pass that relative path to `resolve()`. A successful result gives you a path you can pass to a file-opening API. The existence of the file and any permissions needed to open it are checked separately.

<!-- snippet:core.executable-paths.resolve -->
[`examples/core/executable_paths.cpp`](../../../../examples/core/executable_paths.cpp)
<!-- /snippet -->

## Errors and boundary cases <a name="errors"></a>

Test the `sys_expected` result before dereferencing it. `path()` reports an operating-system lookup failure through `result.error()`. `directory()` propagates that error, as does `resolve()` when it needs the executable directory. The absolute-path branch of `resolve()` only normalizes the supplied value.

## Execution and lifetime <a name="execution-and-lifetime"></a>

All three queries complete on the calling thread and return an owning `std::filesystem::path`. The input reference to `resolve()` is used during the call. Each invocation returns its own result.

## Related documentation <a name="related"></a>

- [Core executable paths example](executable-paths-example.md)
- [Core Module](../modules/core-index.md)
