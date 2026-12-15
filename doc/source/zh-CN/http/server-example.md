本示例启动一个小型 HTTP 服务端，包含问候、请求消息体回显、Cookie 和流式响应路由。

## 示例功能 <a name="what-it-does"></a>

服务端默认绑定 IPv4 回环地址的 `8080` 端口，并注册 `GET /hello/{name}`、`POST /echo`、`GET /login`、`GET /whoami` 和 `GET /stream`。问候路由读取路径参数和重复的 `tag` 查询参数。回显路由以状态码 201 返回请求消息体。流式路由写入三个数据块，最后发送 `X-Chunk-Count` trailer。

可运行源码位于 [`examples/http/server.cpp`](../../../../examples/http/server.cpp)。下面的路由片段直接从该源码提取。

<!-- snippet:http.server.hello-route -->
[`examples/http/server.cpp`](../../../../examples/http/server.cpp)
<!-- /snippet -->

## 构建和运行 <a name="build-and-run"></a>

CMake target 为 `riwo.example.http.server`，链接 `riwo.http`。[HTTP](../modules/http-index.md) 依赖 [Crypto](../modules/crypto-index.md) 和 [System](../modules/system-index.md) 模块。下面的配置使用 HTTP/1.1，并关闭 HTTP/2、TLS 和压缩。请在仓库根目录使用 CMake 3.23 或更高版本及受支持的 C++20 编译器运行命令。

```sh
cmake -S . -B build-http-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-example --config Release --target riwo.example.http.server --parallel
./build-http-example/output/examples/http/server 8080 http1
```

在 Windows 上使用 Visual Studio 时，运行 `build-http-example\output\examples\http\Release\server.exe 8080 http1`。使用共享库时，请将构建目录中的 `output\bin\Release` 加入 `PATH`。第一个可选参数是端口，第二个是协议策略。程序接受 `auto`、`http1`，以及启用 HTTP/2 支持时的 `http2`。

## 控制流程 <a name="control-flow"></a>

1. 程序解析端口和协议策略，创建 `server_config`，然后绑定 IPv4 地址。
2. 路由表根据 HTTP 方法和路径匹配请求，每个协程通过 `server_exchange` 读取请求数据并发送响应。
3. 服务端开始监听，并通过 `riwo::exec()` 进入 Riwo 全局事件循环。

启动时会输出 `Listening on http://127.0.0.1:8080 (http1)`。运行 `curl "http://127.0.0.1:8080/hello/Riwo?tag=one&tag=two"` 会收到 `Hello, Riwo! (2 tags)`。向 `/echo` 发送 POST 会以状态码 201 返回请求消息体。GET `/stream` 会返回 `first`、`second`、`third` 三行以及 `X-Chunk-Count: 3` trailer。

路由注册和请求交换 API 见 [HTTP 模块](../modules/http-index.md)，本地客户端和服务端的交互流程见 [构建第一个 HTTP 客户端](first-client.md)。

## 相关页面 <a name="related"></a>

- [按模块浏览示例](../examples/catalog.md)列出所有 HTTP 示例及其构建 target。
- [HTTP 模块](../modules/http-index.md)说明 HTTP 模块选项和协议支持。
- [构建第一个 HTTP 客户端](first-client.md)手把手演示本地客户端与服务端请求。
