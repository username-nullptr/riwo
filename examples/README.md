# Riwo Examples

This is the canonical catalogue of runnable examples. Programs follow the source
module layout and intentionally stay small enough to read beside the
corresponding guide.

## Build and locate examples

Enable examples and every module you want to inspect:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
  -DRIWO_BUILD_MSGBUS=ON \
  -DRIWO_BUILD_HTTP=ON \
  -DRIWO_BUILD_HTTP=ON \
  -DRIWO_BUILD_WEBSOCKET=ON \
  -DRIWO_BUILD_WEBSOCKET=ON \
  -DRIWO_BUILD_TOOLKIT=ON \
  -DRIWO_BUILD_EXAMPLES=ON
cmake --build build --parallel
```

CMake adds examples only for enabled modules and capabilities. In particular,
HTTPS and WSS examples require `RIWO_OPENSSL_SUPPORT=ON`.

| Item | Convention |
| --- | --- |
| CMake target | `riwo.example.<module>.<name>` |
| Single-config executable | `<build>/output/examples/<module>/<name>` |
| Multi-config executable | The generator may add a configuration directory |
| Install destination | `examples/<module>/` below the install prefix |

Build one program without building every example:

```sh
cmake --build build --target riwo.example.core.execution
```

## Core

Core examples have no optional module requirement.

| Program | Demonstrates | Arguments / side effects |
| --- | --- | --- |
| [`algorithms`](core/algorithms.cpp) | Percent encoding and wildcard matching | None |
| [`executable_paths`](core/executable_paths.cpp) | Executable path and executable-relative resolution | None |
| [`execution`](core/execution.cpp) | Dispatch, post, timers, cancellation, event loop | None; runs for about one second |
| [`lock_free_queue`](core/lock_free_queue.cpp) | Concurrent producer/consumer queue | None |
| [`value`](core/value.cpp) | Text/numeric conversion and formatting | None |

## Crypto

Requires `RIWO_BUILD_CRYPTO=ON` (the default).

| Program | Demonstrates | Arguments / side effects |
| --- | --- | --- |
| [`algorithms`](crypto/algorithms.cpp) | SHA-1 over bytes, incremental SHA-256, Base64 round trip, Base64URL-encoded HMAC-SHA256 tag and verification, UUID generation | None |

## System

Requires `RIWO_BUILD_SYSTEM=ON` (the default).

| Program | Demonstrates | Arguments / side effects |
| --- | --- | --- |
| [`environment`](system/environment.cpp) | Environment variables, current user, and home directory | Temporarily sets `RIWO_SYSTEM_EXAMPLE` |
| [`files`](system/files.cpp) | Application paths, scoped temporary files and directories, and exclusive file locks | Writes and cleans up a temporary directory |
| [`directory_watcher`](system/directory_watcher.cpp) | Synchronous and asynchronous waits for file creation and removal | Watches a temporary directory |
| [`dynamic_library`](system/dynamic_library.cpp) | Load a shared library and resolve a symbol | Optional plugin path, defaults to the `dynamic_library_plugin` fixture built beside the example |
| [`process`](system/process.cpp) | Child start, stdout, join, exit code | Runs the platform echo command |
| [`process_capture`](system/process_capture.cpp) | Literal arguments, bounded stdout and stderr capture, and exit code | Runs itself as a child process |
| [`process_stdio`](system/process_stdio.cpp) | Write to child stdin, signal EOF, and redirect stdout to a file | Runs `sort` and cleans up a temporary output file |

## Coroutines

Requires `RIWO_BUILD_CORO=ON` (the default).

| Program | Demonstrates |
| --- | --- |
| [`basics`](coro/basics.cpp) | Awaitable start, future wait, delay, worker switch |
| [`mutex`](coro/mutex.cpp) | Coroutine mutex and unique lock |
| [`shared_mutex`](coro/shared_mutex.cpp) | Shared readers and exclusive writer |
| [`semaphore`](coro/semaphore.cpp) | Limited concurrent coroutine work |
| [`condition_variable`](coro/condition_variable.cpp) | Predicate wait and notification |

These programs are self-contained and take no arguments.

## Msgbus

Configure with `RIWO_BUILD_MSGBUS=ON` and `RIWO_BUILD_EXAMPLES=ON`.

| Program | Demonstrates | Arguments / default |
| --- | --- | --- |
| [`simple`](msgbus/simple.cpp) | Register existing bus objects and publish and subscribe through the default and named domains | None |
| [`local`](msgbus/local.cpp) | Fan commands, state updates, and an audit subscriber on a shared local bus | None |
| [`backends`](msgbus/backends.cpp) | Binary telemetry and a gateway that publishes alarm transitions into a separate local domain | `[local\|udp]`, default `local` |
| [`topic_state`](msgbus/topic_state.cpp) | Shared fan configuration, replica updates, edit conflicts, and late joins | `[local\|device\|panel <id>]`, default `local` |

```sh
cmake --build build --target riwo.example.msgbus.simple riwo.example.msgbus.local riwo.example.msgbus.backends riwo.example.msgbus.topic_state
./build/output/examples/msgbus/simple
./build/output/examples/msgbus/local
./build/output/examples/msgbus/backends local
./build/output/examples/msgbus/backends udp
./build/output/examples/msgbus/topic_state
```

For Windows shared builds, add `<build>/output/bin` to `PATH` before running
the examples from the build tree.

The `simple` entry point registers a `domain` and a named `participant` with
`set_domain`. A subscription without an address listens to every topic in the
default domain. Publishing to `device/status` with an empty address domain
uses that default domain, and an explicit `control` domain selects the named
participant. The program prints both deliveries and calls `unset_domain`.

The `local` entry point starts a bus thread, a callback worker pool, and an
operator task. The [operator](msgbus/local/operator.cpp) sends a `fan/command`
and waits for the corresponding `fan/state` before issuing the next command.
The [fan](msgbus/local/fan.cpp) toggles and publishes its new state. The
[dashboard](msgbus/local/dashboard.cpp) and [audit](msgbus/local/audit.cpp)
run as separate subscribers on the worker pool. The dashboard displays every
state and the wildcard audit subscriber logs both topics. The run completes
after all three rounds and both observers finish.

The `backends` entry point starts the [sensor](msgbus/backends/sensor.cpp) and
[panel](msgbus/backends/panel.cpp) as concurrent coroutine tasks after the
subscriptions are ready. The sensor periodically publishes one-byte readings to
`telemetry/sensor/temperature`. Each reading schedules the
[gateway](msgbus/backends/gateway.cpp) handler, which publishes `raised` or
`cleared` to `control/alarm/state` on a threshold crossing. The panel waits for
both transitions. In `local` mode the sensor and gateway share a participant.
In `udp` mode they use separate participants on the same multicast group and
port. The control domain selects the local backend in both modes. UDP mode
requires IPv4 multicast loopback.

The `topic_state` entry point starts the bus and selects the role.
The [device](msgbus/topic_state/device.cpp) owns `fan/speed` and reports the
applied speed. Each [panel](msgbus/topic_state/panel.cpp) opens an independent
replica for the same topic. The local [operator](msgbus/topic_state/operator.cpp)
reuses those modules and starts both panels at 30%. Panel A commits 45% and
panel B receives the applied speed while retaining its 60% draft. Panel B's
first commit conflicts. It rebases the draft and commits 60%, which panel A
receives and a newly opened panel reads on its first refresh.

To see the same synchronization over UDP, start these commands in separate
terminals, starting the device first:

```sh
./build/output/examples/msgbus/topic_state device
./build/output/examples/msgbus/topic_state panel panel-a
./build/output/examples/msgbus/topic_state panel panel-b
```

Enter `set 45` in panel A and `set 60` in panel B to stage two drafts. Enter
`commit` in panel A. Panel B displays the new confirmed and applied speed while
keeping its draft. Enter `commit` in panel B to see the conflict, then enter
`rebase` and `commit` to publish 60% back to panel A. Open another panel with a
unique ID to read 60% on startup. Use `quit` to close each panel and Enter to
stop the device. The roles use in-memory stores and the default UDP multicast
settings, which require working IPv4 multicast between endpoints.

## HTTP

Requires `RIWO_BUILD_HTTP=ON`.

| Program | Demonstrates | Arguments / default |
| --- | --- | --- |
| [`protocol`](http/protocol.cpp) | Offline parser and generator | None |
| [`client_sync`](http/client_sync.cpp) | Synchronous request/reply/body | `[url]`; local server on 8080 |
| [`client_awaitable`](http/client_awaitable.cpp) | Coroutine request/reply/body | `[url]`; local server on 8080 |
| [`client_cookies`](http/client_cookies.cpp) | Cookie storage and resend | `[base-url]`; local server on 8080 |
| [`client_file`](http/client_file.cpp) | Upload and download | `<upload-file> [download-file] [base-url]` |
| [`proxy_client`](http/proxy_client.cpp) | HTTP proxy and optional Basic auth | `[target-url] [proxy-url] [user] [password]` |
| [`server`](http/server.cpp) | Routes, path arguments, cookies, errors | `[port]`; 8080 |
| [`server_aop`](http/server_aop.cpp) | Middleware and controller handler | `[port]`; 8081 |
| [`server_file`](http/server_file.cpp) | File response and upload save | `<download-file> [port] [upload-file]`; 8083 |
| [`server_session`](http/server_session.cpp) | Sessions and session cookies | `[port]`; 8082 |
| [`https_server`](http/https_server.cpp) | HTTPS server | `<certificate.pem> <private-key.pem> [port]`; 8443 |

Start a server before its client:

```sh
./build/output/examples/http/server
./build/output/examples/http/client_sync
```

File transfer uses a separate pair:

```sh
./build/output/examples/http/server_file README.md 8083 /tmp/riwo-uploaded.bin
./build/output/examples/http/client_file \
  README.md /tmp/riwo-downloaded.md http://127.0.0.1:8083
