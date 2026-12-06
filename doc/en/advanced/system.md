# System integration rules

[Advanced guide](README.md) · [简体中文](../../zh_CN/advanced/system.md)

## Header map

| Area | Preferred header | Main facilities |
| --- | --- | --- |
| Environment | `<riwo/system/environment.h>` | Get, enumerate, set, and unset environment variables |
| User | `<riwo/system/user.h>` | Current user, home directory, and `~` expansion |
| Application paths | `<riwo/system/paths.h>` | Locate per-user config, data, cache, and state directories |
| Process | `<riwo/system/process.h>` | Child lifecycle, wait, output capture, and standard-stream redirection |
| Temporary resources | `<riwo/system/temporary.h>` | Exclusive creation and scoped cleanup of files and directories |
| File lock | `<riwo/system/file_lock.h>` | Non-blocking exclusive locks across processes |
| Directory watcher | `<riwo/system/directory_watcher.h>` | Wait synchronously or asynchronously for changes to immediate directory entries |
| Dynamic libraries | `<riwo/system/library.h>` | Load and unload shared libraries and resolve symbols |

Environment values are UTF-8 strings. An empty `std::optional` represents a
missing variable. System-call failures return `sys_expected` errors.

`system::process` provides start/run, join, detach, terminate, kill,
cancellation, timeouts, child working directory/environment, single-instance
locks, and stdin/stdout/stderr I/O. Keep the process object alive while I/O is
pending. Serialize lifecycle changes with I/O initiation, and keep at most one
write, stdout read, and stderr read active for one process.

## Choose child-process I/O

| Requirement | Approach | Completion to observe |
| --- | --- | --- |
| Run a command and keep bounded output | `process::capture` with a program and argument list | Capture returns a system error or the child's result with exit code, output, and truncation flags. |
| Feed input or handle output as it arrives | Start a process with piped stdin/stdout/stderr | Finish writes, send stdin EOF if the child expects it, and drain each required output before releasing the buffers. Wait for the child separately. |
| Send output to a file or inherit it | Set `process_stdio` before launch | Use the configured destination and check the child's exit status. |

Use an argument list when whitespace or punctuation should reach the child verbatim. For separate pipes, allow stdout and stderr to make progress together. A child waiting for space in one output pipe may be unable to finish the other. During shutdown, use the process I/O and lifecycle APIs on the owning executor. Keep the process and buffers alive until their in-flight operations have completed.

## Capture child output

```cpp
auto result = riwo::system::process::capture("git", {"--version"});
if (result && result->exit_code == 0)
    std::cout << result->stdout_data;
```

`capture()` runs the executable synchronously, drains stdout and stderr concurrently,
and closes stdin immediately after launch. The argument array preserves whitespace
and empty arguments. Nonzero exit codes are valid process results.
`process_capture_options` defaults to a 30-second timeout and keeps up to 1 MiB
per output stream. The pipe is still drained after its limit is reached, and the
corresponding truncation flag is set. A zero timeout waits indefinitely. A timeout
stops and reaps the direct child and returns `std::errc::timed_out`.

Call `set_stdio(process_stdio)` to set `input`, `output`, and `error` for
subsequent launches. Each stream defaults to `pipe` and also supports `inherit`,
`discard`, or `file`. File paths are relative to the parent process's working
directory. Input files must exist, and output files are created or truncated.
Passing the same file path for both output streams shares one open file.
After the last pipe write completes, `close_stdin()` sends EOF to the child.

The [capture example](../../../examples/system/process_capture.cpp) runs itself in child mode and reports both streams and exit code 0. The [stdio example](../../../examples/system/process_stdio.cpp) writes two lines into `sort`, sends EOF, then reads the resulting temporary file. Its output starts with `apple` followed by `banana`.

## Coordinate input, output, and exit

~~~mermaid
sequenceDiagram
    participant P as Parent
    participant C as Child
    P->>C: Start with configured standard streams
    P->>C: Write input and close stdin
    C-->>P: Finish stdout and stderr
    C-->>P: Exit
    P->>P: Observe join and I/O completions
~~~

For finite input, start with the stdio example. Pass a temporary output path in `process_stream_mode::file`, inherit stderr, and feed stdin through its pipe. Check the write count, call `close_stdin` after the final write, and check `join` before reopening the output file.

For streaming output, configure both outputs as pipes and advance one read loop per pipe while input is being written. Each loop uses its own buffer. An async `join` observes the exit independently of the pipe reads. If the child generates a result only after input EOF, closing stdin is part of the exchange.

| Observation | What to do next |
| --- | --- |
| `capture` reports timeout | Its timeout path stops and reaps the direct child. Handle the capture error. |
| A timed `join` expires | The child may still be running. Continue waiting, terminate it explicitly, or transfer responsibility for joining. |
| Default `cancel()` | Pending async I/O and joins are asked to finish with cancellation. The caller retains responsibility for joining the child. |
| `cancel(cancel_option::terminate)` or `cancel(cancel_option::kill)` | The option requests the corresponding stop and releases the join association. To retain a final exit status, call the separate `terminate` or `kill` API and then join. |

[Process API](../../../riwo/system/process.h) · [Standard-stream example](../../../examples/system/process_stdio.cpp)

## Load a dynamic library

