本教程构建 WebSocket echo 示例中的服务端和客户端。客户端执行 HTTP/1.1 Upgrade，协商 `riwo.echo.v1` 子协议，发送一条文本消息，并正常关闭连接。

## 开始之前 {#before-you-start}

使用 Riwo 支持的 C++20 编译器和 CMake 3.23 或更新版本，从仓库根目录开始操作。[WebSocket]({{page:module.websocket}}) 依赖 [HTTP]({{page:module.http}})，后者又依赖 [Crypto]({{page:module.crypto}}) 和 [System]({{page:module.system}})。

下面的命令选择明文 HTTP/1.1，并关闭可选压缩。`RIWO_HTTP2_SUPPORT=OFF` 可避免 nghttp2。`RIWO_OPENSSL_SUPPORT=OFF` 让本教程使用 `ws://`。单独启用 OpenSSL 不会把示例服务端变成 TLS 监听器。`RIWO_WEBSOCKET_ZLIB_SUPPORT=OFF` 可避免 zlib。启用此选项，或者启用 [HTTP]({{page:module.http}}) zlib 后让 [WebSocket]({{page:module.websocket}}) 继承该设置，才能启用 WebSocket 压缩。

## 操作步骤 {#steps}

### 1. 配置 WebSocket 示例 {#configure-build}

使用新的构建目录，避免之前缓存的 [HTTP]({{page:module.http}}) 和 [WebSocket]({{page:module.websocket}}) 选项影响本次运行。

```sh
cmake -S . -B build-websocket -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_BUILD_WEBSOCKET=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF -DRIWO_WEBSOCKET_ZLIB_SUPPORT=OFF
```

### 2. 构建 echo 程序对 {#build-examples}

构建 `examples/CMakeLists.txt` 提供的两个目标。

```sh
cmake --build build-websocket --config Release --target riwo.example.websocket.server riwo.example.websocket.client --parallel
```

### 3. 启动 echo 服务端 {#start-server}

在仓库根目录打开终端，并让服务端监听 8085 端口。传入 `http1` 会选择 HTTP/1.1 Upgrade 握手。

```sh
./build-websocket/output/examples/websocket/server 8085 http1
```

在 Windows 上使用 `.exe` 文件名。Visual Studio 等多配置生成器会在输出路径中加入 `Release` 配置目录，单配置生成器则不包含该目录。构建共享库时，还要把共享库目录加入 `PATH`。

```powershell
$env:PATH = ".\build-websocket\output\bin\Release;.\build-websocket\output\bin;$env:PATH"
.\build-websocket\output\examples\websocket\Release\server.exe 8085 http1
```

保持此终端运行。服务端只接受 `/echo`，并要求 `riwo.echo.v1` 子协议。

### 4. 连接并交换消息 {#run-client}

在第二个终端中，将端点和相同的 `http1` 策略传给客户端。

```sh
./build-websocket/output/examples/websocket/client ws://127.0.0.1:8085/echo http1
```

使用 Visual Studio 构建 Release 版本时，可在 PowerShell 中从对应配置目录运行客户端。

```powershell
.\build-websocket\output\examples\websocket\Release\client.exe ws://127.0.0.1:8085/echo http1
```

客户端请求 `riwo.echo.v1`，写入 `hello from websocket`，读取一条文本帧，然后发送正常关闭帧。

### 协商子协议 {#negotiate-subprotocol}

服务端在接受 `/echo` 连接前要求客户端协商指定的子协议。[upgrade_options]({{api:riwo.websocket.upgrade-options}}) 指定必须协商的子协议。

{{snippet:websocket.server.subprotocol}}

### 读取并回显消息 {#echo-messages}

连接处理器从 [accept_result]({{api:riwo.websocket.accept-result}}) 取得[消息流]({{api:riwo.websocket.stream}})，并持续读取消息直到流报告错误。它会使用对应的帧类型回写文本或二进制消息。

