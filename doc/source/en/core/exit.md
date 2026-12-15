Requests that the default Riwo event loop stop and supplies the value returned by [`riwo::exec`](exec.md#exec).

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/core/execution.h>` and link the installed Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Declaration <a name="declarations"></a>

### `riwo::exit(int code)` <a name="exit"></a>

<!-- signature:riwo.core.exit -->

Pass the exit code for the active loop. Omitting `code` selects zero.

## Stop the event loop <a name="behavior"></a>

Pass `code` to control what the active call to `riwo::exec()` returns. The default is `0`. The first call while the loop is running selects its exit code. Calls made before `exec()` starts do not set the exit code for that run. To stop the loop as soon as a queued callback runs, schedule the call before entering `exec()`.

```cpp
#include <riwo/core/execution.h>

int main()
{
	riwo::post([] {
		riwo::exit(7);
	});
	return riwo::exec();
}
```

After the callback returns, `exec()` returns `7` and `main()` uses it as the process exit status.

## Threading and shutdown <a name="threading-and-shutdown"></a>

Call `exit()` from a handler or from another thread once the default loop is running. The call requests a stop and returns without waiting for `exec()` to finish. A handler that is already running can continue after the request. Pending handlers can remain queued and run if the loop starts again. Let operations finish or request cancellation first, then request the stop after the required completion handlers have run. Keep shared objects alive until all handlers that access them have finished or been discarded.

The stop applies to `riwo::io_context()`. For work driven by a separately owned `io_context_t`, call `stop()` on that context when it is ready to stop.

## Return value <a name="errors"></a>

`exit()` returns `void`. Handle application errors where they occur, then pass the chosen exit code to `exit()`. Read the code from the return value of `exec()`.

## See also <a name="related"></a>

- [`riwo::exec`](exec.md#exec)
- [Core event loop functions](execution-api.md)
- [Schedule and stop Core work](schedule-work.md)
- [Running tasks with Core execution](execution.md)
