The Core `lock_free_queue` example transfers 100 integers from a producer thread to a consumer thread through a bounded circular queue.

## What this example does <a name="what-it-does"></a>

The program creates a 32-slot `riwo::lock_free_queue`, enqueues values from 0 through 99, and counts successful dequeues. The producer retries when the bounded queue is full. The consumer continues until production is complete and the queue is empty. The central implementation is extracted from [`examples/core/lock_free_queue.cpp`](../../../../examples/core/lock_free_queue.cpp):

<!-- snippet:core.lock-free-queue.producer-consumer -->
[`examples/core/lock_free_queue.cpp`](../../../../examples/core/lock_free_queue.cpp)
<!-- /snippet -->

The `riwo.example.core.lock_free_queue` target links `riwo.core`, accepts no arguments, and prints the consumed item count. It exits 0 when all 100 items were consumed and 1 otherwise.

## Build and run <a name="build-and-run"></a>

Configure examples and build the queue target:

```sh
cmake -S . -B build-core-queue -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-core-queue --config Release --target riwo.example.core.lock_free_queue --parallel
./build-core-queue/output/examples/core/lock_free_queue
```

On Windows, run `build-core-queue/output/examples/core/lock_free_queue.exe`. A multi-configuration generator adds `Release` between `core` and the executable name. Shared builds may need the matching `output/bin` directory on `PATH`.

The expected line is `Consumed 100 items`, and the process returns status 0.

## Follow the control flow <a name="control-flow"></a>

The producer and consumer are `riwo::jthread` instances, and the consumed count and producer-finished flag are atomic. The queue has a fixed capacity of 32, so enqueue retries yield the thread until a slot becomes free. The consumer similarly yields when no value is currently available. Both threads are joined before the result is checked.

The [Core module overview](../modules/core-index.md) describes the execution layer and other examples.
