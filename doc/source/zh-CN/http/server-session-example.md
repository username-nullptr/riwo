本示例通过 HTTP session，在携带相同 session Cookie 的多次请求间保留访问计数。

## 示例功能 {#what-it-does}

target `riwo.example.http.server_session` 构建自 `examples/http/server_session.cpp`，并链接 `riwo.http`。`GET /session` 处理器获取请求的 session，递增 `visits` 属性，并设置 `example` 属性。响应中包含 session ID 和访问次数。浏览器或支持 Cookie 的客户端会在下一次请求中发送相同的 session Cookie。

{{snippet:http.server-session.visit-counter}}

## 构建和运行 {#build-and-run}

[HTTP]({{page:module.http}}) 依赖 [Crypto]({{page:module.crypto}}) 和 [System]({{page:module.system}})。配置时关闭可选的 HTTP/2、TLS 和压缩，构建 target，并在 `8082` 端口启动服务端。

```sh
cmake -S . -B build-http-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-example --config Release --target riwo.example.http.server_session --parallel
./build-http-example/output/examples/http/server_session 8082
```

使用 Visual Studio 时，将命令中的程序路径替换为 `build-http-example/output/examples/http/Release/server_session.exe`，参数保持一致。使用共享库时，将 `build-http-example/output/bin/Release` 加入 `PATH`。

第一个可选参数是端口，默认值为 `8082`。使用 curl 的 Cookie jar 保存服务端发出的 Cookie，并观察计数递增。

```sh
curl -c cookies.txt -b cookies.txt http://127.0.0.1:8082/session
curl -c cookies.txt -b cookies.txt http://127.0.0.1:8082/session
```

## 控制流程 {#control-flow}

1. 服务端绑定 IPv4 地址，并注册 `GET /session`。
2. 请求处理器调用 `exchange.session()`，读取 `visits` 属性或从零开始，递增后存储两个 session 属性。
3. 响应输出 session ID 和递增后的访问次数。使用相同 Cookie 的请求会获取同一个 session 状态。

服务端会输出 `Listening on http://127.0.0.1:8082/session`。每次响应会包含自动生成的 session 标识。客户端复用 Cookie jar 时，首次显示 `Visits: 1`，随后显示 `Visits: 2`。相关 API 包括 `server_exchange::session()` 和 session 属性访问器，见 {{page:module.http}}。

## 相关页面 {#related}

- {{page:examples.catalog}}列出 HTTP 示例和 target 名称。
- {{page:module.http}}介绍 HTTP 服务端和 session 功能。
- {{page:http.first-client}}介绍本地 HTTP 请求和响应。
