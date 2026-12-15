The Core event-loop functions run scheduled work on the default context and let the application stop the loop with a result code.

## Overview <a name="overview"></a>

Schedule work before entering the event loop. Arrange for a handler or another thread to request shutdown when the application is ready to leave the loop.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/core/execution.h>` and link the installed Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Functions <a name="declarations"></a>

### Run the event loop <a name="exec"></a>

[`riwo::exec`](exec.md#exec) runs handlers on the calling thread and returns the event loop's result code.

### Stop the event loop <a name="exit"></a>

[`riwo::exit`](exit.md#exit) requests that the loop stop and specifies the value returned to its caller.

## Startup and shutdown <a name="behavior"></a>

The execution example schedules work with `riwo::dispatch()`, enters the loop from `main()`, and requests shutdown inside the scheduled work.

## Errors <a name="errors"></a>

A second call to enter the global loop while it is already running throws `riwo::runtime_error`. The individual function references describe how startup and shutdown requests behave.

## Threading and cancellation <a name="threading-and-cancellation"></a>

The caller stays in the loop until it stops. A different thread may request shutdown. For the effect of stopping on queued work, see [`riwo::exit`](exit.md#exit).

## Related pages <a name="related"></a>

- [How Core execution schedules work](execution-model.md)
- [Schedule and stop Core work](schedule-work.md)
- [Running tasks with Core execution](execution.md)
