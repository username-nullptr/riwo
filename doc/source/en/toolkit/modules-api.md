`modules` registers application components, starts them in dependency order, and stops them in reverse order. Initializers and cleanup callbacks are registered before `do_init()` is called.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/toolkit/modules.h>` or `<riwo/toolkit.h>`, then link the Toolkit component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS toolkit)
target_link_libraries(app PRIVATE Riwo::toolkit)
```

## Register modules and dependencies <a name="declarations"></a>

### `modules` <a name="ref-modules"></a>

<!-- signature:riwo.toolkit.modules -->

Provides one process-wide registry of named startup and shutdown callbacks. Register modules before beginning initialization.

#### `dependency` <a name="ref-modules-dependency"></a>

<!-- signature:riwo.toolkit.modules.dependency -->

Each module has a unique name. `dependency::parents` lists modules that must start first. `children` declares the reverse relationship. The registry combines these edges into one dependency graph. Register an initializer with `reg_init()` or the `RIWO_TOOLKIT_MODULE_INIT` macro. An initializer can take no arguments or receive the command-line `string_vector`, and can return `void` or `bool`. A `void` initializer succeeds when it returns. A `bool` initializer reports success or failure.

Use `RIWO_TOOLKIT_MODULE_DEINIT` or `reg_deinit()` to register an optional cleanup callback. A cleanup callback may be registered for a name that has no initializer, which is useful for process-wide facilities that only need flushing or shutdown.

### Initialization results <a name="ref-modules-unexpected"></a>

<!-- signature:riwo.toolkit.modules.unexpected -->

`do_init()` accepts `argc` and `argv`, a `string_vector`, or no arguments. By default it initializes synchronously. The completion token can request a future or detached operation. Callback overloads can schedule completion on an executor. Inspect `failures`, `unregistered`, and `children` to report the failing module, missing registrations, and dependent modules skipped after failure. `startup_exceptions` holds captured exceptions. The registry attempts to stop modules already started, and records cleanup failures in `rollback_failures`.

## Start and stop the graph <a name="behavior"></a>

This program prints the registered graph, initializes modules using the process arguments, then stops the graph and checks both shutdown fields.

<!-- snippet:toolkit.modules.lifecycle -->
[`examples/toolkit/modules/main.cpp`](../../../../examples/toolkit/modules/main.cpp)
<!-- /snippet -->

Initialization proceeds after parent modules have succeeded. Shutdown runs cleanup callbacks in reverse dependency order. If startup fails, successful earlier modules are rolled back automatically. `do_stop()` returns `stop_result`, containing cleanup `failures` and a `busy` flag. `busy` is true when initialization or shutdown is already in progress. `sprint()` returns a textual representation of the registered dependency graph.

## Errors and lifecycle <a name="errors"></a>

Module registration occurs during static initialization, so all participating translation units must be linked into the program. Names must be unique and dependencies must form an acyclic graph. Invalid graph configuration can throw during initialization. A failed initializer or an exception prevents its dependents from starting. Cleanup failures are reported and do not stop the registry from attempting the remaining cleanup callbacks.

## Complete public declarations <a name="full-declarations"></a>

The blocks below list the complete public signatures, including overloads. The sections above explain how the APIs behave and how to use them.

### Module registry <a name="reference-modules"></a>

#### `riwo::toolkit::modules::init_func_v` <a name="ref-modules-init-func-v"></a>

<!-- signature:riwo.toolkit.modules.init-func-v -->

Accepts initializers with no arguments or a `string_vector` argument and a `void` or `bool` result.

#### `riwo::toolkit::modules::reg_init` <a name="ref-modules-reg-init-with-dependencies"></a>

<!-- signature:riwo.toolkit.modules.reg-init.with-dependencies -->

Registers an initializer with explicit dependencies. Its parents must start first, and its children must wait for it.

#### `riwo::toolkit::modules::reg_init` <a name="ref-modules-reg-init"></a>

<!-- signature:riwo.toolkit.modules.reg-init -->

Registers an initializer without declaring any parent or child edges in this call.

#### `riwo::toolkit::modules::init_callable_v` <a name="ref-modules-init-callable-v"></a>

<!-- signature:riwo.toolkit.modules.init-callable-v -->

Tests whether a completion callback can receive the startup report or be invoked with no arguments.

#### `riwo::toolkit::modules::init_token_v` <a name="ref-modules-init-token-v"></a>

<!-- signature:riwo.toolkit.modules.init-token-v -->

Accepts synchronous, future, detached and callback completion forms for module startup.

#### `riwo::toolkit::modules::do_init` <a name="ref-modules-do-init-argc-argv-token"></a>

<!-- signature:riwo.toolkit.modules.do-init.argc-argv.token -->

Copies the process arguments into a vector and starts the graph. The default token waits for the startup report.

#### `riwo::toolkit::modules::do_init` <a name="ref-modules-do-init-arguments-token"></a>

<!-- signature:riwo.toolkit.modules.do-init.arguments.token -->

Supplies an existing argument vector to initializers. Use `use_future` to receive a future containing the startup report.

#### `riwo::toolkit::modules::do_init` <a name="ref-modules-do-init-no-arguments-token"></a>

<!-- signature:riwo.toolkit.modules.do-init.no-arguments.token -->

Starts with an empty argument vector. A detached token discards the startup report.

#### `riwo::toolkit::modules::do_init` <a name="ref-modules-do-init-argc-argv-callback"></a>

<!-- signature:riwo.toolkit.modules.do-init.argc-argv.callback -->

Passes the process arguments to startup and schedules the completion callback on `exec`.

#### `riwo::toolkit::modules::do_init` <a name="ref-modules-do-init-arguments-callback"></a>

<!-- signature:riwo.toolkit.modules.do-init.arguments.callback -->

Runs startup with the supplied argument vector and dispatches the result callback through the chosen executor.

#### `riwo::toolkit::modules::do_init` <a name="ref-modules-do-init-no-arguments-callback"></a>

<!-- signature:riwo.toolkit.modules.do-init.no-arguments.callback -->

Starts without application arguments and delivers completion through the supplied executor.

#### `riwo::toolkit::modules::stop_result` <a name="ref-modules-stop-result"></a>

<!-- signature:riwo.toolkit.modules.stop-result -->

Inspect `busy` to detect an overlapping operation and `failures` to identify modules whose cleanup failed.

#### `riwo::toolkit::modules::reg_deinit` <a name="ref-modules-reg-deinit"></a>

<!-- signature:riwo.toolkit.modules.reg-deinit -->

Associates a cleanup callback with a module name. It may be registered even if the module needs no initializer.

#### `riwo::toolkit::modules::do_stop` <a name="ref-modules-do-stop"></a>

<!-- signature:riwo.toolkit.modules.do-stop -->

Attempts cleanup in reverse dependency order. Check the result even if only one module registered a cleanup callback.

#### `riwo::toolkit::modules::sprint` <a name="ref-modules-sprint"></a>

<!-- signature:riwo.toolkit.modules.sprint -->

Returns a text rendering of the registered dependency graph for inspection before startup.

## Related pages <a name="related"></a>

- [Toolkit modules example](modules-example.md) shows dependency ordering, startup failure, and rollback.
- [Toolkit Module](../modules/toolkit-index.md) introduces the Toolkit module.
- [riwo::toolkit::logger](logging-api.md) shows the Toolkit logger used by cleanup callbacks.
