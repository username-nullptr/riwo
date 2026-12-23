## Declarations <a name="declarations"></a>

The following public aggregate members are indexed by their C++ names. Configure each value before passing its containing object to the associated operation.

### Filesystem changes <a name="filesystem-changes"></a>

#### `riwo::system::filesystem_change::kind` <a name="system-field-filesystem-change-kind"></a>

<!-- signature:riwo.system.field.filesystem-change-kind -->

Identifies whether the observed directory entry was created, modified, removed or renamed. The value comes from `filesystem_change_kind`.

#### `riwo::system::filesystem_change::path` <a name="system-field-filesystem-change-path"></a>

<!-- signature:riwo.system.field.filesystem-change-path -->

Contains the filesystem path associated with the reported change.

#### `riwo::system::filesystem_change::old_path` <a name="system-field-filesystem-change-old-path"></a>

<!-- signature:riwo.system.field.filesystem-change-old-path -->

The previous absolute path for a rename. Empty for all other changes.

### Dynamic library loading <a name="library-options"></a>

#### `riwo::system::library_options::search_dirs` <a name="system-field-library-options-search-dirs"></a>

<!-- signature:riwo.system.field.library-options-search-dirs -->

Sets the directories searched, in order, when resolving a bare library name. An empty list uses the executable directory.

#### `riwo::system::library_options::version` <a name="system-field-library-options-version"></a>

<!-- signature:riwo.system.field.library-options-version -->

Requests a library version when resolving a platform library name. Leave it empty to use the platform's default name resolution.

#### `riwo::system::library_options::search` <a name="system-field-library-options-search"></a>

<!-- signature:riwo.system.field.library-options-search -->

Selects the dependency search policy for libraries loaded by the dynamic library. `platform_default` follows operating-system behavior, while `library_and_system` includes the library and system locations.

#### `riwo::system::library_options::exact_path` <a name="system-field-library-options-exact-path"></a>

<!-- signature:riwo.system.field.library-options-exact-path -->

When true, treats the supplied library name as an exact path instead of applying bare-name resolution.

#### `riwo::system::library_options::bind_now` <a name="system-field-library-options-bind-now"></a>

<!-- signature:riwo.system.field.library-options-bind-now -->

Requests eager symbol binding on Unix systems. Windows uses its standard import behavior.

#### `riwo::system::library::error::stage` <a name="system-field-library-error-stage"></a>

<!-- signature:riwo.system.field.library-error-stage -->

Distinguishes a failure while resolving a library name from a failure while loading the resolved library.

#### `riwo::system::library::error::code` <a name="system-field-library-error-code"></a>

<!-- signature:riwo.system.field.library-error-code -->

Carries the system error associated with the failed resolve or load operation.

#### `riwo::system::library::error::attempted_paths` <a name="system-field-library-error-attempted-paths"></a>

<!-- signature:riwo.system.field.library-error-attempted-paths -->

Lists the candidate filesystem paths attempted during name resolution. It can be empty when loading an already-resolved path fails.

#### `riwo::system::library::error::message` <a name="system-field-library-error-message"></a>

<!-- signature:riwo.system.field.library-error-message -->

Contains the diagnostic text returned with the library error.

### Application paths <a name="application-paths"></a>

#### `riwo::system::application_paths::config` <a name="system-field-application-paths-config"></a>

<!-- signature:riwo.system.field.application-paths-config -->

Provides the per-user configuration directory returned by `app_paths()`.

#### `riwo::system::application_paths::data` <a name="system-field-application-paths-data"></a>

<!-- signature:riwo.system.field.application-paths-data -->

Provides the per-user data directory returned by `app_paths()`.

#### `riwo::system::application_paths::cache` <a name="system-field-application-paths-cache"></a>

<!-- signature:riwo.system.field.application-paths-cache -->

Provides the per-user cache directory returned by `app_paths()`.

#### `riwo::system::application_paths::state` <a name="system-field-application-paths-state"></a>

<!-- signature:riwo.system.field.application-paths-state -->

Provides the per-user state directory returned by `app_paths()`.

### Child process standard streams <a name="process-stdio"></a>

#### `riwo::system::process_stream::mode` <a name="system-field-process-stream-mode"></a>

<!-- signature:riwo.system.field-process-stream-mode -->

