Requests that the default Riwo event loop stop and supplies the value returned by {{api:riwo.core.exec}}.

## Header and CMake {#header-and-cmake}

Include `<riwo/core/execution.h>` and link the installed Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Declaration {#declarations}

### `riwo::exit(int code)` {#exit}

{{signature:riwo.core.exit}}

Pass the exit code for the active loop. Omitting `code` selects zero.

## Stop the event loop {#behavior}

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

## Threading and shutdown {#threading-and-shutdown}

Call `exit()` from a handler or from another thread once the default loop is running. The call requests a stop and returns without waiting for `exec()` to finish. A handler that is already running can continue after the request. Pending handlers can remain queued and run if the loop starts again. Let operations finish or request cancellation first, then request the stop after the required completion handlers have run. Keep shared objects alive until all handlers that access them have finished or been discarded.

The stop applies to `riwo::io_context()`. For work driven by a separately owned `io_context_t`, call `stop()` on that context when it is ready to stop.

## Return value {#errors}

`exit()` returns `void`. Handle application errors where they occur, then pass the chosen exit code to `exit()`. Read the code from the return value of `exec()`.

## See also {#related}

- {{api:riwo.core.exec}}
- {{page:api.core.execution}}
- {{page:core.schedule-work}}
- {{page:core.execution}}
