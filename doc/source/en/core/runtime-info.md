Query the linked library, inspect the environment’s text encoding information, and identify the calling thread.

## Header and CMake <a name="header-and-cmake"></a>

```cpp
#include <riwo/core/global.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Detailed description <a name="behavior"></a>

Use `version_string()` to report the linked version and `text_code()` for a platform-dependent environment description. An environment locale can include both a language and an encoding.

### Example <a name="example"></a>

```cpp
auto version = riwo::version_string();
auto caller = riwo::this_thread_id();
```

## Errors and lifetime <a name="errors"></a>

Copy any environment-backed string before changing the process environment. Forced termination bypasses normal cleanup, including stack unwinding.

## Declarations <a name="declarations"></a>

### `riwo::version_string` <a name="version"></a>

<!-- signature:riwo.core.runtime-info.version -->

Returns a borrowed pointer to the compiled Riwo version string.

### `riwo::text_code` <a name="text-code"></a>

<!-- signature:riwo.core.runtime-info.text-code -->

On Unix and Apple platforms returns the current `LANG` environment string. On Windows looks up the process ANSI code page by number. Missing or unrecognized results yield `"Unknown"`.

### `riwo::this_thread_id` <a name="thread-id"></a>

<!-- signature:riwo.core.runtime-info.thread-id -->

Returns the calling thread’s `std::thread::id`. It can be compared with the ID held by a worker handle.

### `riwo::forced_termination` <a name="forced-termination"></a>

<!-- signature:riwo.core.runtime-info.forced-termination -->

Terminates the current process immediately. It cannot return to the caller. For an orderly exit from the Riwo event loop use `riwo::exit()` instead.

## See also <a name="related"></a>

- [SDK version and build features](build-features.md)
- [riwo::exit()](exit.md)
- [jthread class](jthread.md)
