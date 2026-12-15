Resolve and load shared libraries, then access exported functions while keeping module lifetime explicit.

## Header and CMake {#header-and-cmake}

Include the public header and link the System component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS system)
target_link_libraries(app PRIVATE Riwo::system)
```

## Declarations {#declarations}

Each entry shows the declaration from the installed header and explains its role.

### `riwo::system::lib_dependency_search` {#riwo-system-library-riwo-system-lib-dependency-search}

{{signature:riwo.system.library.riwo.system.lib_dependency_search}}

Selects how dependencies of a dynamic library are searched.

### `riwo::system::lib_dependency_search::platform_default` {#riwo-system-library-riwo-system-lib-dependency-search-platform-default}

{{signature:riwo.system.library.riwo.system.lib_dependency_search.platform_default}}

Uses the operating system’s default dependency search behavior.

### `riwo::system::lib_dependency_search::library_and_system` {#riwo-system-library-riwo-system-lib-dependency-search-library-and-system}

{{signature:riwo.system.library.riwo.system.lib_dependency_search.library_and_system}}

Searches the library directory first and then follows the platform system search rules.

### `riwo::system::library_options` {#riwo-system-library-riwo-system-library-options}

{{signature:riwo.system.library.riwo.system.library_options}}

Public data members:

- `search_dirs` — Directories searched in the listed order.
- `version` — Requested library version.
- `search` — Policy for locating dependent libraries.
- `exact_path` — Treat the supplied name as an exact path.
- `bind_now` — Request eager symbol binding when supported by the platform.

### `riwo::system::library` {#riwo-system-library-riwo-system-library}

{{signature:riwo.system.library.riwo.system.library}}

Stores a library name and resolution options. Construction may resolve a candidate path but does not load the library.

### `riwo::system::library::path_t` {#riwo-system-library-riwo-system-library-path-t}

{{signature:riwo.system.library.riwo.system.library.path_t}}

Filesystem path type used to identify and report the library file.

### `riwo::system::library::error_stage` {#riwo-system-library-riwo-system-library-error-stage}

{{signature:riwo.system.library.riwo.system.library.error_stage}}

Identifies whether dynamic-library resolution or loading failed.

### `riwo::system::library::error_stage::resolve` {#riwo-system-library-riwo-system-library-error-stage-resolve}

{{signature:riwo.system.library.riwo.system.library.error_stage.resolve}}

Identifies a failure while searching for a library file.

### `riwo::system::library::error_stage::load` {#riwo-system-library-riwo-system-library-error-stage-load}

{{signature:riwo.system.library.riwo.system.library.error_stage.load}}

Identifies a failure while loading a resolved library file.

### `riwo::system::library::error` {#riwo-system-library-riwo-system-library-error}

{{signature:riwo.system.library.riwo.system.library.error}}

Public data members:

- `stage` — Whether resolution or loading failed.
- `code` — Operating-system error code.
- `attempted_paths` — Candidate paths examined during resolution.
- `message` — Human-readable diagnostic.

### `riwo::system::library::library overload 1` {#riwo-system-library-riwo-system-library-library}

{{signature:riwo.system.library.riwo.system.library.library}}

Stores a library name and resolution options. Construction may resolve a candidate path but does not load the library.

### `riwo::system::library::~library` {#riwo-system-library-riwo-system-library-destructor}

{{signature:riwo.system.library.riwo.system.library.destructor}}

Releases resources owned by this object.

### `riwo::system::library::library overload 2` {#riwo-system-library-riwo-system-library-library-overload-2}

{{signature:riwo.system.library.riwo.system.library.library.overload-2}}

Stores a path and options for a specific library file. Construction does not load the library.

### `riwo::system::library::operator =` {#riwo-system-library-riwo-system-library-operator-equals}

{{signature:riwo.system.library.riwo.system.library.operator-equals}}

Moves ownership from other into this object.

### `riwo::system::library::resolve` {#riwo-system-library-riwo-system-library-resolve}

{{signature:riwo.system.library.riwo.system.library.resolve}}

Searches for a matching library file without loading it. The result contains the selected path or a resolution error.

### `riwo::system::library::open` {#riwo-system-library-riwo-system-library-open}

{{signature:riwo.system.library.riwo.system.library.open}}

Resolves the configured name and loads the library. On failure, the error identifies the failed stage and attempted paths.

### `riwo::system::library::load` {#riwo-system-library-riwo-system-library-load}

{{signature:riwo.system.library.riwo.system.library.load}}

Loads the resolved library into the current process.

### `riwo::system::library::unload` {#riwo-system-library-riwo-system-library-unload}

{{signature:riwo.system.library.riwo.system.library.unload}}

Unloads the library when no bound interface still requires it.

### `riwo::system::library::interface overload 1` {#riwo-system-library-riwo-system-library-interface}

{{signature:riwo.system.library.riwo.system.library.interface}}

Looks up the named exported symbol. The typed overload converts the address to the requested function pointer type; a missing symbol produces an empty optional.

### `riwo::system::library::interface overload 2` {#riwo-system-library-riwo-system-library-interface-overload-2}

{{signature:riwo.system.library.riwo.system.library.interface.overload-2}}

Looks up the named exported symbol and converts it to the requested function pointer type. A missing symbol produces an empty optional.

### `riwo::system::library::interface overload 3` {#riwo-system-library-riwo-system-library-interface-overload-3}

{{signature:riwo.system.library.riwo.system.library.interface.overload-3}}

Looks up the named exported symbol and converts it to the requested function pointer type. A missing symbol produces an empty optional.

### `riwo::system::library::bind` {#riwo-system-library-riwo-system-library-bind}

{{signature:riwo.system.library.riwo.system.library.bind}}

Returns a callable whose copies keep the library loaded.

### `riwo::system::library::create` {#riwo-system-library-riwo-system-library-create}

{{signature:riwo.system.library.riwo.system.library.create}}

Calls the exported factory and stores its result with the matching destroy function. The returned owner keeps the library loaded until destruction.

### `riwo::system::library::exists` {#riwo-system-library-riwo-system-library-exists}

{{signature:riwo.system.library.riwo.system.library.exists}}

Checks whether the loaded library exports the named symbol.

### `riwo::system::library::is_loaded` {#riwo-system-library-riwo-system-library-is-loaded}

{{signature:riwo.system.library.riwo.system.library.is_loaded}}

Reports whether the library is loaded.

### `riwo::system::library::file_name` {#riwo-system-library-riwo-system-library-file-name}

{{signature:riwo.system.library.riwo.system.library.file_name}}

Returns the file name supplied when opening the library.

### `riwo::system::library::loaded_path` {#riwo-system-library-riwo-system-library-loaded-path}

{{signature:riwo.system.library.riwo.system.library.loaded_path}}

Returns the resolved path of the loaded library.

## Behavior {#behavior}

Use resolve() to inspect path selection. open() combines resolution and loading. Use a typed interface when the exported ABI is known. bind() keeps the module alive with the callable. Do not unload while a raw symbol pointer or a call into the module is still in use.

## Errors and lifetime {#errors}

resolve() and open() return structured errors with a failure stage and attempted paths. Other fallible operations report system errors through their result. Bound functions extend the library lifetime. An untyped interface pointer is valid only while the library remains loaded.

## Related documentation {#related}

- {{page:system.example.dynamic-library}}
- {{page:module.system}}
