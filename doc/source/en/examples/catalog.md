This catalog maps every executable example declared in `examples/CMakeLists.txt` to its CMake target, source file, and module requirements. Target availability follows the corresponding `RIWO_BUILD_*` option. The optional entries are called out explicitly.

## Overview {#overview}

Build all enabled examples with `RIWO_BUILD_EXAMPLES=ON`, or build an individual target using the `riwo.example.<module>.<name>` convention. The [examples README]({{repo:examples/README.md}}) provides build profiles and additional run notes. Full bilingual walkthroughs are available for the linked example pages.

## Browse examples {#behavior}

### [Core]({{page:module.core}}) {#core}

- [Algorithms walkthrough]({{page:core.example.algorithms}}) — `riwo.example.core.algorithms`, `examples/core/algorithms.cpp`, percent encoding and wildcard matching.
- [Executable paths walkthrough]({{page:core.example.executable-paths}}) — `riwo.example.core.executable_paths`, `examples/core/executable_paths.cpp`, executable and application paths.
- [Execution loop walkthrough]({{page:core.execution}}) — `riwo.example.core.execution`, `examples/core/execution.cpp`, dispatch, posting, timers, and event-loop shutdown.
- [Lock-free queue walkthrough]({{page:core.example.lock-free-queue}}) — `riwo.example.core.lock_free_queue`, `examples/core/lock_free_queue.cpp`, concurrent producer and consumer.
- [Value walkthrough]({{page:core.example.value}}) — `riwo.example.core.value`, `examples/core/value.cpp`, value conversion and formatting.

### [Coroutine]({{page:module.coro}}) {#coro}

Requires `RIWO_BUILD_CORO=ON`.

- [Basics walkthrough]({{page:coro.example.basics}}) — `riwo.example.coro.basics`, `examples/coro/basics.cpp`, awaitable start, future wait, delay, and worker switch.
- [Mutex walkthrough]({{page:coro.example.mutex}}) — `riwo.example.coro.mutex`, `examples/coro/mutex.cpp`, coroutine mutex and unique lock.
- [Shared-mutex walkthrough]({{page:coro.example.shared-mutex}}) — `riwo.example.coro.shared_mutex`, `examples/coro/shared_mutex.cpp`, shared readers and exclusive writer.
- [Semaphore walkthrough]({{page:coro.example.semaphore}}) — `riwo.example.coro.semaphore`, `examples/coro/semaphore.cpp`, bounded concurrent work.
- [Condition-variable walkthrough]({{page:coro.example.condition-variable}}) — `riwo.example.coro.condition_variable`, `examples/coro/condition_variable.cpp`, predicate wait and notification.

### [Crypto]({{page:module.crypto}}) {#crypto}

Requires `RIWO_BUILD_CRYPTO=ON`.

- [Crypto algorithms walkthrough]({{page:crypto.example.algorithms}}) — `riwo.example.crypto.algorithms`, `examples/crypto/algorithms.cpp`, digests, Base64, HMAC verification, and UUID generation.

### [System]({{page:module.system}}) {#system}

Requires `RIWO_BUILD_SYSTEM=ON`.

- [Directory watcher walkthrough]({{page:system.example.directory-watcher}}) — `riwo.example.system.directory_watcher`, `examples/system/directory_watcher.cpp`, synchronous and asynchronous directory notifications.
- [Dynamic library walkthrough]({{page:system.example.dynamic-library}}) — `riwo.example.system.dynamic_library`, `examples/system/dynamic_library.cpp`, loads a plugin and resolves a symbol. CMake also builds the `riwo.example.system.dynamic_library_plugin` shared-library fixture from `examples/system/dynamic_library_plugin.cpp`.
- [Environment walkthrough]({{page:system.example.environment}}) — `riwo.example.system.environment`, `examples/system/environment.cpp`, environment variables, user, and home directory.
- [Files walkthrough]({{page:system.example.files}}) — `riwo.example.system.files`, `examples/system/files.cpp`, application paths, temporary files, and file locks.
- [Process walkthrough]({{page:system.example.process}}) — `riwo.example.system.process`, `examples/system/process.cpp`, child process start, output, join, and exit code.
- [Process capture walkthrough]({{page:system.example.process-capture}}) — `riwo.example.system.process_capture`, `examples/system/process_capture.cpp`, bounded stdout and stderr capture.
- [Process standard-I/O walkthrough]({{page:system.example.process-stdio}}) — `riwo.example.system.process_stdio`, `examples/system/process_stdio.cpp`, child stdin, EOF, and redirected stdout.

### [HTTP]({{page:module.http}}) {#http}

HTTP examples require `RIWO_BUILD_HTTP=ON`, with [Crypto]({{page:module.crypto}}) and [System]({{page:module.system}}) enabled. `https_server` is added when OpenSSL support is enabled.