```

`https_server` is built only with OpenSSL support. `proxy_client` requires an
external proxy. Paths derived from request data must be validated by the
application; `resource_root` is not a sandbox.

## HTTP

Requires `RIWO_BUILD_HTTP=ON`. Like the stable HTTP examples, each program
focuses on one capability. The first programs show the everyday client/server
API; later programs cover streaming, files, protocol engines, and custom
transports. The same high-level API works with HTTP/1.x and, when
`RIWO_HTTP_HTTP2_SUPPORT=1`, HTTP/2.

| Program | Demonstrates | Arguments / default |
| --- | --- | --- |
| [`client_sync`](http/client_sync.cpp) | Minimal synchronous GET with explicit error-code handling | `[url]`; local server |
| [`client_awaitable`](http/client_awaitable.cpp) | Minimal coroutine GET using `use_awaitable` | `[url]`; local server |
| [`client_cookies`](http/client_cookies.cpp) | Cookie capture and resend while following a redirect | `[base-url]`; local server |
| [`server`](http/server.cpp) | Routing, path/query parameters, cookies, redirects, buffered and streaming bodies, trailers, and optional gzip | `[port] [auto\|http1\|http2]`; 8080, auto |
| [`client`](http/client.cpp) | Runtime client configuration, buffered upload, streamed download, trailers, optional decompression, and selected protocol | `[base-url] [auto\|http1\|http2]`; local server, auto |
| [`server_aop`](http/server_aop.cpp) | Route middleware, controller objects, and an explicit executor | `[port]`; 8081 |
| [`server_session`](http/server_session.cpp) | Application sessions, attributes, visit count, and session cookie | `[port]`; 8082 |
| [`client_file`](http/client_file.cpp) | File upload/download, progress, conditional GET, Range GET | `<upload-file> [download-file] [base-url] [auto\|http1\|http2]`; local server |
| [`proxy_client`](http/proxy_client.cpp) | HTTP/SOCKS5 proxy, CONNECT for TLS, and optional Basic auth | `[target-url] [proxy-url] [user] [password]` |
| [`server_file`](http/server_file.cpp) | File response, ETag and Range handling, streamed upload to disk | `<download-file> [port] [upload-file] [auto\|http1\|http2]`; 8083 |
| [`https_server`](http/https_server.cpp) | TLS acceptor with ALPN-based HTTP/1.1 or HTTP/2 selection | `<certificate.pem> <private-key.pem> [port] [auto\|http1\|http2]`; 8443 |
| [`server_acceptor`](http/server_acceptor.cpp) | User-defined acceptor injected into the high-level server | `[port]`; 8086 |
| [`transport`](http/transport.cpp) | User-defined asynchronous byte stream and connector injected into the high-level client | none; no socket is opened |
| [`protocol`](http/protocol.cpp) | Socket-free request/response loop over the public HTTP/1 and optional HTTP/2 engines | none |

Run the pair in separate terminals:

```sh
./build/output/examples/http/server 8080 auto
./build/output/examples/http/client http://127.0.0.1:8080 auto
```

The focused client examples use the same server:

```sh
./build/output/examples/http/client_sync
./build/output/examples/http/client_awaitable
./build/output/examples/http/client_cookies
```

Middleware and session behavior run as small, isolated servers:

```sh
./build/output/examples/http/server_aop 8081
./build/output/examples/http/server_session 8082
```

For cleartext HTTP/2, select it explicitly on both sides:

```sh
./build/output/examples/http/server 8080 http2
./build/output/examples/http/client http://127.0.0.1:8080 http2
```

Exercise the file-specific API in a separate pair. The server exposes the first
file for download and saves uploads to the third argument:

```sh
./build/output/examples/http/server_file README.md 8083 \
  /tmp/riwo-http-exp-uploaded.md auto
