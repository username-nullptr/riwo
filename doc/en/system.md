# System

[User guide](README.md) · [简体中文](../zh_CN/system.md)

System gives an application access to child processes, environment variables, user and application paths, temporary files, file locks, directory changes, and dynamic libraries. It is built by default. Include `<riwo/system.h>` and link `Riwo::system`.

## Run a child and collect its output

~~~sh
cmake --build build --config Release --target riwo.example.system.process_capture
./build/output/examples/system/process_capture
~~~

Run this from the repository root with [examples enabled](build.md). The program starts a second copy of itself, passing `spaces & punctuation` as a single argument. Look for the received argument, the child stderr line, and `Child exit code: 0`. [Capture source](../../examples/system/process_capture.cpp)

~~~mermaid
sequenceDiagram
    participant P as Parent
    participant C as Child
    P->>C: Start program with argument list
    P->>C: Close stdin
    C-->>P: stdout and stderr
    C-->>P: Exit status
~~~

Call `process::capture(program, arguments, options)` for a command that should finish and return bounded output. Pass one entry per argument so embedded spaces are preserved. Check the expected result first for a launch, timeout, or capture failure, then inspect `exit_code`. Returning a status such as 2 can be a normal result from a program that did start. If you need interaction, open a process and configure or drive its streams separately. [Process I/O guide](advanced/system.md#choose-child-process-io)

## Pick a filesystem or environment tool

| Task | Starting API | What to inspect |
| --- | --- | --- |
| Find config, cache, and data directories | `system::app_paths` | Returns platform-appropriate paths for an application ID. The caller can create the directories. |
| Stage data during one operation | `temp_file::create`, `temp_directory::create` | Keep the returned owner in scope while using its path. It attempts cleanup on destruction. |
| Coordinate two processes writing a shared file | `file_lock::try_lock` | An empty lock value means another participant holds the lock. Handle system errors separately. |
| Observe a directory you control | `directory_watcher<>::open` then `wait` | Returns changes to immediate entries. Open before making the change to establish the baseline. |
| Read environment or home | `system::environment::get`, `system::home_directory` | Check for OS errors and distinguish missing variables from an empty string. |

Build `riwo.example.system.files` and run `files` beside `process_capture` to see the paths and a scoped temporary write. For directory watching, the `directory_watcher` example prints one creation and one removal. Its asynchronous wait is driven by the watcher's context.

[All System examples](../../examples/README.md#system) · [Process, plugin, and filesystem recipes](advanced/system.md)