- [Buffered and streaming client walkthrough]({{page:http.example.client}}) — `riwo.example.http.client`, `examples/http/client.cpp`, buffered and streaming requests.
- [Synchronous HTTP client walkthrough]({{page:http.example.client-sync}}) — `riwo.example.http.client_sync`, `examples/http/client_sync.cpp`, a checked GET request to the local server.
- [Awaitable client walkthrough]({{page:http.example.client-awaitable}}) — `riwo.example.http.client_awaitable`, `examples/http/client_awaitable.cpp`, coroutine GET request.
- [Cookie client walkthrough]({{page:http.example.client-cookies}}) — `riwo.example.http.client_cookies`, `examples/http/client_cookies.cpp`, cookie capture and redirect handling.
- [File client walkthrough]({{page:http.example.client-file}}) — `riwo.example.http.client_file`, `examples/http/client_file.cpp`, file transfer, progress, conditional and range requests.
- [Proxy client walkthrough]({{page:http.example.proxy-client}}) — `riwo.example.http.proxy_client`, `examples/http/proxy_client.cpp`, HTTP and SOCKS5 proxy connections.
- [Protocol engine walkthrough]({{page:http.example.protocol}}) — `riwo.example.http.protocol`, `examples/http/protocol.cpp`, socket-free HTTP protocol engines.
- [Server walkthrough]({{page:http.example.server}}) — `riwo.example.http.server`, `examples/http/server.cpp`, routes, cookies, streaming bodies, and trailers.
- [Custom acceptor walkthrough]({{page:http.example.server-acceptor}}) — `riwo.example.http.server_acceptor`, `examples/http/server_acceptor.cpp`, custom server acceptor.
- [Middleware and controller walkthrough]({{page:http.example.server-aop}}) — `riwo.example.http.server_aop`, `examples/http/server_aop.cpp`, route middleware and controller objects.
- [Server file walkthrough]({{page:http.example.server-file}}) — `riwo.example.http.server_file`, `examples/http/server_file.cpp`, file responses, range handling, and uploads.
- [Session walkthrough]({{page:http.example.server-session}}) — `riwo.example.http.server_session`, `examples/http/server_session.cpp`, application sessions and cookies.
- [Custom transport walkthrough]({{page:http.example.transport}}) — `riwo.example.http.transport`, `examples/http/transport.cpp`, custom byte stream and connector without opening a socket.
- [TLS server walkthrough]({{page:http.example.https-server}}) — `riwo.example.http.https_server`, `examples/http/https_server.cpp`, TLS server with ALPN. Available only with OpenSSL support.

### [WebSocket]({{page:module.websocket}}) {#websocket}

Requires `RIWO_BUILD_WEBSOCKET=ON` and [HTTP]({{page:module.http}}).

- [WebSocket client walkthrough]({{page:websocket.example.echo}}) — `riwo.example.websocket.client`, `examples/websocket/client.cpp`, subprotocol negotiation, a text echo, and clean close.
- [WebSocket server walkthrough]({{page:websocket.example.server}}) — `riwo.example.websocket.server`, `examples/websocket/server.cpp`, required subprotocol negotiation and text/binary echo handling.

### [Msgbus]({{page:module.msgbus}}) {#msgbus}

Requires `RIWO_BUILD_MSGBUS=ON`.

- [Local publish/subscribe walkthrough]({{page:msgbus.simple}}) — `riwo.example.msgbus.simple`, `examples/msgbus/simple.cpp`, default and named domains.
- [Local bus walkthrough]({{page:msgbus.local}}) — `riwo.example.msgbus.local`, `examples/msgbus/local.cpp` and `examples/msgbus/local/`, local fan commands, state updates, dashboard, and audit subscriber.
- [Backends walkthrough]({{page:msgbus.backends}}) — `riwo.example.msgbus.backends`, `examples/msgbus/backends.cpp` and `examples/msgbus/backends/`, telemetry and alarm transitions using the local or UDP backend.
- [Topic state walkthrough]({{page:msgbus.topic-state}}) — `riwo.example.msgbus.topic_state`, `examples/msgbus/topic_state.cpp` and `examples/msgbus/topic_state/`, replicated state, edit conflicts, and late joins.

### [Toolkit]({{page:module.toolkit}}) {#toolkit}

Requires `RIWO_BUILD_TOOLKIT=ON`. The `config` example also requires [System]({{page:module.system}}).

- [Argument parser walkthrough]({{page:toolkit.example.args-parser}}) — `riwo.example.toolkit.args_parser`, `examples/toolkit/args_parser.cpp`, global options and a subcommand.
- [INI walkthrough]({{page:toolkit.example.ini}}) — `riwo.example.toolkit.ini`, `examples/toolkit/ini.cpp`, read, update, and save INI settings.
- [Logger walkthrough]({{page:toolkit.example.logger}}) — `riwo.example.toolkit.logger`, `examples/toolkit/logger.cpp`, default and named loggers.
- [Structured logger walkthrough]({{page:toolkit.example.structured-logger}}) — `riwo.example.toolkit.structured_logger`, `examples/toolkit/structured_logger.cpp`, structured JSON Lines logging and request context.
- [Observer walkthrough]({{page:toolkit.example.observer}}) — `riwo.example.toolkit.observer`, `examples/toolkit/observer.cpp`, ID-addressed callback lifecycle.
- [Signal and slot walkthrough]({{page:toolkit.example.signal-slot}}) — `riwo.example.toolkit.signal_slot`, `examples/toolkit/signal_slot.cpp`, function and lambda slots.
- [Module lifecycle walkthrough]({{page:toolkit.example.modules}}) — `riwo.example.toolkit.modules`, `examples/toolkit/modules/`, dependency-ordered module startup, reverse shutdown, and rollback.
- [Configuration walkthrough]({{page:toolkit.example.config}}) — `riwo.example.toolkit.config`, `examples/toolkit/config.cpp`, layered configuration from defaults, INI, environment, and CLI. Available when [System]({{page:module.system}}) is enabled.

## Related pages {#related}

- {{page:getting-started.build-install}} explains module options and build configurations.
- {{page:module.core}} links to the Core concepts, tutorials, examples, and API reference.
- The source-tree [examples README]({{repo:examples/README.md}}) describes run arguments, default ports, and side effects.
