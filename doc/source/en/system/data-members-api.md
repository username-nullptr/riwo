## Declarations {#declarations}

The following public aggregate members are indexed by their C++ names. Configure each value before passing its containing object to the associated operation.

### Directory changes {#directory-changes}

#### `riwo::system::directory_change::kind` {#system-field-directory-change-kind}

{{signature:riwo.system.field.directory-change-kind}}

Identifies whether the observed directory entry was created, modified, or removed. The value comes from `directory_change_kind`.

#### `riwo::system::directory_change::path` {#system-field-directory-change-path}

{{signature:riwo.system.field.directory-change-path}}

Contains the filesystem path associated with the reported change.

### Dynamic library loading {#library-options}

#### `riwo::system::library_options::search_dirs` {#system-field-library-options-search-dirs}

{{signature:riwo.system.field.library-options-search-dirs}}

Sets the directories searched, in order, when resolving a bare library name. An empty list uses the executable directory.

#### `riwo::system::library_options::version` {#system-field-library-options-version}

{{signature:riwo.system.field.library-options-version}}

Requests a library version when resolving a platform library name. Leave it empty to use the platform's default name resolution.

#### `riwo::system::library_options::search` {#system-field-library-options-search}

{{signature:riwo.system.field.library-options-search}}

Selects the dependency search policy for libraries loaded by the dynamic library. `platform_default` follows operating-system behavior, while `library_and_system` includes the library and system locations.

#### `riwo::system::library_options::exact_path` {#system-field-library-options-exact-path}

{{signature:riwo.system.field.library-options-exact-path}}

When true, treats the supplied library name as an exact path instead of applying bare-name resolution.

#### `riwo::system::library_options::bind_now` {#system-field-library-options-bind-now}

{{signature:riwo.system.field.library-options-bind-now}}

Requests eager symbol binding on Unix systems. Windows uses its standard import behavior.

#### `riwo::system::library::error::stage` {#system-field-library-error-stage}

{{signature:riwo.system.field.library-error-stage}}

Distinguishes a failure while resolving a library name from a failure while loading the resolved library.

#### `riwo::system::library::error::code` {#system-field-library-error-code}

{{signature:riwo.system.field.library-error-code}}

Carries the system error associated with the failed resolve or load operation.

#### `riwo::system::library::error::attempted_paths` {#system-field-library-error-attempted-paths}

{{signature:riwo.system.field.library-error-attempted-paths}}

Lists the candidate filesystem paths attempted during name resolution. It can be empty when loading an already-resolved path fails.

#### `riwo::system::library::error::message` {#system-field-library-error-message}

{{signature:riwo.system.field.library-error-message}}

Contains the diagnostic text returned with the library error.

### Application paths {#application-paths}

#### `riwo::system::application_paths::config` {#system-field-application-paths-config}

{{signature:riwo.system.field.application-paths-config}}

Provides the per-user configuration directory returned by `app_paths()`.

#### `riwo::system::application_paths::data` {#system-field-application-paths-data}

{{signature:riwo.system.field.application-paths-data}}

Provides the per-user data directory returned by `app_paths()`.

#### `riwo::system::application_paths::cache` {#system-field-application-paths-cache}

{{signature:riwo.system.field.application-paths-cache}}

Provides the per-user cache directory returned by `app_paths()`.

#### `riwo::system::application_paths::state` {#system-field-application-paths-state}

{{signature:riwo.system.field.application-paths-state}}

Provides the per-user state directory returned by `app_paths()`.

### Child process standard streams {#process-stdio}

#### `riwo::system::process_stream::mode` {#system-field-process-stream-mode}

{{signature:riwo.system.field-process-stream-mode}}

Selects whether the child stream is connected to a pipe, inherited, discarded, or redirected to a file.

#### `riwo::system::process_stream::path` {#system-field-process-stream-path}

{{signature:riwo.system.field-process-stream-path}}

Supplies the redirection destination when `mode` is `process_stream_mode::file`.

#### `riwo::system::process_stdio::input` {#system-field-process-stdio-input}

{{signature:riwo.system.field-process-stdio-input}}

Configures the child's standard input. The default pipe mode lets the process object write input asynchronously.

#### `riwo::system::process_stdio::output` {#system-field-process-stdio-output}

{{signature:riwo.system.field-process-stdio-output}}

Configures the child's standard output. Use pipe mode to read it through the process object.

#### `riwo::system::process_stdio::error` {#system-field-process-stdio-error}

{{signature:riwo.system.field-process-stdio-error}}

Configures the child's standard error independently from its standard output.

### Bounded process capture {#process-capture}

#### `riwo::system::process_capture_options::timeout` {#system-field-process-capture-options-timeout}

{{signature:riwo.system.field-process-capture-options-timeout}}

Sets the maximum run duration before capture terminates the child. The default is 30 seconds.

#### `riwo::system::process_capture_options::max_stdout_bytes` {#system-field-process-capture-options-max-stdout-bytes}

{{signature:riwo.system.field-process-capture-options-max-stdout-bytes}}

Limits the number of stdout bytes retained in the capture result. The default limit is 1 MiB.

#### `riwo::system::process_capture_options::max_stderr_bytes` {#system-field-process-capture-options-max-stderr-bytes}

{{signature:riwo.system.field-process-capture-options-max-stderr-bytes}}

Limits the number of stderr bytes retained in the capture result. The default limit is 1 MiB.

#### `riwo::system::process_capture_options::work_path` {#system-field-process-capture-options-work-path}

{{signature:riwo.system.field-process-capture-options-work-path}}

Sets the child's working directory. An empty path leaves the operating-system default in effect.

#### `riwo::system::process_capture_result::exit_code` {#system-field-process-capture-result-exit-code}

{{signature:riwo.system.field-process-capture-result-exit-code}}

Contains the child's exit code after normal process completion.

#### `riwo::system::process_capture_result::stdout_data` {#system-field-process-capture-result-stdout-data}

{{signature:riwo.system.field-process-capture-result-stdout-data}}

Contains the captured stdout bytes up to `max_stdout_bytes`.

#### `riwo::system::process_capture_result::stderr_data` {#system-field-process-capture-result-stderr-data}

{{signature:riwo.system.field-process-capture-result-stderr-data}}

Contains the captured stderr bytes up to `max_stderr_bytes`.

#### `riwo::system::process_capture_result::stdout_truncated` {#system-field-process-capture-result-stdout-truncated}

{{signature:riwo.system.field-process-capture-result-stdout-truncated}}

Is true when stdout produced more bytes than the configured capture limit.

#### `riwo::system::process_capture_result::stderr_truncated` {#system-field-process-capture-result-stderr-truncated}

{{signature:riwo.system.field-process-capture-result-stderr-truncated}}

Is true when stderr produced more bytes than the configured capture limit.

## Behavior and use {#behavior}

Aggregate fields are ordinary public C++ data members. Set options before calling `library::resolve()`, `library::open()`, or process capture. Capture result fields are populated by the capture operation. `app_paths()` computes user-specific locations and creates no directories.

## Errors and limits {#errors}

The fields themselves do not perform operations or throw. Their values affect the associated library or process operation. Check the owning operation's `expected` or `sys_expected` result for failures, and inspect `process_capture_result` truncation flags when output exceeds a configured limit.

## Related documentation {#related}

- {{page:api.system.library}} documents dynamic library resolution and load errors.
- {{page:api.system.process}} documents stream modes and bounded capture.
- {{page:api.system.user-paths}} documents per-user application directories.
- {{page:api.system.filesystem}} documents directory notifications.