./build/output/examples/http/client_file README.md \
  /tmp/riwo-http-exp-downloaded.md http://127.0.0.1:8083 auto
```

`client_file` also performs an `If-None-Match` request and a `Range` request,
so the output demonstrates `304` and `206` handling in addition to full file
transfer. Run `transport` or `protocol` without a server. `server_acceptor`
uses a real TCP socket but replaces the server's default acceptor adapter.

The file pair serves and writes only command-line configured paths. If you
extend those routes to use request-derived filenames, normalize and constrain
the paths before opening them; `resource_root` is not a sandbox.

`http2` is accepted only when nghttp2 was detected at configure time. `auto`
uses normal scheme policy; for a plain `http://` client URL that means HTTP/1.1.
`https_server` is built only with OpenSSL support. `proxy_client` requires an
external HTTP or SOCKS5 proxy.

## WebSocket

Requires `RIWO_BUILD_WEBSOCKET=ON`, which also enables the separate
`riwo.websocket` module's dependency on `riwo.http`. These examples do
not use the stable `riwo.websocket` module.

| Program | Demonstrates | Arguments / default |
| --- | --- | --- |
| [`server`](websocket/server.cpp) | HTTP/1 Upgrade and HTTP/2 Extended CONNECT echo service | `[port] [auto\|http1\|http2]`; 8085, auto |
| [`client`](websocket/client.cpp) | Subprotocol, optional compression, text echo, clean close, selected handshake | `[endpoint] [http1\|http2]`; local server, http1 |

