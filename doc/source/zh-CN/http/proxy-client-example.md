本示例通过显式配置的 HTTP 正向代理发送请求。

## 示例功能 <a name="what-it-does"></a>

目标 `riwo.example.http.proxy_client` 构建自 `examples/http/proxy_client.cpp`。可选参数为 `[target-url] [proxy-url] [username] [password]`。目标 URL 默认是 `http://127.0.0.1:8080/hello/Proxy`，代理 URL 默认是 `http://127.0.0.1:3128`。如果提供用户名，下一个参数会作为密码；未提供密码时使用空字符串。

客户端创建 `http::proxy_policy`，设置 `forward_proxy`，将策略附加到请求，并允许最多跟随三次重定向。随后输出最终状态码和响应消息体。

<!-- snippet:http.client.forward-proxy -->
[`examples/http/proxy_client.cpp`](../../../../examples/http/proxy_client.cpp)
<!-- /snippet -->

## 构建和运行 <a name="build-and-run"></a>

目标链接 `riwo.http`，该模块依赖 [Crypto](../modules/crypto-index.md) 和 [System](../modules/system-index.md)。请在仓库根目录使用 CMake 3.23 或更高版本及受支持的 C++20 编译器进行配置。以下配置使用明文 HTTP/1.1，并关闭可选的 HTTP/2、TLS 和压缩依赖。

```sh
cmake -S . -B build-http-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-example --config Release --target riwo.example.http.server riwo.example.http.proxy_client --parallel
```

在 8080 端口启动示例 HTTP 服务端。还需启动一个监听 3128 端口并允许本机连接的 HTTP 正向代理。示例服务端不会启动代理服务。

```sh
./build-http-example/output/examples/http/server 8080 http1
```

运行代理客户端。如果代理监听在其他地址，请显式传入代理 URL：

```sh
./build-http-example/output/examples/http/proxy_client http://127.0.0.1:8080/hello/Proxy http://127.0.0.1:3128
```

代理需要 Basic 认证时，在末尾添加用户名和密码参数。使用 Visual Studio 时，构建命令添加 `--config Release`，运行 `output\examples\http\Release\proxy_client.exe`。共享库构建需将 `output\bin\Release` 加入 `PATH`。单配置生成器的可执行文件路径中不包含 `Release`。

## 控制流程 <a name="control-flow"></a>

客户端通过正向代理向本地服务端发送 `GET /hello/Proxy`。服务端以状态码 200 和问候消息体响应。输出如下：

```text
HTTP status: 200
Hello, Proxy! (0 tags)
```

请求失败时，异常处理器输出 `Proxy request failed` 并以状态码 1 退出。请确认服务端和代理都已启动，目标 URL 和代理 URL 均可访问，且代理接受提供的凭据。服务端启动方式参见 [构建第一个 HTTP 客户端](first-client.md)。

## 相关页面 <a name="related"></a>

- [HTTP 模块](../modules/http-index.md) 介绍 HTTP 客户端配置和代理支持。
- [按模块浏览示例](../examples/catalog.md) 列出其他 HTTP 示例目标。