`library::open(path, options)` resolves and loads a shared library in one call.
`library::resolve(path, options)` searches for a candidate file without loading it.
A failure returns `library::error` with its stage (`resolve` or `load`), error code,
attempted candidate paths, and a message. Loader diagnostics are copied
at the point of failure and can be retained for logging.

```cpp
riwo::system::library_options options;
options.search_dirs = {"plugins"};
options.bind_now = true;
auto plugin = riwo::system::library::open("image_codec", options);
if (plugin) {
    auto decode = plugin->bind<int(const char *)>("decode");
    if (decode)
        (*decode)("image.png");
}
```

- Relative paths and search directories are relative to the running executable's directory. When `search_dirs` is set, bare names are searched in directory order. A path with a directory is resolved directly. `exact_path` checks only the supplied path and skips filename expansion. `version` adds versioned Unix filename candidates.
- `loaded_path()` reports the loader's module path on Windows and Linux (except Android). It returns `not_connected` for an unloaded object, or `not_supported` when the platform does not expose this query.
- On Unix, `bind_now` requests immediate symbol resolution. On Windows, `options.search = lib_dependency_search::library_and_system` searches the DLL's directory and System32 for dependencies. This dependency policy returns `not_supported` on Unix.
- `interface()` borrows a symbol while the originating library is loaded. `bind<Func>()` returns a callable that owns a module reference. `create<Factory>(factory, destroy, args...)` returns a `std::shared_ptr` that calls the module's `void(T*)` destroy function for the returned `T*` and holds the module through destruction. Match the types to the exported signatures. The owning APIs return empty values when the library is unloaded, a required symbol is missing, or the factory returns a null pointer.
- Balance `load()` with `unload()`. After the final `unload()`, the `library` no longer provides symbols. Existing bound callables and plugin objects keep the module alive. Serialize access and lifecycle operations on a given `library`, and follow the plugin's own concurrency contract for calls and objects.

See the [dynamic library example](../../../examples/system/dynamic_library.cpp).

## Directories and files

- `app_paths("org.example.tool")` resolves `config`, `data`, `cache`, and `state` paths. Callers can create the directories as needed. On Windows, configuration uses Roaming AppData and the other paths use Local AppData. On Linux, each path respects its XDG variable, ignores relative values, and falls back to the appropriate directory under Home. Application IDs start with an ASCII letter or digit and allow ASCII letters, digits, periods, underscores, and hyphens. Trailing periods and Windows device names are invalid.
- `temp_file::create()` and `temp_directory::create()` exclusively create a resource in the system temporary directory or an existing parent directory. The movable owner attempts cleanup on destruction. Call `remove()` to check cleanup errors or `release()` to keep the resource.
- `file_lock::try_lock(path)` returns the lock, an empty `std::optional` when the lock is busy, or a system error. Destruction or `unlock()` releases the lock. The lock file persists. Cooperating processes use the same path and should avoid removing or replacing the file while it is in use.

## Wait for directory changes

`directory_watcher<Exec>::open(executor, path)` takes an initial snapshot.
You can also pass an execution context by lvalue, such as `open(context, path)`.
The supplied executor or the context's executor must be usable to construct
`Exec`, which defaults to `asio::any_io_executor`. `get_executor()` returns
`Exec`. The `open(path)` overload uses the Riwo executor when it can construct
an `Exec`.

`wait()` waits for a batch of `created`, `modified`, or `removed` events with absolute
paths. Snapshots cover immediate entries and detect replacement under the same
name. The default polling interval is 100 milliseconds. Short-lived changes
between scans can be coalesced or missed.

- Synchronous waits scan on the calling thread and can run without a running executor. `wait()` and `wait(riwo::use_sync)` report errors as `std::system_error`. Use `wait(error_code)`, `as_tuple(use_sync)`, or `as_expected(use_sync)` for error-code, tuple, or `sys_expected` results.
- Synchronous waits accept a `std::chrono::duration` or `std::chrono::time_point`. A zero duration waits indefinitely. A negative duration or a past deadline performs one scan.
- `wait(token)` also accepts a callback, `use_awaitable`, `use_future`, `deferred`, `detached`, and asynchronous error, timeout, and cancellation adapters. Asynchronous scans run on the supplied executor. [Execution and I/O model](io-model.md)

Each watcher supports one active wait. Synchronous and asynchronous waits share
the last delivered snapshot. `cancel()` can wake a blocking wait from another
thread or cancel an asynchronous wait. Once cancellation completes, waiting can
resume.

## Path resolution

Use `riwo::executable::resolve()` from `<riwo/core/executable.h>` for paths
relative to the running executable. Use `system::expand_user_path()` only when
the API explicitly accepts user-home syntax.

See [System examples](../../../examples/README.md#system).

[Design and implementation](../detail/system.md)

## Watch a shared configuration directory

Resolve the configuration location with `paths` before opening the watcher. Cooperating writers can take `file_lock::try_lock` on a stable lock path, write a temporary file in the same directory, then replace the data file when finished. Readers handle watches independently. When the target changes, reopen it and validate the full contents before publishing new settings. A watcher compares immediate directory snapshots and can coalesce changes. Treat a notification as a request to inspect the current state.

[Files example](../../../examples/system/files.cpp) · [Watcher example](../../../examples/system/directory_watcher.cpp) · [Reload INI settings](toolkit.md#reload-and-save-an-ini-file)