Run the HTTP/1.1 pair:

```sh
./build/output/examples/websocket/server 8085 auto
./build/output/examples/websocket/client ws://127.0.0.1:8085/echo http1
```

Or, when HTTP/2 support is compiled in, use Extended CONNECT:

```sh
./build/output/examples/websocket/server 8085 http2
./build/output/examples/websocket/client ws://127.0.0.1:8085/echo http2
```

WebSocket and HTTP have distinct build switches, targets, headers,
namespaces, examples, and functional test suites. WebSocket reuses only
HTTP's protocol-neutral duplex channel and HTTP transport/session layer.

## WebSocket

Requires `RIWO_BUILD_WEBSOCKET=ON`.

| Program | Demonstrates | Arguments / default |
| --- | --- | --- |
| [`protocol`](websocket/protocol.cpp) | Offline handshake and frame codecs | None |
| [`server`](websocket/server.cpp) | Owned echo server | `[port]`; 8080 at `/echo` |
| [`client`](websocket/client.cpp) | Open, message I/O, close | `[endpoint]`; local echo server |
| [`retry_open`](websocket/retry_open.cpp) | Application-controlled opening recovery | `[endpoint]`; local echo server |
| [`proxy_client`](websocket/proxy_client.cpp) | HTTP/SOCKS5 proxy | `[endpoint] [proxy-url] [user] [password]` |
| [`mixed_http_server`](websocket/mixed_http_server.cpp) | HTTP route plus Upgrade | `[port]`; 8080 at `/mixed` |
| [`mixed_http_client`](websocket/mixed_http_client.cpp) | HTTP request followed by Upgrade | `[http-url] [websocket-url]` |
| [`wss_server`](websocket/wss_server.cpp) | TLS echo server | `<certificate.pem> <private-key.pem> [port]`; 8443 |
| [`wss_client`](websocket/wss_client.cpp) | TLS client and trust setup | `[endpoint] [ca-certificate.pem]` |

