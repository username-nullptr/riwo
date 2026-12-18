Watch immediate directory entries, coordinate processes with a lock file, resolve application locations, and own temporary resources.

## Header and CMake <a name="header-and-cmake"></a>

Include the public header and link the System component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS system)
target_link_libraries(app PRIVATE Riwo::system)
```

## Declarations <a name="declarations"></a>

Each entry shows the declaration from the installed header and explains its role.

### `riwo::system::directory_change_kind` <a name="riwo-system-filesystem-riwo-system-directory-change-kind"></a>

<!-- signature:riwo.system.filesystem.riwo.system.directory_change_kind -->

Identifies whether an immediate entry was created, modified, or removed.

### `riwo::system::directory_change_kind::created` <a name="riwo-system-filesystem-riwo-system-directory-change-kind-created"></a>

<!-- signature:riwo.system.filesystem.riwo.system.directory_change_kind.created -->

The entry appeared between two directory snapshots.

### `riwo::system::directory_change_kind::modified` <a name="riwo-system-filesystem-riwo-system-directory-change-kind-modified"></a>

<!-- signature:riwo.system.filesystem.riwo.system.directory_change_kind.modified -->

The entry metadata changed between two directory snapshots.

### `riwo::system::directory_change_kind::removed` <a name="riwo-system-filesystem-riwo-system-directory-change-kind-removed"></a>

<!-- signature:riwo.system.filesystem.riwo.system.directory_change_kind.removed -->

The entry disappeared between two directory snapshots.

### `riwo::system::directory_change` <a name="riwo-system-filesystem-riwo-system-directory-change"></a>

<!-- signature:riwo.system.filesystem.riwo.system.directory_change -->

Public data members:

- `kind` — Whether this entry was created, modified, or removed.
- `path` — Path of the affected immediate child.

### `riwo::system::directory_watcher` <a name="riwo-system-filesystem-riwo-system-directory-watcher"></a>

<!-- signature:riwo.system.filesystem.riwo.system.directory_watcher -->

Alias for `basic_directory_watcher<>`, which uses `asio::any_io_executor`.

### `riwo::system::basic_directory_watcher` <a name="riwo-system-filesystem-riwo-system-basic-directory-watcher"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_directory_watcher -->

Compares snapshots of immediate directory entries during `wait()`. Use `basic_directory_watcher<Exec>` to select the executor type.

### `riwo::system::basic_directory_watcher::executor_type` <a name="riwo-system-filesystem-riwo-system-directory-watcher-executor-type"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_directory_watcher.executor_type -->

Executor type on which watcher operations are scheduled.

### `riwo::system::basic_directory_watcher::executor_t` <a name="riwo-system-filesystem-riwo-system-directory-watcher-executor-t"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_directory_watcher.executor_t -->

Short alias for executor_type.

### `riwo::system::basic_directory_watcher::path_t` <a name="riwo-system-filesystem-riwo-system-directory-watcher-path-t"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_directory_watcher.path_t -->

Filesystem path type used for watched directories and changed entries.

### `riwo::system::basic_directory_watcher::changes_t` <a name="riwo-system-filesystem-riwo-system-directory-watcher-changes-t"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_directory_watcher.changes_t -->

Vector of directory_change records returned by wait().

### `riwo::system::basic_directory_watcher::basic_directory_watcher default constructor` <a name="riwo-system-filesystem-riwo-system-directory-watcher-default-constructor"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_directory_watcher.default-constructor -->

Creates an empty watcher. Assign a watcher returned by `open()` to start using it. On a default-constructed or moved-from watcher, `cancel()` has no effect and `wait()` reports `std::errc::invalid_argument`.

### `riwo::system::basic_directory_watcher::basic_directory_watcher move constructor` <a name="riwo-system-filesystem-riwo-system-directory-watcher-directory-watcher"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_directory_watcher.basic_directory_watcher -->

Transfers the watcher and any pending wait from `other`.

### `riwo::system::basic_directory_watcher::operator =` <a name="riwo-system-filesystem-riwo-system-directory-watcher-operator-equals"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_directory_watcher.operator-equals -->

Moves ownership from other into this object.

### `riwo::system::basic_directory_watcher::~basic_directory_watcher` <a name="riwo-system-filesystem-riwo-system-directory-watcher-destructor"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_directory_watcher.destructor -->

Releases resources owned by this object.

### `riwo::system::basic_directory_watcher::open overload 1` <a name="riwo-system-filesystem-riwo-system-directory-watcher-open"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_directory_watcher.open -->

Opens an existing directory on the supplied scheduler. The polling interval accepts a positive `std::chrono::duration` such as `2.5ms` and defaults to `100ms`. Fractional clock ticks round up. An out-of-range interval returns `std::errc::invalid_argument`.

### `riwo::system::basic_directory_watcher::open overload 2` <a name="riwo-system-filesystem-riwo-system-directory-watcher-open-overload-2"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_directory_watcher.open.overload-2 -->

Uses the default I/O executor. The same interval rules apply, including the `100ms` default.

### `riwo::system::basic_directory_watcher::wait` <a name="riwo-system-filesystem-riwo-system-directory-watcher-wait"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_directory_watcher.wait -->

Waits for the next batch of created, modified, or removed immediate entries. At most one wait may be active. A time point or completion token selects synchronous or asynchronous completion.

### `riwo::system::basic_directory_watcher::cancel` <a name="riwo-system-filesystem-riwo-system-directory-watcher-cancel"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_directory_watcher.cancel -->

Cancels the active wait and timer. Start another wait to observe later directory changes.

### `riwo::system::basic_directory_watcher::get_executor` <a name="riwo-system-filesystem-riwo-system-directory-watcher-get-executor"></a>

<!-- signature:riwo.system.filesystem.riwo.system.basic_directory_watcher.get_executor -->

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

directory_watcher polls immediate entries. Keep its scheduler alive and allow one wait at a time. file_lock::try_lock distinguishes an operating-system error from a lock already held elsewhere. Temporary owners remove their resource on destruction unless release() transfers the path. app_paths() resolves locations but does not create directories.

## Errors and lifetime <a name="errors"></a>

Filesystem failures use expected or sys_expected. An unsuccessful lock attempt is a successful result containing an empty optional. unlock() is idempotent and the lock file persists. Temporary owners are move-only; after release(), the caller cleans up the resource.

## Related documentation <a name="related"></a>

- [System directory watcher example](directory-watcher-example.md)
- [System files example](files-example.md)
- [System Module](../modules/system-index.md)
