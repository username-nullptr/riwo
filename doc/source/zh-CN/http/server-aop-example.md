本示例通过路由中间件和 controller 对象，演示横切请求处理与端点行为如何组合到服务端。

## 示例功能 <a name="what-it-does"></a>

target `riwo.example.http.server_aop` 由 `examples/http/server_aop.cpp` 构建，并链接 `riwo.http`。`/hello` 路由使用 `request_log`，其 `before()` 和 `after()` 钩子会输出请求 target。`/controller` 路由委托给 `greeting_controller` 对象，由对象发送文本响应。

<!-- snippet:http.server-aop.middleware -->
[`examples/http/server_aop.cpp`](../../../../examples/http/server_aop.cpp)
<!-- /snippet -->

## 构建和运行 <a name="build-and-run"></a>

[HTTP](../modules/http-index.md) 依赖 [Crypto](../modules/crypto-index.md) 和 [System](../modules/system-index.md) 模块。配置示例时关闭可选的 HTTP/2、TLS 和压缩支持，然后在 `8081` 端口启动服务端。

```sh
cmake -S . -B build-http-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-example --config Release --target riwo.example.http.server_aop --parallel
./build-http-example/output/examples/http/server_aop 8081
```

使用 Visual Studio 时，将命令中的程序路径替换为 `build-http-example/output/examples/http/Release/server_aop.exe`，参数保持一致。使用共享库时，将 `build-http-example/output/bin/Release` 加入 `PATH`。

第一个可选参数用于覆盖监听端口。在另一个终端分别测试两个处理器。

```sh
curl http://127.0.0.1:8081/hello
curl http://127.0.0.1:8081/controller
```

## 控制流程 <a name="control-flow"></a>

1. 服务端为 `/hello` 注册中间件实例，为 `/controller` 注册 controller 实例。
2. 请求 `/hello` 时，中间件先输出 `before: /hello`，路由发送 `Hello through middleware`，随后中间件输出 `after: /hello`。
3. 请求 `/controller` 时，Riwo 调用 `greeting_controller::service()`，该方法发送 `Hello from a controller`。

进程启动时会输出 `Listening on http://127.0.0.1:8081`。两个中间件钩子都返回 `false`，因此路由处理会继续。可扩展点包括 `riwo::http::middleware`、`riwo::http::controller` 和 `server::on_request`，见 [HTTP 模块](../modules/http-index.md)。

## 相关页面 <a name="related"></a>

- [按模块浏览示例](../examples/catalog.md)列出所有 HTTP 示例 target。
- [HTTP 模块](../modules/http-index.md)介绍 HTTP 服务端 API 和模块依赖。
- [构建第一个 HTTP 客户端](first-client.md)演示客户端向 Riwo 服务端发送请求。
