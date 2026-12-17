Runs the default Riwo event loop on the calling thread and returns the exit code supplied by [`riwo::exit`](exit.md#exit). Use it as the event-loop entry point of a console application that schedules callbacks or coroutines on the default executor.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/core/execution.h>` and link the installed Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Declaration <a name="declarations"></a>

### `riwo::exec()` <a name="exec"></a>

<!-- signature:riwo.core.exec -->

Blocks the calling thread while it runs the default context. Return the resulting code from `main()` to pass it to the operating system.

## Start the event loop <a name="behavior"></a>

Queue the initial work with `riwo::post()`, then call `riwo::exec()` on the thread that should run it. The loop waits for new work even when its queue is empty. Arrange for a completion handler to call `riwo::exit()` when the application is ready to stop.

```cpp
#include <riwo/core/execution.h>
#include <iostream>

int main()
{
	riwo::post([] {
		std::cout << "The event loop is running\n";
		riwo::exit();
	});
	return riwo::exec();
}
```

The program prints one line and exits with status `0`. Returning the result from `main()` passes the event loop's exit code to the process. To see delayed and periodic work in the same loop, run the [Running tasks with Core execution](execution.md).

## Threading and lifetime <a name="threading-and-lifetime"></a>

Start one instance of the default loop at a time. `exec()` blocks its caller and drives the default context, `riwo::io_context()`, for the duration of the call. Call `riwo::exit(code)` to request that the default loop stop.

Use the [`exec(ioc)`](execution-scheduling-api.md#exec-context) overload to drive an independent context on the calling thread. It keeps waiting for new work after all tasks finish. Call `ioc.stop()` to request that the context stop.

Keep any objects referenced by queued callbacks alive through their use. During shutdown, let operations finish or request cancellation, then let the required completion handlers run before calling `exit()`. If the loop runs on another thread, wait for `exec()` to return before assuming it has stopped. Callbacks left in the queue can run if you start the loop again.

## Return value and exceptions <a name="errors"></a>

`exec()` returns the `int` accepted by `riwo::exit(code)`. Calling it from a callback of the running default loop, or from another thread while the default loop is active, throws `riwo::runtime_error`. An exception that escapes an event handler propagates to the caller of `exec()`. Riwo clears the active state before propagating it, allowing a later call to start the loop again.

If the loop appears to wait indefinitely, check that the stop handler was scheduled on a running context and that it reaches `riwo::exit()`.

## See also <a name="related"></a>

- [`riwo::exit`](exit.md#exit)
- [Core event loop functions](execution-api.md)
- [How Core execution schedules work](execution-model.md)
- [Schedule and stop Core work](schedule-work.md)
