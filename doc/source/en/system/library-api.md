Resolve and load shared libraries, then access exported functions while keeping module lifetime explicit.

## Header and CMake <a name="header-and-cmake"></a>

Include the public header and link the System component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS system)
target_link_libraries(app PRIVATE Riwo::system)
```

## Declarations <a name="declarations"></a>

Each entry shows the declaration from the installed header and explains its role.

### `riwo::system::lib_dependency_search` <a name="riwo-system-library-riwo-system-lib-dependency-search"></a>

<!-- signature:riwo.system.library.riwo.system.lib_dependency_search -->

Selects how dependencies of a dynamic library are searched.

### `riwo::system::lib_dependency_search::platform_default` <a name="riwo-system-library-riwo-system-lib-dependency-search-platform-default"></a>

<!-- signature:riwo.system.library.riwo.system.lib_dependency_search.platform_default -->

Uses the operating system’s default dependency search behavior.

### `riwo::system::lib_dependency_search::library_and_system` <a name="riwo-system-library-riwo-system-lib-dependency-search-library-and-system"></a>

<!-- signature:riwo.system.library.riwo.system.lib_dependency_search.library_and_system -->

Searches the library directory first and then follows the platform system search rules.

### `riwo::system::library_options` <a name="riwo-system-library-riwo-system-library-options"></a>

<!-- signature:riwo.system.library.riwo.system.library_options -->

Public data members:

- `search_dirs` — Directories searched in the listed order.
- `version` — Requested library version.
- `search` — Policy for locating dependent libraries.
- `exact_path` — Treat the supplied name as an exact path.
- `bind_now` — Request eager symbol binding when supported by the platform.

### `riwo::system::library` <a name="riwo-system-library-riwo-system-library"></a>

<!-- signature:riwo.system.library.riwo.system.library -->

Stores a library name and resolution options. Construction may resolve a candidate path but does not load the library.

### `riwo::system::library::path_t` <a name="riwo-system-library-riwo-system-library-path-t"></a>

<!-- signature:riwo.system.library.riwo.system.library.path_t -->

Filesystem path type used to identify and report the library file.

### `riwo::system::library::error_stage` <a name="riwo-system-library-riwo-system-library-error-stage"></a>

<!-- signature:riwo.system.library.riwo.system.library.error_stage -->

Identifies whether dynamic-library resolution or loading failed.

### `riwo::system::library::error_stage::resolve` <a name="riwo-system-library-riwo-system-library-error-stage-resolve"></a>

<!-- signature:riwo.system.library.riwo.system.library.error_stage.resolve -->

Identifies a failure while searching for a library file.

### `riwo::system::library::error_stage::load` <a name="riwo-system-library-riwo-system-library-error-stage-load"></a>

<!-- signature:riwo.system.library.riwo.system.library.error_stage.load -->

Identifies a failure while loading a resolved library file.

### `riwo::system::library::error` <a name="riwo-system-library-riwo-system-library-error"></a>

<!-- signature:riwo.system.library.riwo.system.library.error -->

Public data members:

- `stage` — Whether resolution or loading failed.
- `code` — Operating-system error code.
- `attempted_paths` — Candidate paths examined during resolution.
- `message` — Human-readable diagnostic.

### `riwo::system::library::library overload 1` <a name="riwo-system-library-riwo-system-library-library"></a>

<!-- signature:riwo.system.library.riwo.system.library.library -->

Stores a library name and resolution options. Construction may resolve a candidate path but does not load the library.

### `riwo::system::library::~library` <a name="riwo-system-library-riwo-system-library-destructor"></a>

<!-- signature:riwo.system.library.riwo.system.library.destructor -->

Releases resources owned by this object.

### `riwo::system::library::library overload 2` <a name="riwo-system-library-riwo-system-library-library-overload-2"></a>

<!-- signature:riwo.system.library.riwo.system.library.library.overload-2 -->

Stores a path and options for a specific library file. Construction does not load the library.

### `riwo::system::library::operator =` <a name="riwo-system-library-riwo-system-library-operator-equals"></a>

<!-- signature:riwo.system.library.riwo.system.library.operator-equals -->

Moves ownership from other into this object.

### `riwo::system::library::resolve` <a name="riwo-system-library-riwo-system-library-resolve"></a>

<!-- signature:riwo.system.library.riwo.system.library.resolve -->

Searches for a matching library file without loading it. The result contains the selected path or a resolution error.

### `riwo::system::library::open` <a name="riwo-system-library-riwo-system-library-open"></a>

<!-- signature:riwo.system.library.riwo.system.library.open -->

Resolves the configured name and loads the library. On failure, the error identifies the failed stage and attempted paths.

### `riwo::system::library::load` <a name="riwo-system-library-riwo-system-library-load"></a>

<!-- signature:riwo.system.library.riwo.system.library.load -->

Loads the resolved library into the current process.

### `riwo::system::library::unload` <a name="riwo-system-library-riwo-system-library-unload"></a>

<!-- signature:riwo.system.library.riwo.system.library.unload -->

Unloads the library when no bound interface still requires it.

### `riwo::system::library::interface overload 1` <a name="riwo-system-library-riwo-system-library-interface"></a>

<!-- signature:riwo.system.library.riwo.system.library.interface -->

Looks up the named exported symbol. The typed overload converts the address to the requested function pointer type; a missing symbol produces an empty optional.

### `riwo::system::library::interface overload 2` <a name="riwo-system-library-riwo-system-library-interface-overload-2"></a>

<!-- signature:riwo.system.library.riwo.system.library.interface.overload-2 -->

Looks up the named exported symbol and converts it to the requested function pointer type. A missing symbol produces an empty optional.

### `riwo::system::library::interface overload 3` <a name="riwo-system-library-riwo-system-library-interface-overload-3"></a>

<!-- signature:riwo.system.library.riwo.system.library.interface.overload-3 -->

Looks up the named exported symbol and converts it to the requested function pointer type. A missing symbol produces an empty optional.

### `riwo::system::library::bind` <a name="riwo-system-library-riwo-system-library-bind"></a>

<!-- signature:riwo.system.library.riwo.system.library.bind -->

Returns a callable whose copies keep the library loaded.

### `riwo::system::library::create` <a name="riwo-system-library-riwo-system-library-create"></a>

<!-- signature:riwo.system.library.riwo.system.library.create -->

Calls the exported factory and stores its result with the matching destroy function. The returned owner keeps the library loaded until destruction.

### `riwo::system::library::exists` <a name="riwo-system-library-riwo-system-library-exists"></a>

<!-- signature:riwo.system.library.riwo.system.library.exists -->

Checks whether the loaded library exports the named symbol.

### `riwo::system::library::is_loaded` <a name="riwo-system-library-riwo-system-library-is-loaded"></a>

<!-- signature:riwo.system.library.riwo.system.library.is_loaded -->

Reports whether the library is loaded.

### `riwo::system::library::file_name` <a name="riwo-system-library-riwo-system-library-file-name"></a>

<!-- signature:riwo.system.library.riwo.system.library.file_name -->

Returns the file name supplied when opening the library.

### `riwo::system::library::loaded_path` <a name="riwo-system-library-riwo-system-library-loaded-path"></a>

<!-- signature:riwo.system.library.riwo.system.library.loaded_path -->

Returns the resolved path of the loaded library.

## Behavior <a name="behavior"></a>

Use resolve() to inspect path selection. open() combines resolution and loading. Use a typed interface when the exported ABI is known. bind() keeps the module alive with the callable. Do not unload while a raw symbol pointer or a call into the module is still in use.

## Errors and lifetime <a name="errors"></a>

resolve() and open() return structured errors with a failure stage and attempted paths. Other fallible operations report system errors through their result. Bound functions extend the library lifetime. An untyped interface pointer is valid only while the library remains loaded.

## Related documentation <a name="related"></a>

- [System dynamic library example](dynamic-library-example.md)
- [System Module](../modules/system-index.md)
