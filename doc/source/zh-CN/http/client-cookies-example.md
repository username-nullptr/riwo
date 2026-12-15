本示例跟随登录重定向，并检查 HTTP 客户端 Cookie 存储中保留的 Cookie。

## 示例功能 <a name="what-it-does"></a>

目标 `riwo.example.http.client_cookies` 构建自 `examples/http/client_cookies.cpp`。可选的第一个参数是基础 URL，默认值为 `http://127.0.0.1:8080`。

客户端请求 `/login`。示例服务端返回重定向和 `welcome` Cookie，随后在 `/whoami` 检查该 Cookie。客户端输出最终状态码、服务端验证消息、Cookie 数量以及每个已存储 Cookie 的属性。程序通过 `riwo::http::client::cookie_store()` 在处理重定向后检查存储。

<!-- snippet:http.client.cookies-and-redirect -->
[`examples/http/client_cookies.cpp`](../../../../examples/http/client_cookies.cpp)
<!-- /snippet -->

## 构建和运行 <a name="build-and-run"></a>

该目标链接 `riwo.http`，需要 [Crypto](../modules/crypto-index.md) 和 [System](../modules/system-index.md)。请在仓库根目录使用 CMake 3.23 或更高版本及受支持的 C++20 编译器，配置明文 HTTP/1.1 构建。

```sh
cmake -S . -B build-http-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-example --config Release --target riwo.example.http.server riwo.example.http.client_cookies --parallel
```

在 8080 端口启动示例服务端：

```sh
./build-http-example/output/examples/http/server 8080 http1
```

随后运行 Cookie 客户端。如果服务端使用其他地址或端口，将基础 URL 作为第一个参数传入。

```sh
./build-http-example/output/examples/http/client_cookies
./build-http-example/output/examples/http/client_cookies http://127.0.0.1:8080
```

使用 Visual Studio 时，构建命令添加 `--config Release`，并运行 `build-http-example\output\examples\http\Release\client_cookies.exe`。使用共享库时，将对应的 `output\bin\Release` 目录加入 `PATH`。单配置生成器的程序路径中不包含 `Release`。

## 控制流程 <a name="control-flow"></a>

客户端会自动跟随重定向。服务端验证请求 Cookie `welcome=http-exp` 后返回 `Cookie received`。输出开头如下：

```text
Final HTTP status after redirect: 200
Server verification: Cookie received
Stored cookies: 1
  welcome=http-exp; Domain=127.0.0.1; Path=/; SameSite=Lax; HostOnly; HttpOnly; Session
```

Cookie 行反映客户端保存的属性。程序会输出域、路径、SameSite 模式，以及适用的 host-only、secure、HttpOnly 和持久化标志。排查问题时，请确认示例服务端同时提供 `/login` 和 `/whoami`，且基础 URL 与监听端口一致。服务端启动方式参见 [构建第一个 HTTP 客户端](first-client.md)。

## 相关页面 <a name="related"></a>

- [HTTP 模块](../modules/http-index.md) 介绍 HTTP 客户端模块和可选功能。
- [按模块浏览示例](../examples/catalog.md) 列出其他 HTTP 示例。
