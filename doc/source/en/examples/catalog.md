This catalog maps every executable example declared in `examples/CMakeLists.txt` to its CMake target, source file, and module requirements. Target availability follows the corresponding `RIWO_BUILD_*` option. The optional entries are called out explicitly.

## Overview <a name="overview"></a>

Build all enabled examples with `RIWO_BUILD_EXAMPLES=ON`, or build an individual target using the `riwo.example.<module>.<name>` convention. The [examples README](../../../../examples/README.md) provides build profiles and additional run notes. Full bilingual walkthroughs are available for the linked example pages.

## Browse examples <a name="behavior"></a>

### [Core](../modules/core-index.md) <a name="core"></a>

- [Algorithms walkthrough](../core/algorithms-example.md) — `riwo.example.core.algorithms`, `examples/core/algorithms.cpp`, percent encoding and wildcard matching.
- [Executable paths walkthrough](../core/executable-paths-example.md) — `riwo.example.core.executable_paths`, `examples/core/executable_paths.cpp`, executable and application paths.
- [Execution loop walkthrough](../core/execution.md) — `riwo.example.core.execution`, `examples/core/execution.cpp`, dispatch, posting, timers, and event-loop shutdown.
- [Lock-free queue walkthrough](../core/lock-free-queue-example.md) — `riwo.example.core.lock_free_queue`, `examples/core/lock_free_queue.cpp`, concurrent producer and consumer.
- [Value walkthrough](../core/value-example.md) — `riwo.example.core.value`, `examples/core/value.cpp`, value conversion and formatting.

### [Coroutine](../modules/coroutine-index.md) <a name="coro"></a>

Requires `RIWO_BUILD_CORO=ON`.

- [Basics walkthrough](../coro/basics-example.md) — `riwo.example.coro.basics`, `examples/coro/basics.cpp`, awaitable start, future wait, delay, and worker switch.
- [Mutex walkthrough](../coro/mutex-example.md) — `riwo.example.coro.mutex`, `examples/coro/mutex.cpp`, coroutine mutex and unique lock.
- [Shared-mutex walkthrough](../coro/shared-mutex-example.md) — `riwo.example.coro.shared_mutex`, `examples/coro/shared_mutex.cpp`, shared readers and exclusive writer.
- [Semaphore walkthrough](../coro/semaphore-example.md) — `riwo.example.coro.semaphore`, `examples/coro/semaphore.cpp`, bounded concurrent work.
- [Condition-variable walkthrough](../coro/condition-variable-example.md) — `riwo.example.coro.condition_variable`, `examples/coro/condition_variable.cpp`, predicate wait and notification.

### [Crypto](../modules/crypto-index.md) <a name="crypto"></a>

Requires `RIWO_BUILD_CRYPTO=ON`.

- [Crypto algorithms walkthrough](../crypto/algorithms-example.md) — `riwo.example.crypto.algorithms`, `examples/crypto/algorithms.cpp`, digests, Base64, HMAC verification, and UUID generation.

### [System](../modules/system-index.md) <a name="system"></a>

Requires `RIWO_BUILD_SYSTEM=ON`.

- [Filesystem watcher walkthrough](../system/filesystem-watcher-example.md) — `riwo.example.system.filesystem_watcher`, `examples/system/filesystem_watcher.cpp`, synchronous and asynchronous directory notifications.
- [Dynamic library walkthrough](../system/dynamic-library-example.md) — `riwo.example.system.dynamic_library`, `examples/system/dynamic_library.cpp`, loads a plugin and resolves a symbol. CMake also builds the `riwo.example.system.dynamic_library_plugin` shared-library fixture from `examples/system/dynamic_library_plugin.cpp`.
- [Environment walkthrough](../system/environment-example.md) — `riwo.example.system.environment`, `examples/system/environment.cpp`, environment variables, user, and home directory.
- [Files walkthrough](../system/files-example.md) — `riwo.example.system.files`, `examples/system/files.cpp`, application paths, temporary files, and file locks.
- [Process walkthrough](../system/process-example.md) — `riwo.example.system.process`, `examples/system/process.cpp`, child process start, output, join, and exit code.
- [Process capture walkthrough](../system/process-capture-example.md) — `riwo.example.system.process_capture`, `examples/system/process_capture.cpp`, bounded stdout and stderr capture.
- [Process standard-I/O walkthrough](../system/process-stdio-example.md) — `riwo.example.system.process_stdio`, `examples/system/process_stdio.cpp`, child stdin, EOF, and redirected stdout.

### [HTTP](../modules/http-index.md) <a name="http"></a>

HTTP examples require `RIWO_BUILD_HTTP=ON`, with [Crypto](../modules/crypto-index.md) and [System](../modules/system-index.md) enabled. `https_server` is added when OpenSSL support is enabled.

