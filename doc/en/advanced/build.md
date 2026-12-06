# Build profiles and dependency providers

[Advanced guide](README.md) · [简体中文](../../zh_CN/advanced/build.md)

## Select modules and capabilities

The [module table](../architecture.md) lists the exported targets. Keep System and Crypto enabled for HTTP and explicitly enable HTTP when selecting WebSocket. HTTP, WebSocket, Msgbus, and Toolkit are opt-in. `RIWO_BUILD_EXAMPLES` adds programs for every enabled module and `BUILD_TESTING` controls the test tree.

~~~sh
cmake -S . -B build-all -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_HTTP=ON -DRIWO_BUILD_WEBSOCKET=ON -DRIWO_BUILD_MSGBUS=ON -DRIWO_BUILD_TOOLKIT=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-all --config Release --parallel
~~~

| Setting | Effect and requirements |
| --- | --- |
| `RIWO_HTTP2_SUPPORT=AUTO` | Enables HTTP/2 when nghttp2 passes the capability probe. `ON` requires it and fails configuration without it. `OFF` skips discovery. The compiled feature macro is `RIWO_HTTP_HTTP2_SUPPORT`. |
| `RIWO_OPENSSL_SUPPORT=ON` | Adds HTTPS, WSS, and HTTP/2 ALPN. Set `RIWO_OPENSSL_INSTALL_PREFIX` to select an installation. HTTP/2 prior knowledge over plain TCP can work with OpenSSL disabled. |
| `RIWO_HTTP_ZLIB_SUPPORT=ON` | Adds HTTP gzip and also enables WebSocket compression when WebSocket is built. |
| `RIWO_WEBSOCKET_ZLIB_SUPPORT=ON` | Adds WebSocket permessage-deflate independently. Either compression switch requires zlib. Use `RIWO_ZLIB_INSTALL_PREFIX` to select it. |
| `RIWO_IO_URING_SUPPORT=ON` | Requires Linux and liburing. Regular-file I/O uses io_uring while sockets and the event loop retain epoll. Check whether the runtime permits io_uring when selecting a file backend. |
| `RIWO_BUILD_STATIC=ON` | Builds static libraries. Shared is the normal default. On Windows, MinGW without a shared C++ runtime defaults to static and rejects explicit shared builds. |

## Choose providers

- Set `RIWO_ASIO_PROVIDER` to `BUNDLED` (default), `EXTERNAL`, or `BOOST`. Use `RIWO_ASIO_INSTALL_PREFIX` or `RIWO_BOOST_INSTALL_PREFIX` for non-default searches. External standalone Asio must pass the completion-token API probe.
- Toolkit uses bundled spdlog by default. Use `RIWO_USE_BUNDLED_SPDLOG=OFF` and, if needed, `RIWO_SPDLOG_INSTALL_PREFIX` for an external provider.
- nghttp2 is looked up through its CMake package, pkg-config, then direct header/library lookup. Keep the dependencies available to installed consumers where required by the exported link interface. Select libraries built for the same compiler ABI and architecture.
- `RIWO_USE_LIBCXX` and `RIWO_USE_LLD` apply to Clang, `RIWO_ENABLE_LTO` to GCC. `RIWO_HEAVY_COMPILE_JOBS` limits heavy example/test compilation. Its defaults are 8 for Clang, 6 for GCC, and 0 (disabled) otherwise. `RIWO_LOW_MEMORY_DEBUG_INFO` selects `-g1` for GCC Debug builds.
- `RIWO_STRICT_WARNINGS` and `RIWO_WARNINGS_AS_ERRORS` default to ON for first-party targets. For compiler diagnostics, setting `RIWO_WARNINGS_AS_ERRORS=OFF` retains warnings without stopping on them.

## Install and diagnose

The build tree uses `output/bin` for runtime/shared files, `output/lib` for archives, `output/examples/<module>` for examples, and `output/config_include` for generated headers. Multi-config generators add the configuration name to library and executable directories. On Windows, make the matching shared-library directory available to the executable.

Use `cmake --install build-all --config Release --prefix <prefix>`. The consumer calls `find_package(Riwo 2.0 CONFIG REQUIRED COMPONENTS http websocket)` and links `Riwo::http` and `Riwo::websocket`. Set `CMAKE_PREFIX_PATH` if CMake cannot find that prefix. `RIWO_INSTALL_CMAKEDIR` controls the package file location. A missing component usually means it was disabled when the selected installation was built. A missing dependency or unresolved symbol calls for checking the active prefix, provider, ABI, and static/shared configuration.

| Symptom | Verify |
| --- | --- |
| An optional module is missing | Check the CMake cache in the specific build directory and the install prefix that the consumer actually resolved. Request the desired components when loading the package. |
| HTTP/2 configured as AUTO but unavailable in code | Read the configure probe result and inspect `RIWO_HTTP_HTTP2_SUPPORT` for the chosen target. When the build requires HTTP/2, use `RIWO_HTTP2_SUPPORT=ON` to require a successful probe. |
| An installed consumer reports a provider or link error | Use headers and targets from one installation. Check the provider, compiler ABI, and matching static or shared dependency packages. |
| An executable starts with a missing DLL error on Windows | Include the matching library and dependency runtime directories in the DLL search path. Match the configuration of the libraries and executable. |

[Build internals](../detail/architecture.md) · [Test profiles](../../../test/README.md)