{{snippet:websocket.server.echo-handler}}

### 发送文本消息 {#send-message}

客户端在 [connect_request]({{api:riwo.websocket.connect-request}}) 中指定相同的子协议，调用 [open()]({{api:riwo.websocket.client.open}}) 打开连接，写入一条文本帧并读取服务端响应。以下代码摘自 `examples/websocket/client.cpp`。

{{snippet:websocket.client.text-roundtrip}}

## 验证结果 {#verify}

服务端会输出类似 `WebSocket echo server: ws://127.0.0.1:8085/echo (protocol policy: http1)` 的监听消息。客户端会输出 `Connected with HTTP/1.1 Upgrade`、`Subprotocol: riwo.echo.v1`、`Echo: hello from websocket` 和 `Clean close: true`。可查看[WebSocket 服务端]({{repo:examples/websocket/server.cpp}})和[WebSocket 客户端]({{repo:examples/websocket/client.cpp}})的可运行源码。

如果构建启用了 HTTP/2，可以让同一对程序使用 Extended CONNECT。请使用兼容的 nghttp2 包并以 `RIWO_HTTP2_SUPPORT=ON` 重新配置，再向两个程序都传入 `http2`。

```sh
./build-websocket/output/examples/websocket/server 8085 http2
./build-websocket/output/examples/websocket/client ws://127.0.0.1:8085/echo http2
```

未启用 OpenSSL 时，此 HTTP/2 模式是明文 prior knowledge。`wss://` 端点需要支持 TLS 的传输和证书策略。上面的示例服务端绑定的是普通 TCP acceptor，因此启用 `RIWO_OPENSSL_SUPPORT=ON` 是 TLS 集成的构建前提，但单独启用它并不能完成 WSS 配置。

## 排查问题 {#troubleshooting}

- 如果 CMake 拒绝启用 [WebSocket]({{page:module.websocket}})，请确认 `RIWO_BUILD_HTTP=ON`、`RIWO_BUILD_CRYPTO=ON` 和 `RIWO_BUILD_SYSTEM=ON`。没有 [HTTP]({{page:module.http}}) 就不能启用 WebSocket。
- 如果找不到目标，请在配置时加入 `RIWO_BUILD_EXAMPLES=ON`。目标名是 `riwo.example.websocket.server` 和 `riwo.example.websocket.client`。
- 如果客户端无法连接，请先启动服务端，并确认两个命令使用 8085 端口和 `/echo` 路径。端口被占用时，给两个程序传入同一个空闲端口。
- 如果客户端报告子协议或握手错误，请严格使用示例中的端点和 `http1` 策略。服务端要求 `riwo.echo.v1`，示例客户端会自动发送该子协议。
- 如果本地连接经过代理，请将 `127.0.0.1` 加入 `NO_PROXY` 或 `no_proxy`。
- 如果 Windows 无法加载 Riwo DLL，请将 `build-websocket/output/bin` 或对应配置目录加入 `PATH` 的开头。
- 只有当 `RIWO_HTTP2_SUPPORT` 最终启用时，`http2` 策略才会编译。`RIWO_HTTP2_SUPPORT=ON` 需要兼容的 nghttp2 包。`AUTO` 只有在检测到该包时才会启用 HTTP/2，使用 `http2` 前请检查 CMake 配置输出。
- 压缩需要 zlib。设置 `RIWO_WEBSOCKET_ZLIB_SUPPORT=ON` 可启用逐消息压缩，也可以启用 `RIWO_HTTP_ZLIB_SUPPORT` 并让 WebSocket 继承它。本教程的无额外依赖命令会关闭这两个选项。

## 相关页面 {#related}

- {{page:module.websocket}} 介绍 WebSocket 握手、压缩和 HTTP 依赖。
- {{page:module.http}} 介绍 WebSocket 共用的 HTTP/2、TLS 和传输选项。
- {{page:cmake.options}} 列出本教程使用的 CMake 选项。