- [Buffered and streaming client walkthrough](../http/client-example.md) — `riwo.example.http.client`, `examples/http/client.cpp`, buffered and streaming requests.
- [Synchronous HTTP client walkthrough](../http/client-sync-example.md) — `riwo.example.http.client_sync`, `examples/http/client_sync.cpp`, a checked GET request to the local server.
- [Awaitable client walkthrough](../http/client-awaitable-example.md) — `riwo.example.http.client_awaitable`, `examples/http/client_awaitable.cpp`, coroutine GET request.
- [Cookie client walkthrough](../http/client-cookies-example.md) — `riwo.example.http.client_cookies`, `examples/http/client_cookies.cpp`, cookie capture and redirect handling.
- [File client walkthrough](../http/client-file-example.md) — `riwo.example.http.client_file`, `examples/http/client_file.cpp`, file transfer, progress, conditional and range requests.
- [Proxy client walkthrough](../http/proxy-client-example.md) — `riwo.example.http.proxy_client`, `examples/http/proxy_client.cpp`, HTTP and SOCKS5 proxy connections.
- [Protocol engine walkthrough](../http/protocol-example.md) — `riwo.example.http.protocol`, `examples/http/protocol.cpp`, socket-free HTTP protocol engines.
- [Server walkthrough](../http/server-example.md) — `riwo.example.http.server`, `examples/http/server.cpp`, routes, cookies, streaming bodies, and trailers.
- [Custom acceptor walkthrough](../http/server-acceptor-example.md) — `riwo.example.http.server_acceptor`, `examples/http/server_acceptor.cpp`, custom server acceptor.
- [Middleware and controller walkthrough](../http/server-aop-example.md) — `riwo.example.http.server_aop`, `examples/http/server_aop.cpp`, route middleware and controller objects.
- [Server file walkthrough](../http/server-file-example.md) — `riwo.example.http.server_file`, `examples/http/server_file.cpp`, file responses, range handling, and uploads.
- [Session walkthrough](../http/server-session-example.md) — `riwo.example.http.server_session`, `examples/http/server_session.cpp`, application sessions and cookies.
- [Custom transport walkthrough](../http/transport-example.md) — `riwo.example.http.transport`, `examples/http/transport.cpp`, custom byte stream and connector without opening a socket.
- [TLS server walkthrough](../http/https-server-example.md) — `riwo.example.http.https_server`, `examples/http/https_server.cpp`, TLS server with ALPN. Available only with OpenSSL support.

### [WebSocket](../modules/websocket-index.md) <a name="websocket"></a>

Requires `RIWO_BUILD_WEBSOCKET=ON` and [HTTP](../modules/http-index.md).

- [WebSocket client walkthrough](../websocket/echo-example.md) — `riwo.example.websocket.client`, `examples/websocket/client.cpp`, subprotocol negotiation, a text echo, and clean close.
- [WebSocket server walkthrough](../websocket/server-example.md) — `riwo.example.websocket.server`, `examples/websocket/server.cpp`, required subprotocol negotiation and text/binary echo handling.

### [Msgbus](../modules/msgbus-index.md) <a name="msgbus"></a>

Requires `RIWO_BUILD_MSGBUS=ON`.

- [Local publish/subscribe walkthrough](../msgbus/simple.md) — `riwo.example.msgbus.simple`, `examples/msgbus/simple.cpp`, default and named domains.
- [Local bus walkthrough](../msgbus/local-example.md) — `riwo.example.msgbus.local`, `examples/msgbus/local.cpp` and `examples/msgbus/local/`, local fan commands, state updates, dashboard, and audit subscriber.
- [Backends walkthrough](../msgbus/backends-example.md) — `riwo.example.msgbus.backends`, `examples/msgbus/backends.cpp` and `examples/msgbus/backends/`, telemetry and alarm transitions using the local or UDP backend.
- [Topic state walkthrough](../msgbus/topic-state-example.md) — `riwo.example.msgbus.topic_state`, `examples/msgbus/topic_state.cpp` and `examples/msgbus/topic_state/`, replicated state, edit conflicts, and late joins.

### [Toolkit](../modules/toolkit-index.md) <a name="toolkit"></a>

Requires `RIWO_BUILD_TOOLKIT=ON`. The `config` example also requires [System](../modules/system-index.md).

- [Argument parser walkthrough](../toolkit/args-parser.md) — `riwo.example.toolkit.args_parser`, `examples/toolkit/args_parser.cpp`, global options and a subcommand.
- [INI walkthrough](../toolkit/ini-example.md) — `riwo.example.toolkit.ini`, `examples/toolkit/ini.cpp`, read, update, and save INI settings.
- [Logger walkthrough](../toolkit/logger-example.md) — `riwo.example.toolkit.logger`, `examples/toolkit/logger.cpp`, default and named loggers.
- [Structured logger walkthrough](../toolkit/structured-logger-example.md) — `riwo.example.toolkit.structured_logger`, `examples/toolkit/structured_logger.cpp`, structured JSON Lines logging and request context.
- [Observer walkthrough](../toolkit/observer-example.md) — `riwo.example.toolkit.observer`, `examples/toolkit/observer.cpp`, ID-addressed callback lifecycle.
- [Signal and slot walkthrough](../toolkit/signal-slot-example.md) — `riwo.example.toolkit.signal_slot`, `examples/toolkit/signal_slot.cpp`, function and lambda slots.
- [Module lifecycle walkthrough](../toolkit/modules-example.md) — `riwo.example.toolkit.modules`, `examples/toolkit/modules/`, dependency-ordered module startup, reverse shutdown, and rollback.
- [Configuration walkthrough](../toolkit/config-example.md) — `riwo.example.toolkit.config`, `examples/toolkit/config.cpp`, layered configuration from defaults, INI, environment, and CLI. Available when [System](../modules/system-index.md) is enabled.

## Related pages <a name="related"></a>

- [Build and install Riwo](../getting-started/build-install.md) explains module options and build configurations.
- [Core Module](../modules/core-index.md) links to the Core concepts, tutorials, examples, and API reference.
- The source-tree [examples README](../../../../examples/README.md) describes run arguments, default ports, and side effects.
