# System design and implementation

[Design and implementation](README.md) · [简体中文](../../zh_CN/detail/system.md)

System adapts operating-system resources to Riwo handles and results. Platform code resolves users and directories, manages child processes and libraries, and provides native lock and temporary-resource operations. [System usage](../advanced/system.md)

## State ownership and platform boundary

| Interface | Internal owner and boundary |
| --- | --- |
| Environment, user, and application paths | Platform functions perform system calls and convert at the API boundary. Lookups return values or errors. Application directories can be created by the caller. |
| Process | A per-launch control block owns native child state and parent pipe ends. A monitor or wait path publishes terminal status. Pipe I/O has independent state for stdin, stdout, and stderr. |
| Directory watcher | A shared implementation owns the last delivered snapshot, a timer on the watcher's strand, and one active wait ticket. |
| Temporary resource and file lock | A movable owner controls cleanup of the path or release of the native lock handle. |
| Dynamic library | A facade owns the current module reference and tracks explicit `load` calls. Bound callables and created objects can extend native module lifetime. |

Windows environment and user adapters translate wide native values. Unix obtains process environment and user information through its native interfaces. Environment lookup distinguishes a present string, an absent value, and a system error. `app_paths` validates the application identifier before adding it to the platform base. Windows distinguishes roaming configuration from local data, cache, and state. Linux uses absolute XDG values where provided and otherwise derives defaults under the home directory. Executable-relative paths come from Core.

[Environment API](../../../riwo/system/environment.h) · [Platform adapters](../../../riwo/system/detail/) · [App paths](../../../riwo/system/paths.cpp) · [Core executable paths](../../../riwo/core/executable.cpp)

## Process launch, monitor, and independent I/O

1. The facade validates launch inputs and prepares the selected standard-stream targets, working directory, environment, and argument representation. The program/argument overload keeps arguments distinct. A pipe launch gives the parent one end and passes the appropriate child end to the native launch.
2. Windows constructs inherited handles and calls `CreateProcessW`. Unix prepares descriptors and uses fork/exec. Parent-side I/O wraps the actual pipe endpoints. Child-side ends are closed in the parent so EOF can be observed.
3. Native monitoring publishes exit or crash status for the current launch. The Unix monitor uses `waitpid` and holds the per-launch state until reaping, including after detach. Launch generations prevent an earlier child's late completion from updating a new launch.
4. An active pipe read or write keeps its own storage and completion resources. Calls such as cancelling a wait, closing stdin, sending termination, and observing exit have distinct effects. Serialize lifecycle and I/O calls through the owning executor or the application's synchronization.

An explicit join can observe exit before the final I/O cleanup is posted. Keep the executor and the I/O completion state alive through cleanup. Detach transfers away the handle's join responsibility, while native cleanup retains the resources it still needs.

[Process API](../../../riwo/system/process.h) · [Windows implementation](../../../riwo/system/detail/process_win.cpp) · [Unix implementation](../../../riwo/system/detail/process_unix.cpp) · [Pipe adapters](../../../riwo/system/detail/process_io.cpp)

## Bounded capture

~~~mermaid
flowchart TB
    Start["Launch child and close stdin"] --> Read["Drain stdout and stderr concurrently"]
    Read --> Limit["Save up to each byte limit, drain the rest"]
    Limit --> Done{"Drain result"}
    Done -->|Both streams reach EOF| Join["Join within remaining deadline"]
    Done -->|Timeout or read error| Stop["Cancel pipes, stop and reap child"]
    Join --> Result["Return exit code and captured output"]
~~~

`capture_operation` owns a private context, child, two fixed-size read buffers, an optional deadline, and the result. It launches and closes stdin, starts one read per output stream, and runs the private context until both streams close or an error ends capture. Each stream keeps a prefix up to its own limit and flags truncation. It continues draining once the limit is reached so the child can make progress.

The same deadline bounds pipe draining and the remaining join. When both streams reach EOF, the drain timer is cancelled and the remaining budget passes to `join`. A timer or read error while draining requests child stop and pipe cancellation. On an error path the scoped operation kills and joins a still-joinable direct child. A normal nonzero exit code remains part of a successful capture result.

[Capture operation](../../../riwo/system/process.cpp) · [Process capture cases](../../../test/functional/system/process.cpp)

## Directory watch state and cancellation

Opening captures a snapshot of immediate directory entries. A wait claims the single slot and records the current generation. The synchronous path scans and waits on a condition variable. The async path scans from the strand and uses the timer between polls. Snapshot comparisons detect additions, changes, removals, and same-name replacements when identity metadata is available. The active wait owns the snapshot during the scan. A changed snapshot becomes the new baseline only after checking that the wait is still current.

`cancel` advances the generation, wakes the synchronous waiter, and arranges timer cancellation for the matching old async waiter on the strand. Checks around the scan prevent a cancelled or superseded wait from advancing the baseline. A scope guard clears the active slot on completion. Lazy tokens capture a generation on actual initiation. Scanning observes discrete points in time, and several intermediate filesystem events can merge into one result or disappear between polls.

[Watch implementation](../../../riwo/system/detail/directory_watcher.h) · [Snapshot comparison](../../../riwo/system/directory_watcher.cpp) · [Filesystem cases](../../../test/functional/system/basic.cpp)

## Paths, native locks, and dynamic loading

- **Temporary paths.** The platform implementation reserves a unique resource through exclusive creation. Windows retries name collisions and the Unix path uses `mkstemp` or `mkdtemp`. The owner attempts removal at destruction. Explicit removal reports failures and `release` leaves the resource to the caller.
- **File lock.** Windows uses a nonblocking byte-range `LockFileEx` and Unix a nonblocking exclusive `flock`. OS contention returns an empty optional. Other failures retain their system error. The native handle controls lock lifetime and the file can remain after release.
- **Dynamic library.** Resolve constructs platform-specific candidates, applies ordered search directories for bare names, and records attempts. Open calls the loader for the resolved path and snapshots diagnostics at failure. Repeated `load` increments a facade count. Final `unload` drops the facade's module reference. A bound callable holds another module reference, and a created object's deleter calls the plugin before releasing that reference. Borrowed symbols depend on the caller retaining an owner.

[Temporary paths](../../../riwo/system/temporary.cpp) · [File lock](../../../riwo/system/file_lock.cpp) · [Library facade](../../../riwo/system/library.cpp) · [Native module owner](../../../riwo/system/detail/library_module.cpp)

## Verification

| Case | Expected behavior |
| --- | --- |
| Literal arguments, empty arguments, and capped output | The child sees the argument list and both streams drain. Truncation and exit status are independent. |
| Timeout before or after pipe EOF | Capture applies its remaining budget to the child and releases its resources. |
| Concurrent file lock attempt | The contender gets a busy result and can acquire after the original handle releases. |
| Sync or async watch and cancellation | The one-wait invariant holds, cancellation frees the slot, and a later wait uses the delivered baseline. |
| Bound function or plugin object after facade unload | A retained module reference keeps the code available through invocation and object destruction. |

[System functional suite](../../../test/functional/system/) · [Runnable examples](../../../examples/README.md#system)
