本示例构建 WebSocket echo 服务端和客户端。客户端协商必需的子协议，发送一条文本消息，读取回显帧，然后正常关闭连接。

## 示例功能 <a name="what-it-does"></a>

服务端在 `/echo` 接受 WebSocket 连接，并要求使用 `riwo.echo.v1` 子协议。连接处理器会持续读取帧，直到流关闭，并使用对应帧类型回显文本或二进制消息。客户端连接 `ws://127.0.0.1:8085/echo`，请求该子协议，发送 `hello from websocket`，读取响应，然后发送正常关闭帧。

可运行源码位于 [`examples/websocket/server.cpp`](../../../../examples/websocket/server.cpp) 和 [`examples/websocket/client.cpp`](../../../../examples/websocket/client.cpp)。下面的代码片段展示子协议协商、服务端 echo 处理器和客户端消息交换。

<!-- snippet:websocket.server.subprotocol -->
[`examples/websocket/server.cpp`](../../../../examples/websocket/server.cpp)
<!-- /snippet -->

<!-- snippet:websocket.server.echo-handler -->
[`examples/websocket/server.cpp`](../../../../examples/websocket/server.cpp)
<!-- /snippet -->

<!-- snippet:websocket.client.text-roundtrip -->
[`examples/websocket/client.cpp`](../../../../examples/websocket/client.cpp)
<!-- /snippet -->

## 构建和运行 <a name="build-and-run"></a>

[WebSocket](../modules/websocket-index.md) 依赖 [HTTP](../modules/http-index.md)、[Crypto](../modules/crypto-index.md) 和 [System](../modules/system-index.md)。下面的命令配置明文 HTTP/1.1 构建，并关闭 HTTP/2、TLS 和压缩。请在仓库根目录运行命令，使用 CMake 3.23 或更高版本及受支持的 C++20 编译器。

使用新的构建目录进行配置，并构建服务端和客户端目标：

```sh
cmake -S . -B build-websocket-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_BUILD_WEBSOCKET=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF -DRIWO_WEBSOCKET_ZLIB_SUPPORT=OFF
cmake --build build-websocket-example --config Release --target riwo.example.websocket.server riwo.example.websocket.client --parallel
```

打开一个终端，让服务端监听 8085 端口：

```sh
./build-websocket-example/output/examples/websocket/server 8085 http1
```

在 Windows 上使用 Visual Studio 多配置构建时，路径中要包含 `Release` 目录。运行共享库构建时，将输出目录加入 `PATH`：

```powershell
$env:PATH = ".\build-websocket-example\output\bin\Release;.\build-websocket-example\output\bin;$env:PATH"
.\build-websocket-example\output\examples\websocket\Release\server.exe 8085 http1
```

在第二个终端连接客户端和 echo 路由：

```sh
./build-websocket-example/output/examples/websocket/client ws://127.0.0.1:8085/echo http1
```

Visual Studio Release 构建在 Windows 上使用的命令如下：

```powershell
.\build-websocket-example\output\examples\websocket\Release\client.exe ws://127.0.0.1:8085/echo http1
```

单配置生成器会省略 `Release` 目录。服务端接受可选端口和协议策略参数。客户端接受可选端点；传入端点时，还需要传入 `http1` 或 `http2` 策略。

## 控制流程 <a name="control-flow"></a>

1. 服务端创建 HTTP acceptor 和 WebSocket service，绑定所选端口，并将 `/echo` 注册为连接路由。
2. Upgrade 选项声明支持 `riwo.echo.v1`，并要求客户端协商该子协议。没有协商该子协议的客户端无法使用此 echo 路由。
3. 握手完成后，服务端通过 awaitable 操作读取消息。读取报告错误时退出循环，并使用相同消息类型写回收到的文本或二进制负载。
4. 客户端选择端点和 HTTP 协议策略，发送请求的子协议，写入一条文本帧，再从流中读取一帧。
5. 客户端输出协商的协议、子协议和回显消息体，然后发送正常关闭帧，并报告关闭是否干净完成。

执行上述命令后，输出类似：

```text
Connected with HTTP/1.1 Upgrade
Subprotocol: riwo.echo.v1
Echo: hello from websocket
Clean close: true
```

只有构建通过兼容 nghttp2 包启用了 HTTP/2 时，才能使用 `http2`。`wss://` 还需要支持 TLS 的 acceptor 和证书策略。单独启用 OpenSSL 不会为示例服务端的普通 TCP acceptor 配置 TLS。协议与可选依赖的详细说明见 [WebSocket 教程](echo.md)。
