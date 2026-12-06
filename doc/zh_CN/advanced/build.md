# 构建配置与依赖来源

[进阶手册](README.md) · [English](../../en/advanced/build.md)

## 选择模块和能力

[模块表](../architecture.md)列出导出目标。HTTP 需要启用 System 和 Crypto，WebSocket 需要显式启用 HTTP。HTTP、WebSocket、Msgbus、Toolkit 默认关闭。`RIWO_BUILD_EXAMPLES` 添加启用模块的示例，`BUILD_TESTING` 控制测试目录。

~~~sh
cmake -S . -B build-all -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_HTTP=ON -DRIWO_BUILD_WEBSOCKET=ON -DRIWO_BUILD_MSGBUS=ON -DRIWO_BUILD_TOOLKIT=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-all --config Release --parallel
~~~

| 配置项 | 行为与要求 |
| --- | --- |
| `RIWO_HTTP2_SUPPORT=AUTO` | nghttp2 通过能力探测时启用 HTTP/2。`ON` 强制要求探测成功，`OFF` 跳过查找。编译期能力宏为 `RIWO_HTTP_HTTP2_SUPPORT`。 |
| `RIWO_OPENSSL_SUPPORT=ON` | 提供 HTTPS、WSS 和 HTTP/2 ALPN。用 `RIWO_OPENSSL_INSTALL_PREFIX` 指定安装前缀。关闭 OpenSSL 后仍可通过明文 TCP 的 prior knowledge 使用 HTTP/2。 |
| `RIWO_HTTP_ZLIB_SUPPORT=ON` | 启用 HTTP gzip，同时为已构建的 WebSocket 启用压缩。 |
| `RIWO_WEBSOCKET_ZLIB_SUPPORT=ON` | 独立开启 WebSocket permessage-deflate。两项压缩配置均依赖 zlib，可用 `RIWO_ZLIB_INSTALL_PREFIX` 指定前缀。 |
| `RIWO_IO_URING_SUPPORT=ON` | 需要 Linux 和 liburing。普通文件使用 io_uring，套接字和事件循环继续用 epoll。选择文件后端时确认运行环境允许使用 io_uring。 |
| `RIWO_BUILD_STATIC=ON` | 构建静态库。通常默认构建共享库。Windows 上的 MinGW 缺少共享 C++ 运行库时默认静态，并拒绝显式共享构建。 |

## 选择依赖来源

- `RIWO_ASIO_PROVIDER` 可选 `BUNDLED`（默认）、`EXTERNAL` 或 `BOOST`。用 `RIWO_ASIO_INSTALL_PREFIX` 或 `RIWO_BOOST_INSTALL_PREFIX` 指定查找路径。外部 standalone Asio 要通过完成 token API 探测。
- Toolkit 默认使用随库 spdlog。用 `RIWO_USE_BUNDLED_SPDLOG=OFF` 使用外部版本，必要时设置 `RIWO_SPDLOG_INSTALL_PREFIX`。
- nghttp2 依次通过 CMake 包、pkg-config、头文件和库文件查找。导出链接接口需要依赖时，使用安装包的项目也须能找到它们。依赖的编译器 ABI 和架构应与 Riwo 一致。
- `RIWO_USE_LIBCXX`、`RIWO_USE_LLD` 用于 Clang，`RIWO_ENABLE_LTO` 用于 GCC。`RIWO_HEAVY_COMPILE_JOBS` 限制重型示例和测试的编译并发，Clang 默认 8、GCC 默认 6，其他编译器默认 0（关闭）。`RIWO_LOW_MEMORY_DEBUG_INFO` 使 GCC Debug 构建使用 `-g1`。
- `RIWO_STRICT_WARNINGS` 和 `RIWO_WARNINGS_AS_ERRORS` 对第一方目标默认开启。排查编译器诊断时，可设 `RIWO_WARNINGS_AS_ERRORS=OFF`，让编译保留警告并继续。

## 安装和排查

构建目录下的 `output/bin` 存放运行时文件和共享库，`output/lib` 存放归档库，`output/examples/<module>` 存放示例，`output/config_include` 存放生成的头文件。多配置生成器在库和可执行文件目录下增加配置名称。Windows 运行共享构建时，将对应的 DLL 目录加入搜索路径。

执行 `cmake --install build-all --config Release --prefix <prefix>`。消费项目调用 `find_package(Riwo 2.0 CONFIG REQUIRED COMPONENTS http websocket)`，再链接 `Riwo::http` 和 `Riwo::websocket`。CMake 找不到安装前缀时设置 `CMAKE_PREFIX_PATH`。`RIWO_INSTALL_CMAKEDIR` 控制包配置文件的安装位置。组件缺失时检查所选安装包是否启用了对应模块。依赖缺失或符号未解析时，检查前缀、依赖来源、ABI 和静态或共享构建配置。

| 现象 | 检查方式 |
| --- | --- |
| 可选模块缺失 | 核对所用构建目录的 CMake 缓存和消费项目实际发现的前缀，并在加载包时请求所需组件。 |
| HTTP/2 配置为 AUTO，但代码无法使用 | 查看配置期探测结果及目标的 `RIWO_HTTP_HTTP2_SUPPORT`。构建必须支持 HTTP/2 时，用 `RIWO_HTTP2_SUPPORT=ON` 强制要求探测通过。 |
| 消费安装包时报依赖来源或链接错误 | 使用同一次安装的目标及头文件。检查依赖来源、编译器 ABI 以及匹配的静态或共享依赖。 |
| Windows 启动报告缺少 DLL | 将匹配的库和依赖运行时目录加入 DLL 搜索路径，核对库与可执行文件所属的配置。 |

[构建内部实现](../detail/architecture.md) · [测试配置](../../../test/README.md)
