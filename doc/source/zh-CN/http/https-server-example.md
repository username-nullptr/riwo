本可选示例通过 TLS 提供一个路由，并在可用时允许 HTTP 协议策略选择 HTTP/1.1 或 HTTP/2。

## 示例功能 <a name="what-it-does"></a>

target 为 `riwo.example.http.https_server`，由 `examples/http/https_server.cpp` 构建，并链接 `riwo.http`。只有启用 `RIWO_OPENSSL_SUPPORT` 时，CMake 才会添加该源码。运行时需要证书链 PEM 和私钥 PEM，也可传入可选端口和协议策略。根路由返回 `Hello over TLS`。

<!-- snippet:http.https-server.tls-setup -->
[`examples/http/https_server.cpp`](../../../../examples/http/https_server.cpp)
<!-- /snippet -->

<!-- snippet:http.https-server.route -->
[`examples/http/https_server.cpp`](../../../../examples/http/https_server.cpp)
<!-- /snippet -->

## 构建和运行 <a name="build-and-run"></a>

[HTTP](../modules/http-index.md) 依赖 [Crypto](../modules/crypto-index.md) 和 [System](../modules/system-index.md)。启用 OpenSSL 支持并配置 HTTP 依赖后，构建这个条件 target。CMake 环境需要能够找到受支持的 OpenSSL package。

```sh
cmake -S . -B build-http-tls -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_OPENSSL_SUPPORT=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-tls --config Release --target riwo.example.http.https_server --parallel
./build-http-tls/output/examples/http/https_server certificate.pem private-key.pem 8443 http1
```

使用 Visual Studio 时，将命令中的程序路径替换为 `build-http-tls/output/examples/http/Release/https_server.exe`，参数保持一致。使用共享库时，将 `build-http-tls/output/bin/Release` 加入 `PATH`。

参数格式为 `<certificate.pem> <private-key.pem> [port] [auto|http1|http2]`。端口默认值为 `8443`，策略默认值为 `auto`。仅当构建时通过兼容的 nghttp2 package 启用 HTTP/2 支持后，才能使用 `http2`。上面的 `RIWO_HTTP2_SUPPORT=OFF` 配置请使用 `http1` 或 `auto`。

在另一个终端请求路由。对于本地生成或自签名证书，可在测试时使用 `curl -k` 跳过证书验证。

```sh
curl -k https://127.0.0.1:8443/
```

## 控制流程 <a name="control-flow"></a>

1. 程序检查是否提供了 PEM 证书和私钥路径，并解析端口和协议策略。
2. 程序构造 `server_tls_config`，创建 `server_tls_context`，并将该 context 传入 HTTP 服务端。
3. 服务端绑定 IPv4、注册 `GET /`、开始监听并运行全局事件循环。

启动输出为 `Listening on https://127.0.0.1:8443`。请求成功时返回 `Hello over TLS`。缺少证书或私钥参数时会输出 usage 并以状态码 2 退出。协议参数无效或 TLS 初始化失败时会输出 `HTTP HTTPS server failed: ...` 并以状态码 1 退出。

## 相关页面 <a name="related"></a>

- [按模块浏览示例](../examples/catalog.md)标明该 target 依赖 OpenSSL 条件配置。
- [HTTP 模块](../modules/http-index.md)说明 HTTP 依赖和 TLS 选项。
- [构建第一个 HTTP 客户端](first-client.md)介绍明文 HTTP 客户端与服务端配置。
