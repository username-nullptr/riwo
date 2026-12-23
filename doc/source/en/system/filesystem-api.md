Watch files and directories, coordinate processes with a lock file, resolve application locations, and own temporary resources.

## Header and CMake <a name="header-and-cmake"></a>

Include the public header and link the System component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS system)
target_link_libraries(app PRIVATE Riwo::system)
```

## Declarations <a name="declarations"></a>

Each entry shows the declaration from the installed header and explains its role.

### `riwo::system::filesystem_change_kind` <a name="riwo-system-filesystem-riwo-system-filesystem-change-kind"></a>

<!-- signature:riwo.system.filesystem.riwo.system.filesystem_change_kind -->

Identifies creation, modification, removal or rename.

### `riwo::system::filesystem_change_kind::created` <a name="riwo-system-filesystem-riwo-system-filesystem-change-kind-created"></a>

<!-- signature:riwo.system.filesystem.riwo.system.filesystem_change_kind.created -->

The entry appeared between two directory snapshots.

### `riwo::system::filesystem_change_kind::modified` <a name="riwo-system-filesystem-riwo-system-filesystem-change-kind-modified"></a>

<!-- signature:riwo.system.filesystem.riwo.system.filesystem_change_kind.modified -->

The entry metadata changed between two directory snapshots.

### `riwo::system::filesystem_change_kind::removed` <a name="riwo-system-filesystem-riwo-system-filesystem-change-kind-removed"></a>

<!-- signature:riwo.system.filesystem.riwo.system.filesystem_change_kind.removed -->

The entry disappeared between two directory snapshots.

### `riwo::system::filesystem_change_kind::renamed` <a name="riwo-system-filesystem-riwo-system-filesystem-change-kind-renamed"></a>

<!-- signature:riwo.system.filesystem.riwo.system.filesystem_change_kind.renamed -->

The entry moved between two watched paths with a matching file identity. Ambiguous matches may appear as separate removals and creations.

### `riwo::system::filesystem_change` <a name="riwo-system-filesystem-riwo-system-filesystem-change"></a>

<!-- signature:riwo.system.filesystem.riwo.system.filesystem_change -->

Public data members:

- `kind` — The type of change.
- `path` — Absolute path after the change.
- `old_path` — Original path for a rename.

### `riwo::system::filesystem_watcher` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher"></a>

<!-- signature:riwo.system.filesystem.riwo.system.filesystem_watcher -->

Alias for `basic_filesystem_watcher<>`, which uses `asio::any_io_executor`.

### `riwo::system::basic_filesystem_watcher` <a name="riwo-system-filesystem-riwo-system-basic-filesystem-watcher"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher -->

Registers files and directories on one executor. Windows uses ReadDirectoryChangesW, Linux and Android use inotify, and macOS and FreeBSD use kqueue. Notifications trigger snapshot comparisons. Periodic scans recover missed changes or unavailable notifications.

### `riwo::system::basic_filesystem_watcher::executor_type` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-executor-type"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.executor_type -->

Executor type on which watcher operations are scheduled.

### `riwo::system::basic_filesystem_watcher::executor_t` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-executor-t"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.executor_t -->

Short alias for executor_type.

### `riwo::system::basic_filesystem_watcher::path_t` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-path-t"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.path_t -->

Filesystem path type used for watched directories and changed entries.

### `riwo::system::basic_filesystem_watcher::changes_t` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-changes-t"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.changes_t -->

Vector of filesystem_change records returned by wait().

### `riwo::system::basic_filesystem_watcher::basic_filesystem_watcher default constructor` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-default-constructor"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.default-constructor -->

Creates an empty watcher. Assign a watcher returned by `open()` to start using it. On a default-constructed or moved-from watcher, `cancel()` has no effect and `wait()` reports `std::errc::invalid_argument`.

### `riwo::system::basic_filesystem_watcher::basic_filesystem_watcher move constructor` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-filesystem-watcher"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.basic_filesystem_watcher -->

Transfers the watcher and any pending wait from `other`.

### `riwo::system::basic_filesystem_watcher::operator =` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-operator-equals"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.operator-equals -->

Moves ownership from other into this object.

### `riwo::system::basic_filesystem_watcher::~basic_filesystem_watcher` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-destructor"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.destructor -->

Releases resources owned by this object.

### `riwo::system::basic_filesystem_watcher::open overload 1` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-open"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.open -->

Creates an empty watcher on the supplied scheduler. The fallback scan interval defaults to 2 seconds. Positive durations round up to clock ticks. Invalid or out-of-range durations return std::errc::invalid_argument.

### `riwo::system::basic_filesystem_watcher::open overload 2` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-open-overload-2"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.open.overload-2 -->

Uses the default I/O executor with the same interval rules.

### `riwo::system::basic_filesystem_watcher::add_file` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-add-file"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.add_file -->

Watch a single file by absolute path. A missing file can be registered before creation. Repeating the same registration is harmless. A directory here returns is_a_directory.

### `riwo::system::basic_filesystem_watcher::add_directory` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-add-directory"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.add_directory -->

Register an existing directory and its immediate children. Pass true to include descendants. Traversal skips directory symlinks and junctions. Remove a registration before changing its mode.

### `riwo::system::basic_filesystem_watcher::remove` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-remove"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.remove -->

Stop watching this registered path without touching the file. Overlapping registrations remain in effect. An unregistered path returns no_such_file_or_directory.

### `riwo::system::basic_filesystem_watcher::wait` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-wait"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.wait -->

Returns the next batch of changes. Only one wait can be active. Add or remove paths during a wait. Snapshots coalesce transient changes. Call wait again for subsequent batches.

### `riwo::system::basic_filesystem_watcher::cancel` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-cancel"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.cancel -->

Cancels the active wait and timer. Start another wait to observe later directory changes.

### `riwo::system::basic_filesystem_watcher::get_executor` <a name="riwo-system-filesystem-riwo-system-filesystem-watcher-get-executor"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_filesystem_watcher.get_executor -->

Returns the executor associated with this watcher. Its execution context must outlive the watcher. An empty watcher returns an empty `asio::any_io_executor`. For other executor types it returns the default I/O executor if compatible, or throws `std::system_error` otherwise.

### `riwo::system::file_lock` <a name="riwo-system-filesystem-riwo-system-file-lock"></a>

<!-- signature:riwo.system.filesystem.riwo.system.file_lock -->

Holds an exclusive inter-process lock associated with a persistent lock-file path.

### `riwo::system::file_lock::file_lock default constructor` <a name="riwo-system-filesystem-riwo-system-file-lock-default-constructor"></a>

<!-- signature:riwo.system.filesystem.riwo.system.file_lock.default-constructor -->

Creates an object that holds no lock. Its `owns_lock()` returns `false` and `unlock()` has no effect.

### `riwo::system::file_lock::file_lock move constructor` <a name="riwo-system-filesystem-riwo-system-file-lock-file-lock"></a>

<!-- signature:riwo.system.filesystem.riwo.system.file_lock.file_lock -->

Takes ownership of the lock held by `other`. The source no longer holds a lock.

### `riwo::system::file_lock::operator =` <a name="riwo-system-filesystem-riwo-system-file-lock-operator-equals"></a>

<!-- signature:riwo.system.filesystem.riwo.system.file_lock.operator-equals -->

Releases the current lock and takes ownership of the lock held by `other`.

### `riwo::system::file_lock::~file_lock` <a name="riwo-system-filesystem-riwo-system-file-lock-destructor"></a>

<!-- signature:riwo.system.filesystem.riwo.system.file_lock.destructor -->

Releases resources owned by this object.

### `riwo::system::file_lock::try_lock` <a name="riwo-system-filesystem-riwo-system-file-lock-try-lock"></a>

<!-- signature:riwo.system.filesystem.riwo.system.file_lock.try_lock -->

Attempts to acquire the lock. An empty optional means another process holds it.

### `riwo::system::file_lock::owns_lock` <a name="riwo-system-filesystem-riwo-system-file-lock-owns-lock"></a>

<!-- signature:riwo.system.filesystem.riwo.system.file_lock.owns_lock -->

Reports whether this object owns the inter-process lock.

### `riwo::system::file_lock::unlock` <a name="riwo-system-filesystem-riwo-system-file-lock-unlock"></a>

<!-- signature:riwo.system.filesystem.riwo.system.file_lock.unlock -->

Releases the lock. The lock file remains so other processes can use the same path.

### `riwo::system::application_paths` <a name="riwo-system-filesystem-riwo-system-application-paths"></a>

<!-- signature:riwo.system.filesystem.riwo.system.application_paths -->

Public data members:

- `config` — Per-user configuration files.
- `data` — Persistent per-user application data.
- `cache` — Regenerable cached data.
- `state` — Per-user application state.

### `riwo::system::app_paths` <a name="riwo-system-filesystem-riwo-system-app-paths"></a>

<!-- signature:riwo.system.filesystem.riwo.system.app_paths -->

Resolves per-user configuration, data, cache, and state paths for an application identifier. It creates no directories and reports invalid identifiers or operating-system failures.

### `riwo::system::basic_temp_path` <a name="riwo-system-filesystem-riwo-system-basic-temp-path"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_temp_path -->

Owns a generated temporary file or directory and removes it when destroyed.

### `riwo::system::basic_temp_path::basic_temp_path default constructor` <a name="riwo-system-filesystem-riwo-system-basic-temp-path-default-constructor"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_temp_path.default-constructor -->

Creates an empty owner without touching the filesystem. Both `path()` and `release()` return an empty path, and `remove()` succeeds without deleting anything.

### `riwo::system::basic_temp_path::basic_temp_path move constructor` <a name="riwo-system-filesystem-riwo-system-basic-temp-path-basic-temp-path"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_temp_path.basic_temp_path -->

Takes the path and cleanup responsibility from `other`, leaving it empty.

### `riwo::system::basic_temp_path::operator =` <a name="riwo-system-filesystem-riwo-system-basic-temp-path-operator-equals"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_temp_path.operator-equals -->

Moves ownership from other into this object.

### `riwo::system::basic_temp_path::~basic_temp_path` <a name="riwo-system-filesystem-riwo-system-basic-temp-path-destructor"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_temp_path.destructor -->

Releases resources owned by this object.

### `riwo::system::basic_temp_path::create` <a name="riwo-system-filesystem-riwo-system-basic-temp-path-create"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_temp_path.create -->

Creates a unique temporary file or directory using the selected factory and cleanup function. The returned owner removes the resource when destroyed.

### `riwo::system::basic_temp_path::release` <a name="riwo-system-filesystem-riwo-system-basic-temp-path-release"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_temp_path.release -->

Transfers the path to the caller and disables automatic removal.

### `riwo::system::basic_temp_path::remove` <a name="riwo-system-filesystem-riwo-system-basic-temp-path-remove"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_temp_path.remove -->

Removes the owned temporary resource and reports filesystem errors.

### `riwo::system::basic_temp_path::path` <a name="riwo-system-filesystem-riwo-system-basic-temp-path-path"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_temp_path.path -->

Returns the path currently owned by this object.

### `riwo::system::temp_file` <a name="riwo-system-filesystem-riwo-system-temp-file"></a>

<!-- signature:riwo.system.filesystem.riwo.system.temp_file -->

Temporary file owner. Destruction removes it unless release() transfers cleanup responsibility.

### `riwo::system::temp_directory` <a name="riwo-system-filesystem-riwo-system-temp-directory"></a>

<!-- signature:riwo.system.filesystem.riwo.system.temp_directory -->

Temporary directory owner. Destruction removes it unless release() transfers cleanup responsibility.

## Behavior <a name="behavior"></a>

File registrations follow their original paths after removal or rename. Keep its scheduler alive and allow one wait at a time. file_lock::try_lock distinguishes an operating-system error from a lock already held elsewhere. Temporary owners remove their resource on destruction unless release() transfers the path. app_paths() resolves locations but does not create directories.

## Errors and lifetime <a name="errors"></a>

Filesystem failures use expected or sys_expected. An unsuccessful lock attempt is a successful result containing an empty optional. unlock() is idempotent and the lock file persists. Temporary owners are move-only; after release(), the caller cleans up the resource.

## Related documentation <a name="related"></a>

- [System filesystem watcher example](filesystem-watcher-example.md)
- [System files example](files-example.md)
- [System Module](../modules/system-index.md)
