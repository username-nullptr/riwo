本示例运行 WebSocket echo 示例对中的服务端。服务端在 `/echo` 接受连接，要求协商 `riwo.echo.v1` 子协议，并回显文本帧和二进制帧。

## 示例功能 <a name="what-it-does"></a>

CMake target `riwo.example.websocket.server` 由 `examples/websocket/server.cpp` 构建，并链接 `riwo.websocket`。服务绑定 IPv4 回环地址，注册异步连接处理器，并将服务端错误写入标准错误。默认端口为 `8085`，默认 HTTP 协议策略为 `auto`。

Upgrade 选项要求使用 `riwo.echo.v1` 子协议。处理器会持续读取消息，直到对端关闭连接，并使用原来的文本或二进制类型写回每条消息：

<!-- snippet:websocket.server.subprotocol -->
[`examples/websocket/server.cpp`](../../../../examples/websocket/server.cpp)
<!-- /snippet -->

<!-- snippet:websocket.server.echo-handler -->
[`examples/websocket/server.cpp`](../../../../examples/websocket/server.cpp)
<!-- /snippet -->

## 构建和运行 <a name="build-and-run"></a>

[WebSocket](../modules/websocket-index.md) 依赖 [HTTP](../modules/http-index.md)、[Crypto](../modules/crypto-index.md) 和 [System](../modules/system-index.md)。下面配置明文 HTTP/1.1，并关闭可选的 HTTP/2、TLS 和压缩依赖：

```sh
cmake -S . -B build-websocket-server -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_BUILD_WEBSOCKET=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF -DRIWO_WEBSOCKET_ZLIB_SUPPORT=OFF
cmake --build build-websocket-server --config Release --target riwo.example.websocket.server --parallel
./build-websocket-server/output/examples/websocket/server 8085 http1
```

参数为 `[port] [auto|http1|http2]`。上述配置下请使用 `auto` 或 `http1`。只有在使用兼容的 nghttp2 包启用 HTTP/2 支持后，才能使用 `http2`。Windows 上使用 Visual Studio 时，在构建命令中加入 `--config Release`，然后运行 `build-websocket-server\output\examples\websocket\Release\server.exe 8085 http1`。共享库构建需将对应的 `output\bin\Release` 目录加入 `PATH`。

服务端会输出类似 `WebSocket echo server: ws://127.0.0.1:8085/echo (protocol policy: http1)` 的监听信息，并持续运行直到中断。在另一个终端运行[客户端示例](echo-example.md)可测试回显处理器。

## 控制流程 <a name="control-flow"></a>

1. 程序解析可选端口和协议要求，然后创建 IPv4 TCP acceptor 和 WebSocket 服务。
2. 程序为 `/echo` 注册 Upgrade 选项，并要求协商 `riwo.echo.v1`。未提供该子协议的连接会在协商阶段被拒绝。
3. 协程持续读取帧。文本帧通过 `write_text()` 写回，二进制帧通过 `write_binary()` 写回。读取错误会结束处理器。
4. 默认路由会用 policy-violation 关闭帧关闭未知 WebSocket 路径。服务开始监听后运行 I/O context。

配套客户端会发送 `hello from websocket`，并收到相同文本。客户端正常关闭流后，服务端的读取循环结束。HTTP/2 Extended CONNECT 需要使用启用了 HTTP/2 支持的构建。本示例使用普通 TCP acceptor，因此 `ws://` 端点不提供 TLS。

## 相关页面 <a name="related"></a>

- [WebSocket echo 示例](echo-example.md) 构建客户端并运行完整的 echo 往返。
- [WebSocket 模块](../modules/websocket-index.md) 介绍 WebSocket 配置和 HTTP 依赖。
- [按模块浏览示例](../examples/catalog.md) 索引所有示例 target。
