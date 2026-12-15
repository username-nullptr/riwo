This example uses `riwo.example.coro.condition_variable` to coordinate a consumer coroutine and a delayed producer with a predicate-based condition-variable wait.

## What the example does <a name="what-it-does"></a>

The consumer locks a `riwo::coro::mutex` and waits until the shared `ready` predicate becomes true. The producer waits for 20 ms, takes the same mutex, updates the predicate, unlocks, and calls `notify_one()`. The consumer resumes, prints the observed state, and stops the Core event loop.

The example is implemented in [`examples/coro/condition_variable.cpp`](../../../../examples/coro/condition_variable.cpp). Its target links `riwo.coro`, which depends on [Core](../modules/core-index.md). It accepts no command-line arguments and writes one confirmation line to standard output.

The consumer's predicate wait and the producer's notification are shown together in the source:

<!-- snippet:coro.condition-variable.wait-and-notify -->
[`examples/coro/condition_variable.cpp`](../../../../examples/coro/condition_variable.cpp)
<!-- /snippet -->

## Build and run <a name="build-and-run"></a>

Configure Coroutine and the examples, then build the named target:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_CORO=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build --config Release --target riwo.example.coro.condition_variable
./build/output/examples/coro/condition_variable
```

On Windows, run `build/output/examples/coro/condition_variable.exe`. A multi-configuration generator places the executable in `build/output/examples/coro/Release/`. Add the matching `build/output/bin` directory to `PATH` when Riwo is built as shared libraries.

The program prints `consumer observed ready = true` and exits with status 0. The condition-variable notification does not itself prove the predicate is true, so the example uses the predicate overload of `wait()` to check the state after waking.

## Follow the control flow <a name="control-flow"></a>

1. `riwo::dispatch()` schedules both coroutine lambdas on the default execution context.
2. The consumer acquires the coroutine mutex and suspends in `changed.wait(lock, predicate)` until `ready` is true.
3. The producer suspends for 20 ms, acquires the same mutex, updates `ready`, releases the lock, and notifies one waiter.
4. The consumer reacquires the lock before the predicate check succeeds, prints the result, and calls `riwo::exit()`. `riwo::exec()` then returns from `main()`.

## Related pages <a name="related"></a>

- [Coroutine Module](../modules/coroutine-index.md) describes Coroutine's dependency on [Core](../modules/core-index.md) and its synchronization facilities.
- [Start and coordinate a coroutine](start-and-coordinate.md) introduces coroutine startup, suspension, and worker-thread switching.
- [Examples by module](../examples/catalog.md) lists the Coroutine example targets.
