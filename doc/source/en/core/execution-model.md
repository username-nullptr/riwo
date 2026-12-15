Core execution lets an application run callbacks on an execution context and control when the event loop starts and stops. This article explains how the default context, scheduling functions, and event loop fit together.

## Overview <a name="overview"></a>

`riwo::io_context()` provides the default context. `riwo::dispatch()` submits work with dispatch semantics, while `riwo::post()` queues work for later execution. Timed overloads schedule work after a duration. An executor determines where scheduled work runs. See [`riwo::exec`](exec.md#exec) for the global event-loop entry point.

## Scheduling behavior <a name="behavior"></a>

Dispatch may invoke a callback immediately when it is already running in a compatible context. Posting queues the callback, even when the caller is using that context. Both operations can also be given an explicit executor. A timed `post()` returns a cancellation function for its scheduled callback.

`riwo::exec()` runs the default event loop on the calling thread and blocks until the loop is stopped. A handler can call [`riwo::exit`](exit.md#exit) to stop it. The [schedule-work tutorial](schedule-work.md) builds this sequence step by step.

## Related topics <a name="related"></a>

- [Schedule and stop Core work](schedule-work.md) walks through scheduling a callback and stopping the loop.
- [Running tasks with Core execution](execution.md) shows the complete executable example.
- [Core event loop functions](execution-api.md) documents the event-loop functions.
