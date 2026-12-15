Control a child process through a typed object. Choose explicit start and stream operations, completion-token waits, or one-call capture.

## Header and CMake {#header-and-cmake}

Include the public header and link the System component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS system)
target_link_libraries(app PRIVATE Riwo::system)
```

## Declarations {#declarations}

Each entry shows the declaration from the installed header and explains its role.

### `riwo::system::pid_t` {#riwo-system-process-riwo-system-pid-t}

{{signature:riwo.system.process.riwo.system.pid_t}}

Unsigned integer type used for operating-system process identifiers.

### `riwo::system::process_state` {#riwo-system-process-riwo-system-process-state}

{{signature:riwo.system.process.riwo.system.process_state}}

Reports whether the child has not started, is running, exited, or crashed.

### `riwo::system::process_state::idle` {#riwo-system-process-riwo-system-process-state-idle}

{{signature:riwo.system.process.riwo.system.process_state.idle}}

No child process is currently running.

### `riwo::system::process_state::running` {#riwo-system-process-riwo-system-process-state-running}

{{signature:riwo.system.process.riwo.system.process_state.running}}

The child process is running.

### `riwo::system::process_state::exited` {#riwo-system-process-riwo-system-process-state-exited}

{{signature:riwo.system.process.riwo.system.process_state.exited}}

The child process exited normally.

### `riwo::system::process_state::crashed` {#riwo-system-process-riwo-system-process-state-crashed}

{{signature:riwo.system.process.riwo.system.process_state.crashed}}

The child process terminated abnormally.

### `riwo::system::process_stream_mode` {#riwo-system-process-riwo-system-process-stream-mode}

{{signature:riwo.system.process.riwo.system.process_stream_mode}}

Selects how one child standard stream is connected.

### `riwo::system::process_stream_mode::pipe` {#riwo-system-process-riwo-system-process-stream-mode-pipe}

{{signature:riwo.system.process.riwo.system.process_stream_mode.pipe}}

Connects the child stream to a pipe owned by the process object.

### `riwo::system::process_stream_mode::inherit` {#riwo-system-process-riwo-system-process-stream-mode-inherit}

{{signature:riwo.system.process.riwo.system.process_stream_mode.inherit}}

Inherits the corresponding stream from the parent process.

### `riwo::system::process_stream_mode::discard` {#riwo-system-process-riwo-system-process-stream-mode-discard}

{{signature:riwo.system.process.riwo.system.process_stream_mode.discard}}

Discards data written to this child output stream.

### `riwo::system::process_stream_mode::file` {#riwo-system-process-riwo-system-process-stream-mode-file}

{{signature:riwo.system.process.riwo.system.process_stream_mode.file}}

Redirects the stream to the path in process_stream::path.

### `riwo::system::process_stream` {#riwo-system-process-riwo-system-process-stream}

{{signature:riwo.system.process.riwo.system.process_stream}}

Public data members:

- `mode` — How the process handles this stream.
- `path` — Redirection target used when mode is `file`.

### `riwo::system::process_stdio` {#riwo-system-process-riwo-system-process-stdio}

{{signature:riwo.system.process.riwo.system.process_stdio}}

Public data members:

- `input` — Child standard input mode and optional redirection path.
- `output` — Child standard output mode and optional redirection path.
- `error` — Child standard error mode and optional redirection path.

### `riwo::system::process_capture_options` {#riwo-system-process-riwo-system-process-capture-options}

{{signature:riwo.system.process.riwo.system.process_capture_options}}

Public data members:

- `timeout` — Maximum duration before the child is terminated.
- `max_stdout_bytes` — Maximum number of captured stdout bytes.
- `max_stderr_bytes` — Maximum number of captured stderr bytes.
- `work_path` — Working directory for the child process.

### `riwo::system::process_capture_result` {#riwo-system-process-riwo-system-process-capture-result}

{{signature:riwo.system.process.riwo.system.process_capture_result}}

Public data members:

- `exit_code` — Exit status returned by the child.
- `stdout_data` — Captured standard output bytes.
- `stderr_data` — Captured standard error bytes.
- `stdout_truncated` — True when stdout reached its byte limit.
- `stderr_truncated` — True when stderr reached its byte limit.

### `riwo::system::basic_process` {#riwo-system-process-riwo-system-basic-process}

{{signature:riwo.system.process.riwo.system.basic_process}}

Owns a child process and its standard streams. Distinct objects are safe to use concurrently. Shared access requires external synchronization.

### `riwo::system::basic_process::executor_type` {#riwo-system-process-riwo-system-basic-process-executor-type}

{{signature:riwo.system.process.riwo.system.basic_process.executor_type}}

Executor type on which asynchronous process operations are scheduled.

### `riwo::system::basic_process::executor_t` {#riwo-system-process-riwo-system-basic-process-executor-t}

{{signature:riwo.system.process.riwo.system.basic_process.executor_t}}

Short alias for executor_type.

### `riwo::system::basic_process::state_t` {#riwo-system-process-riwo-system-basic-process-state-t}

{{signature:riwo.system.process.riwo.system.basic_process.state_t}}

Alias for process_state, the state returned by state().

### `riwo::system::basic_process::path_t` {#riwo-system-process-riwo-system-basic-process-path-t}

{{signature:riwo.system.process.riwo.system.basic_process.path_t}}

Filesystem path type used for the executable, arguments, and working directory.

### `riwo::system::basic_process::args_t` {#riwo-system-process-riwo-system-basic-process-args-t}

{{signature:riwo.system.process.riwo.system.basic_process.args_t}}

Vector of path values passed as process arguments.

### `riwo::system::basic_process::is_args_v` {#riwo-system-process-riwo-system-basic-process-is-args-v}

{{signature:riwo.system.process.riwo.system.basic_process.is_args_v}}

True when every supplied argument can be used to construct path_t.

### `riwo::system::basic_process::basic_process overload 1` {#riwo-system-process-riwo-system-basic-process-basic-process}

{{signature:riwo.system.process.riwo.system.basic_process.basic_process}}

Owns a child process and its standard streams. Distinct objects are safe to use concurrently. Shared access requires external synchronization.

### `riwo::system::basic_process::basic_process overload 2` {#riwo-system-process-riwo-system-basic-process-basic-process-overload-2}

{{signature:riwo.system.process.riwo.system.basic_process.basic_process.overload-2}}

Owns a child process and its standard streams. Distinct objects are safe to use concurrently. Shared access requires external synchronization.

### `riwo::system::basic_process::basic_process overload 3` {#riwo-system-process-riwo-system-basic-process-basic-process-overload-3}

{{signature:riwo.system.process.riwo.system.basic_process.basic_process.overload-3}}

Owns a child process and its standard streams. Distinct objects are safe to use concurrently. Shared access requires external synchronization.

### `riwo::system::basic_process::basic_process overload 4` {#riwo-system-process-riwo-system-basic-process-basic-process-overload-4}

{{signature:riwo.system.process.riwo.system.basic_process.basic_process.overload-4}}

Owns a child process and its standard streams. Distinct objects are safe to use concurrently. Shared access requires external synchronization.

### `riwo::system::basic_process::basic_process overload 5` {#riwo-system-process-riwo-system-basic-process-basic-process-overload-5}

{{signature:riwo.system.process.riwo.system.basic_process.basic_process.overload-5}}

Owns a child process and its standard streams. Distinct objects are safe to use concurrently. Shared access requires external synchronization.

### `riwo::system::basic_process::operator =` {#riwo-system-process-riwo-system-basic-process-operator-equals}

{{signature:riwo.system.process.riwo.system.basic_process.operator-equals}}

Moves ownership from other into this object.

### `riwo::system::basic_process::~basic_process` {#riwo-system-process-riwo-system-basic-process-destructor}

{{signature:riwo.system.process.riwo.system.basic_process.destructor}}

Releases resources owned by this object.

### `riwo::system::basic_process::start overload 1` {#riwo-system-process-riwo-system-basic-process-start}

{{signature:riwo.system.process.riwo.system.basic_process.start}}

Starts the executable. An empty command reuses the command configured previously.

### `riwo::system::basic_process::start overload 2` {#riwo-system-process-riwo-system-basic-process-start-overload-2}

{{signature:riwo.system.process.riwo.system.basic_process.start.overload-2}}

Starts the executable. An empty command reuses the command configured previously.

### `riwo::system::basic_process::terminate overload 1` {#riwo-system-process-riwo-system-basic-process-terminate}

{{signature:riwo.system.process.riwo.system.basic_process.terminate}}

Requests graceful termination of the child process.

### `riwo::system::basic_process::kill overload 1` {#riwo-system-process-riwo-system-basic-process-kill}

{{signature:riwo.system.process.riwo.system.basic_process.kill}}

Forcibly terminates the child process.

### `riwo::system::basic_process::detach` {#riwo-system-process-riwo-system-basic-process-detach}

{{signature:riwo.system.process.riwo.system.basic_process.detach}}

Releases join ownership while allowing the child to continue.

### `riwo::system::basic_process::close_stdin` {#riwo-system-process-riwo-system-basic-process-close-stdin}

{{signature:riwo.system.process.riwo.system.basic_process.close_stdin}}

Closes the input pipe. Call after the final write when the child waits for end-of-file.

### `riwo::system::basic_process::cancel_option` {#riwo-system-process-riwo-system-basic-process-cancel-option}

{{signature:riwo.system.process.riwo.system.basic_process.cancel_option}}

Selects what happens to the child when cancellation is requested.

### `riwo::system::basic_process::cancel_option::none` {#riwo-system-process-riwo-system-basic-process-cancel-option-none}

{{signature:riwo.system.process.riwo.system.basic_process.cancel_option.none}}

Cancels pending asynchronous operations without signaling or detaching the child.

### `riwo::system::basic_process::cancel_option::terminate` {#riwo-system-process-riwo-system-basic-process-cancel-option-terminate}

{{signature:riwo.system.process.riwo.system.basic_process.cancel_option.terminate}}

Requests graceful termination of the child process.

### `riwo::system::basic_process::cancel_option::kill` {#riwo-system-process-riwo-system-basic-process-cancel-option-kill}

{{signature:riwo.system.process.riwo.system.basic_process.cancel_option.kill}}

Forcibly terminates the child process.

### `riwo::system::basic_process::cancel_option::detach` {#riwo-system-process-riwo-system-basic-process-cancel-option-detach}

{{signature:riwo.system.process.riwo.system.basic_process.cancel_option.detach}}

Releases join ownership while allowing the child to continue.

### `riwo::system::basic_process::cancel` {#riwo-system-process-riwo-system-basic-process-cancel}

{{signature:riwo.system.process.riwo.system.basic_process.cancel}}

Cancels pending operations. The option selects whether the child continues, terminates, is killed, or is detached.

### `riwo::system::basic_process::task_token_v` {#riwo-system-process-riwo-system-basic-process-task-token-v}

{{signature:riwo.system.process.riwo.system.basic_process.task_token_v}}

Compile-time value used to check a template constraint.

### `riwo::system::basic_process::dis_detach_token_v` {#riwo-system-process-riwo-system-basic-process-dis-detach-token-v}

{{signature:riwo.system.process.riwo.system.basic_process.dis_detach_token_v}}

Compile-time value used to check a template constraint.

### `riwo::system::basic_process::join` {#riwo-system-process-riwo-system-basic-process-join}

{{signature:riwo.system.process.riwo.system.basic_process.join}}

Waits for process completion and returns its exit code. Async completion follows the supplied token.

### `riwo::system::basic_process::write` {#riwo-system-process-riwo-system-basic-process-write}

{{signature:riwo.system.process.riwo.system.basic_process.write}}

Writes bytes to child standard input. Keep the source buffer valid until completion.

### `riwo::system::basic_process::read overload 1` {#riwo-system-process-riwo-system-basic-process-read}

{{signature:riwo.system.process.riwo.system.basic_process.read}}

Reads from the child’s stdout into the supplied mutable buffer. The completion result reports the number of bytes transferred.

### `riwo::system::basic_process::read overload 2` {#riwo-system-process-riwo-system-basic-process-read-overload-2}

{{signature:riwo.system.process.riwo.system.basic_process.read.overload-2}}

Reads from the child’s stdout into the supplied buffer object. The buffer remains owned by the caller.

### `riwo::system::basic_process::read overload 3` {#riwo-system-process-riwo-system-basic-process-read-overload-3}

{{signature:riwo.system.process.riwo.system.basic_process.read.overload-3}}

Reads from the child’s stdout and returns the received bytes in the completion result.

### `riwo::system::basic_process::read_stderr overload 1` {#riwo-system-process-riwo-system-basic-process-read-stderr}

{{signature:riwo.system.process.riwo.system.basic_process.read_stderr}}

Reads from the child’s stderr into the supplied mutable buffer. The completion result reports the number of bytes transferred.

### `riwo::system::basic_process::read_stderr overload 2` {#riwo-system-process-riwo-system-basic-process-read-stderr-overload-2}

{{signature:riwo.system.process.riwo.system.basic_process.read_stderr.overload-2}}

Reads from the child’s stderr into the supplied buffer object. The buffer remains owned by the caller.

### `riwo::system::basic_process::read_stderr overload 3` {#riwo-system-process-riwo-system-basic-process-read-stderr-overload-3}

{{signature:riwo.system.process.riwo.system.basic_process.read_stderr.overload-3}}

Reads from the child’s stderr and returns the received bytes in the completion result.

### `riwo::system::basic_process::run overload 1` {#riwo-system-process-riwo-system-basic-process-run}

{{signature:riwo.system.process.riwo.system.basic_process.run}}

Starts the configured command or a supplied command and waits for completion.

### `riwo::system::basic_process::run overload 2` {#riwo-system-process-riwo-system-basic-process-run-overload-2}

{{signature:riwo.system.process.riwo.system.basic_process.run.overload-2}}

Starts the configured command or a supplied command and waits for completion.

### `riwo::system::basic_process::run overload 3` {#riwo-system-process-riwo-system-basic-process-run-overload-3}

{{signature:riwo.system.process.riwo.system.basic_process.run.overload-3}}

Starts the configured command or a supplied command and waits for completion.

### `riwo::system::basic_process::set_work_path` {#riwo-system-process-riwo-system-basic-process-set-work-path}

{{signature:riwo.system.process.riwo.system.basic_process.set_work_path}}

Sets the child working directory for the next start.

### `riwo::system::basic_process::set_stdio` {#riwo-system-process-riwo-system-basic-process-set-stdio}

{{signature:riwo.system.process.riwo.system.basic_process.set_stdio}}

Sets the child standard-stream modes and file paths.

### `riwo::system::basic_process::setenv` {#riwo-system-process-riwo-system-basic-process-setenv}

{{signature:riwo.system.process.riwo.system.basic_process.setenv}}

Adds or replaces an environment variable inherited by the child.

### `riwo::system::basic_process::unsetenv` {#riwo-system-process-riwo-system-basic-process-unsetenv}

{{signature:riwo.system.process.riwo.system.basic_process.unsetenv}}

Removes an inherited environment variable from the child configuration.

### `riwo::system::basic_process::state` {#riwo-system-process-riwo-system-basic-process-state}

{{signature:riwo.system.process.riwo.system.basic_process.state}}

Returns the current process state.

### `riwo::system::basic_process::exit_code` {#riwo-system-process-riwo-system-basic-process-exit-code}

{{signature:riwo.system.process.riwo.system.basic_process.exit_code}}

Returns the child exit code after termination.

### `riwo::system::basic_process::pid` {#riwo-system-process-riwo-system-basic-process-pid}

{{signature:riwo.system.process.riwo.system.basic_process.pid}}

Returns the operating-system process identifier when available.

### `riwo::system::basic_process::joinable` {#riwo-system-process-riwo-system-basic-process-joinable}

{{signature:riwo.system.process.riwo.system.basic_process.joinable}}

Reports whether this object owns the ability to join the child.

### `riwo::system::basic_process::get_executor` {#riwo-system-process-riwo-system-basic-process-get-executor}

{{signature:riwo.system.process.riwo.system.basic_process.get_executor}}

Returns the executor used by asynchronous operations.

### `riwo::system::basic_process::exec_token_v` {#riwo-system-process-riwo-system-basic-process-exec-token-v}

{{signature:riwo.system.process.riwo.system.basic_process.exec_token_v}}

Compile-time value used to check a template constraint.

### `riwo::system::basic_process::exec overload 1` {#riwo-system-process-riwo-system-basic-process-exec}

{{signature:riwo.system.process.riwo.system.basic_process.exec}}

Runs a child process and completes with its exit code. Scheduler and argument overloads select execution context and arguments.

### `riwo::system::basic_process::exec overload 2` {#riwo-system-process-riwo-system-basic-process-exec-overload-2}

{{signature:riwo.system.process.riwo.system.basic_process.exec.overload-2}}

Runs a child process and completes with its exit code. Scheduler and argument overloads select execution context and arguments.

### `riwo::system::basic_process::exec overload 3` {#riwo-system-process-riwo-system-basic-process-exec-overload-3}

{{signature:riwo.system.process.riwo.system.basic_process.exec.overload-3}}

Runs a child process and completes with its exit code. Scheduler and argument overloads select execution context and arguments.

### `riwo::system::basic_process::exec overload 4` {#riwo-system-process-riwo-system-basic-process-exec-overload-4}

{{signature:riwo.system.process.riwo.system.basic_process.exec.overload-4}}

Runs a child process and completes with its exit code. Scheduler and argument overloads select execution context and arguments.

### `riwo::system::basic_process::capture` {#riwo-system-process-riwo-system-basic-process-capture}

{{signature:riwo.system.process.riwo.system.basic_process.capture}}

Runs a command synchronously and captures stdout and stderr up to configured limits.

### `riwo::system::basic_process::self_pid` {#riwo-system-process-riwo-system-basic-process-self-pid}

{{signature:riwo.system.process.riwo.system.basic_process.self_pid}}

Returns the current process identifier.

### `riwo::system::basic_process::terminate overload 2` {#riwo-system-process-riwo-system-basic-process-terminate-overload-2}

{{signature:riwo.system.process.riwo.system.basic_process.terminate.overload-2}}

Requests graceful termination of the child process.

### `riwo::system::basic_process::kill overload 2` {#riwo-system-process-riwo-system-basic-process-kill-overload-2}

{{signature:riwo.system.process.riwo.system.basic_process.kill.overload-2}}

Forcibly terminates the child process.

### `riwo::system::basic_process::set_single overload 1` {#riwo-system-process-riwo-system-basic-process-set-single}

{{signature:riwo.system.process.riwo.system.basic_process.set_single}}

Uses a lock file and key to enforce one running instance. Returns the existing or current process identifier.

### `riwo::system::basic_process::set_single overload 2` {#riwo-system-process-riwo-system-basic-process-set-single-overload-2}

{{signature:riwo.system.process.riwo.system.basic_process.set_single.overload-2}}

Uses a lock file and key to enforce one running instance. Returns the existing or current process identifier.

### `riwo::system::process` {#riwo-system-process-riwo-system-process}

{{signature:riwo.system.process.riwo.system.process}}

Convenience alias for basic_process using the default I/O executor.

## Behavior {#behavior}

For interactive I/O, configure process_stdio, call start(), then keep at most one stdin write, one stdout read, and one stderr read outstanding. Keep write buffers valid until completion. Call close_stdin() after the final input so a child waiting for end-of-file can finish, then join(). Serialize lifecycle changes with I/O initiation. For finite commands, capture() collects both output streams. Its default timeout is 30 seconds and each stream limit is 1 MiB.

## Errors and lifetime {#errors}

Synchronous process operations return system errors in their expected result. Completion-token operations report errors through the selected token result. The object owns process state and pipes until joined, terminated, killed, or detached. Shared-object access and same-direction stream operations must follow the thread-safety rules above.

## Related documentation {#related}

- {{page:system.example.process}}
- {{page:system.example.process-stdio}}
- {{page:system.example.process-capture}}
- {{page:module.system}}