Run either local pair with the server first:

```sh
./build/output/examples/websocket/server
./build/output/examples/websocket/client

./build/output/examples/websocket/mixed_http_server
./build/output/examples/websocket/mixed_http_client
```

The basic and mixed servers both default to port 8080, so do not run them
together without changing a port. `retry_open` is intentionally long-running.
Proxy examples require an external proxy. WSS programs are built only with
OpenSSL support.

## Toolkit

Requires `RIWO_BUILD_TOOLKIT=ON`.

| Program | Demonstrates | Arguments / side effects |
| --- | --- | --- |
| [`logger`](toolkit/logger.cpp) | Default and named loggers | Optional directory; otherwise writes `./logs` |
| [`structured_logger`](toolkit/structured_logger.cpp) | JSON Lines and request fields carried into a posted handler | JSON Lines on stdout, with rotating files when a directory is supplied |
| [`signal_slot`](toolkit/signal_slot.cpp) | Function and lambda slots | None |
| [`observer`](toolkit/observer.cpp) | ID-addressed callback lifecycle | None |
| [`modules`](toolkit/modules) | Dependency-ordered startup, reverse-order shutdown, and a standalone log flush | `--fail-api` triggers startup rollback and exits with status 1 |
| [`args_parser`](toolkit/args_parser.cpp) | Embedded parsing, subcommand-specific help, and literal arguments after `--` | Global `-o/--output` and `-v/--verbose`, plus `convert --format` |
| [`ini`](toolkit/ini.cpp) | Load, update, and save INI | Optional path, defaults to `riwo-example.ini` |
| [`config`](toolkit/config.cpp) | Typed validation and source tracking across defaults, INI, environment, and CLI | Requires `RIWO_BUILD_SYSTEM=ON`. Accepts `--file`, `--host`, `--port`, and `--verbose` |

Pass an explicit directory to keep logs outside the source tree.

```sh
./build/output/examples/toolkit/logger /tmp/riwo-example-logs
./build/output/examples/toolkit/structured_logger /tmp/riwo-structured-logs
./build/output/examples/toolkit/modules
./build/output/examples/toolkit/modules --fail-api
./build/output/examples/toolkit/args_parser -v convert --format json -- --input.json
./build/output/examples/toolkit/args_parser convert --help
```

The [sample INI](toolkit/config.ini) sets `server/port` to `8081`. The following
runs show the INI value, then the environment override `8082`, then the command
line override `9000`. Each setting is printed with its source, and the final
command reports an out-of-range port.

```sh
./build/output/examples/toolkit/config --file examples/toolkit/config.ini
RIWO_EXAMPLE_PORT=8082 ./build/output/examples/toolkit/config --file examples/toolkit/config.ini
RIWO_EXAMPLE_PORT=8082 ./build/output/examples/toolkit/config --file examples/toolkit/config.ini --port 9000
./build/output/examples/toolkit/config --port 70000
```
