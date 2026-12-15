Limit how many coroutines enter a section of work concurrently. Initialize a counting semaphore with the available capacity, acquire one permit before entering, and release it once the work using that permit finishes.

- [Acquire a permit](semaphore-api.md#acquire)
- [Acquire with a timeout](semaphore-api.md#try-acquire-for)
- [Release permits](semaphore-api.md#release)

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/coro/semaphore.h>` and link the installed Coroutine component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS coro)
target_link_libraries(app PRIVATE Riwo::coro)
```

## Declarations <a name="declarations"></a>

The semaphore template and its aliases are declared in namespace `riwo::coro`. The constructor, destructor and operations below are members of `basic_semaphore<Max>`. In the declarations, `max_v` is the class constant equal to `Max`.

### `basic_semaphore<Max>` <a name="basic-semaphore"></a>

<!-- signature:riwo.coro.basic-semaphore -->

Limits concurrent access to a finite number of permits. `Max` is the compile-time upper bound and must exceed zero. The semaphore is non-copyable and non-movable.

### `semaphore` <a name="semaphore"></a>

<!-- signature:riwo.coro.semaphore -->

Counting semaphore with the default upper bound. Construct `semaphore slots(2)` to start with two available permits.

### `binary_semaphore` <a name="binary-semaphore"></a>

<!-- signature:riwo.coro.binary-semaphore -->

At most one permit is available. Construct with zero permits to make a waiter wait for the first release.

### `basic_semaphore(initial_count)` <a name="construct"></a>

<!-- signature:riwo.coro.basic-semaphore.construct -->

Starts with `initial_count` available permits. The default `max_v` equals `Max`.

### `~basic_semaphore` <a name="destroy"></a>

<!-- signature:riwo.coro.basic-semaphore.destroy -->

Releases the semaphore’s state. Arrange for all users and pending acquisitions to finish before destruction.

### `acquire()` <a name="acquire"></a>

<!-- signature:riwo.coro.basic-semaphore.acquire -->

Await this operation to take one permit. If none is available, the coroutine waits for a release on its current executor.

### `acquire(exec)` <a name="acquire-on"></a>

<!-- signature:riwo.coro.basic-semaphore.acquire-on -->

Uses `exec` to schedule the wake-up if it needs to wait for a permit.

### `try_acquire` <a name="try-acquire"></a>

<!-- signature:riwo.coro.basic-semaphore.try-acquire -->

Returns `true` after taking one permit. Returns `false` immediately when the available count is zero.

### `release(n)` <a name="release"></a>

<!-- signature:riwo.coro.basic-semaphore.release -->

Releases `n` permits. Each may wake a waiter directly or increase the available count. Returns the observed count after release.

### `release()` <a name="release-binary"></a>

<!-- signature:riwo.coro.basic-semaphore.release-binary -->

Releases one binary permit and returns the observed available count. A waiting coroutine can receive the permit directly.

### `try_acquire_for(timeout)` <a name="try-acquire-for"></a>

<!-- signature:riwo.coro.basic-semaphore.try-acquire-for -->

Waits for up to `timeout` on the current executor and returns whether a permit was acquired.

### `try_acquire_for(exec, timeout)` <a name="try-acquire-for-on"></a>

<!-- signature:riwo.coro.basic-semaphore.try-acquire-for-on -->

Uses the supplied executor for a wait bounded by a duration.

### `try_acquire_until(timeout)` <a name="try-acquire-until"></a>

<!-- signature:riwo.coro.basic-semaphore.try-acquire-until -->

Waits until the supplied time point on the current executor. Returns `true` only after acquiring a permit.

### `try_acquire_until(exec, timeout)` <a name="try-acquire-until-on"></a>

<!-- signature:riwo.coro.basic-semaphore.try-acquire-until-on -->

Uses the supplied executor for a wait bounded by a deadline.

### `max` <a name="max"></a>

<!-- signature:riwo.coro.basic-semaphore.max -->

Returns the compile-time upper bound `Max`.

### `count` <a name="count"></a>

<!-- signature:riwo.coro.basic-semaphore.count -->

Returns a snapshot of the number of available permits. Another coroutine may acquire a permit immediately after the query.

## Behavior <a name="behavior"></a>

With `basic_semaphore<3> slots(2)`, the initial available count is two. Two successful acquisitions consume both permits. A third `try_acquire()` then returns `false`. If a coroutine is already waiting when a permit is released, the release can hand that permit directly to the waiter, so the available count may stay at zero. Each successful acquisition needs a corresponding release to restore capacity.

```cpp
riwo::coro::basic_semaphore<3> slots(2);
const bool acquired = slots.try_acquire();
if( acquired )
{
	slots.release();
}
```

## Errors and boundary cases <a name="errors"></a>

The constructor throws `riwo::invalid_argument` for an initial count above `Max`. The counting `release(n)` throws `riwo::invalid_argument` for zero or for `n` greater than `Max - count` at the check. A binary `release()` when one permit is already available throws `riwo::runtime_error`. A timed acquisition expiring returns `false`.

## Execution and lifetime <a name="execution-and-lifetime"></a>

`acquire()` and the timed acquisition members return awaitables. When a permit is unavailable, the waiter can suspend, and the wake-up for a queued waiter is posted to its executor. The overloads without an executor use the current coroutine’s executor. Keep the semaphore and the execution context alive while operations are pending. To bound a wait, use `try_acquire_for()` or `try_acquire_until()` and test the returned `bool` before releasing a permit.

## Related documentation <a name="related"></a>

- [Coroutine semaphore example](semaphore-example.md)
- [Start and coordinate a coroutine](start-and-coordinate.md)
- [Coroutine Module](../modules/coroutine-index.md)
