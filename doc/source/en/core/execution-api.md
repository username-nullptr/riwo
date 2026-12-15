The Core event-loop functions run scheduled work on the default context and let the application stop the loop with a result code.

## Overview {#overview}

Schedule work before entering the event loop. Arrange for a handler or another thread to request shutdown when the application is ready to leave the loop.

## Header and CMake {#header-and-cmake}

Include `<riwo/core/execution.h>` and link the installed Core component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## Functions {#declarations}

### Run the event loop {#exec}

{{api:riwo.core.exec}} runs handlers on the calling thread and returns the event loop's result code.

### Stop the event loop {#exit}

{{api:riwo.core.exit}} requests that the loop stop and specifies the value returned to its caller.

## Startup and shutdown {#behavior}

The execution example schedules work with `riwo::dispatch()`, enters the loop from `main()`, and requests shutdown inside the scheduled work.

## Errors {#errors}

A second call to enter the global loop while it is already running throws `riwo::runtime_error`. The individual function references describe how startup and shutdown requests behave.

## Threading and cancellation {#threading-and-cancellation}

The caller stays in the loop until it stops. A different thread may request shutdown. For the effect of stopping on queued work, see {{api:riwo.core.exit}}.

## Related pages {#related}

- {{page:core.execution-model}}
- {{page:core.schedule-work}}
- {{page:core.execution}}