Selects whether the child stream is connected to a pipe, inherited, discarded, or redirected to a file.

#### `riwo::system::process_stream::path` <a name="system-field-process-stream-path"></a>

<!-- signature:riwo.system.field-process-stream-path -->

Supplies the redirection destination when `mode` is `process_stream_mode::file`.

#### `riwo::system::process_stdio::input` <a name="system-field-process-stdio-input"></a>

<!-- signature:riwo.system.field-process-stdio-input -->

Configures the child's standard input. The default pipe mode lets the process object write input asynchronously.

#### `riwo::system::process_stdio::output` <a name="system-field-process-stdio-output"></a>

<!-- signature:riwo.system.field-process-stdio-output -->

Configures the child's standard output. Use pipe mode to read it through the process object.

#### `riwo::system::process_stdio::error` <a name="system-field-process-stdio-error"></a>

<!-- signature:riwo.system.field-process-stdio-error -->

Configures the child's standard error independently from its standard output.

### Bounded process capture <a name="process-capture"></a>

#### `riwo::system::process_capture_options::timeout` <a name="system-field-process-capture-options-timeout"></a>

<!-- signature:riwo.system.field-process-capture-options-timeout -->

Sets the maximum run duration before capture terminates the child. The default is 30 seconds.

#### `riwo::system::process_capture_options::max_stdout_bytes` <a name="system-field-process-capture-options-max-stdout-bytes"></a>

<!-- signature:riwo.system.field-process-capture-options-max-stdout-bytes -->

Limits the number of stdout bytes retained in the capture result. The default limit is 1 MiB.

#### `riwo::system::process_capture_options::max_stderr_bytes` <a name="system-field-process-capture-options-max-stderr-bytes"></a>

<!-- signature:riwo.system.field-process-capture-options-max-stderr-bytes -->

Limits the number of stderr bytes retained in the capture result. The default limit is 1 MiB.

#### `riwo::system::process_capture_options::work_path` <a name="system-field-process-capture-options-work-path"></a>

<!-- signature:riwo.system.field-process-capture-options-work-path -->

Sets the child's working directory. An empty path leaves the operating-system default in effect.

#### `riwo::system::process_capture_result::exit_code` <a name="system-field-process-capture-result-exit-code"></a>

<!-- signature:riwo.system.field-process-capture-result-exit-code -->

Contains the child's exit code after normal process completion.

#### `riwo::system::process_capture_result::stdout_data` <a name="system-field-process-capture-result-stdout-data"></a>

<!-- signature:riwo.system.field-process-capture-result-stdout-data -->

Contains the captured stdout bytes up to `max_stdout_bytes`.

#### `riwo::system::process_capture_result::stderr_data` <a name="system-field-process-capture-result-stderr-data"></a>

<!-- signature:riwo.system.field-process-capture-result-stderr-data -->

Contains the captured stderr bytes up to `max_stderr_bytes`.

#### `riwo::system::process_capture_result::stdout_truncated` <a name="system-field-process-capture-result-stdout-truncated"></a>

<!-- signature:riwo.system.field-process-capture-result-stdout-truncated -->

Is true when stdout produced more bytes than the configured capture limit.

#### `riwo::system::process_capture_result::stderr_truncated` <a name="system-field-process-capture-result-stderr-truncated"></a>

<!-- signature:riwo.system.field-process-capture-result-stderr-truncated -->

Is true when stderr produced more bytes than the configured capture limit.

## Behavior and use <a name="behavior"></a>

Aggregate fields are ordinary public C++ data members. Set options before calling `library::resolve()`, `library::open()`, or process capture. Capture result fields are populated by the capture operation. `app_paths()` computes user-specific locations and creates no directories.

## Errors and limits <a name="errors"></a>

The fields themselves do not perform operations or throw. Their values affect the associated library or process operation. Check the owning operation's `expected` or `sys_expected` result for failures, and inspect `process_capture_result` truncation flags when output exceeds a configured limit.

## Related documentation <a name="related"></a>

- [Dynamic library API](library-api.md) documents dynamic library resolution and load errors.
- [Process management API](process-api.md) documents stream modes and bounded capture.
- [User and application paths API](user-paths-api.md) documents per-user application directories.
- [Files, directories and locks API](filesystem-api.md) documents directory notifications.
