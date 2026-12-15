本教程构建 HTTP 示例中的服务端和客户端，并向本地 Riwo 服务端发送同步 GET 请求。首次运行会关闭 HTTP/2、TLS 和压缩，因此不需要可选协议依赖。

## 开始之前 <a name="before-you-start"></a>

使用 Riwo 支持的 C++20 编译器和 CMake 3.23 或更新版本，并从仓库根目录开始操作。[构建指南](../getting-started/build-install.md)介绍通用构建目录。[HTTP](../modules/http-index.md) 依赖 [Crypto](../modules/crypto-index.md) 和 [System](../modules/system-index.md) 模块，本教程会显式启用它们。

本教程构建明文 HTTP/1.1。`RIWO_HTTP2_SUPPORT=OFF` 可避免 nghttp2 依赖。`RIWO_OPENSSL_SUPPORT=OFF` 不启用 TLS。`RIWO_HTTP_ZLIB_SUPPORT=OFF` 可避免 zlib 依赖。更改这些选项前，请阅读[HTTP 模块](../modules/http-index.md)和[CMake 选项](../cmake/options-reference.md)页面。

## 操作步骤 <a name="steps"></a>

### 1. 配置 HTTP 示例 <a name="configure-build"></a>

使用新的构建目录。显式写出模块选项可以看清依赖链，也能避免复用之前配置时缓存的值。

```sh
cmake -S . -B build-http -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
```

### 2. 构建服务端和同步客户端 <a name="build-examples"></a>

示例目标使用 `riwo.example.<module>.<name>` 命名约定。本教程只构建所需的两个程序。

```sh
cmake --build build-http --config Release --target riwo.example.http.server riwo.example.http.client_sync --parallel
```

### 3. 启动本地服务端 <a name="start-server"></a>

在仓库根目录打开终端，并让服务端监听 8080 端口。`http1` 策略会明确指定传输协议。

```sh
./build-http/output/examples/http/server 8080 http1
```

在 Windows 上使用 `.exe` 文件名。Visual Studio 等多配置生成器会在输出路径中加入 `Release` 配置目录，单配置生成器则不包含该目录。构建共享库时，还要把共享库目录加入 `PATH`。

```powershell
$env:PATH = ".\build-http\output\bin\Release;.\build-http\output\bin;$env:PATH"
.\build-http\output\examples\http\Release\server.exe 8080 http1
```

保持此终端运行。服务端注册了 `GET /hello/{name}`，请求 `/hello/Riwo` 会返回问候文本。

### 4. 运行同步客户端 <a name="run-client"></a>

在第二个终端运行使用默认 URL 的客户端，也可以显式传入 URL。

```sh
./build-http/output/examples/http/client_sync
./build-http/output/examples/http/client_sync http://127.0.0.1:8080/hello/Riwo
```

使用 Visual Studio 构建 Release 版本时，可在 PowerShell 中使用对应配置路径。

```powershell
.\build-http\output\examples\http\Release\client_sync.exe http://127.0.0.1:8080/hello/Riwo
```

[HTTP 客户端](basic-client.md#client) 调用 `get()` 并检查错误码。成功后通过返回的 [reply](basic-reply.md#reply) 读取消息体并输出状态和文本。

### 客户端请求 <a name="client-request"></a>

以下代码直接摘自 `examples/http/client_sync.cpp`。客户端在同步请求和消息体读取时都传入错误码，因此可以在使用响应前报告这两个阶段的错误。

<!-- snippet:http.client.sync-get -->
[`examples/http/client_sync.cpp`](../../../../examples/http/client_sync.cpp)
<!-- /snippet -->

### 对应的服务端路由 <a name="server-route"></a>

服务端通过 [on_request()](server-api.md#server-on-request) 注册路由，将 `/hello/{name}` 中的名称绑定为路径参数，并使用该参数和 `tag` 查询值的数量生成响应消息体。

<!-- snippet:http.server.hello-route -->
[`examples/http/server.cpp`](../../../../examples/http/server.cpp)
<!-- /snippet -->

## 验证结果 <a name="verify"></a>

服务端会输出包含 `http://127.0.0.1:8080` 的监听消息。客户端会输出状态码 `200`，随后输出类似 `Hello, Riwo! (0 tags)` 的问候文本。具体换行符可能因平台而不同。可查看可运行源码[`examples/http/server.cpp`](../../../../examples/http/server.cpp)和[`examples/http/client_sync.cpp`](../../../../examples/http/client_sync.cpp)。

完成第一次请求后，可以使用 `client` 示例尝试其他路由。它会发送 `POST /echo`，并读取流式 `GET /stream` 响应。

```sh
cmake --build build-http --config Release --target riwo.example.http.client --parallel
./build-http/output/examples/http/client http://127.0.0.1:8080 http1
```

构建目标列表中加入 `riwo.example.http.client` 即可构建 `client`。只有启用 HTTP zlib 支持时，它的 `/large` 请求才会编译。

## 排查问题 <a name="troubleshooting"></a>

- 如果 CMake 报告 HTTP 无法构建，请确认 `RIWO_BUILD_CRYPTO=ON`、`RIWO_BUILD_SYSTEM=ON` 和 `RIWO_BUILD_HTTP=ON`。更改缓存选项时请使用新的构建目录。
- 如果找不到目标，请在配置时加入 `RIWO_BUILD_EXAMPLES=ON` 后重新构建。目标名是 `riwo.example.http.client_sync`，不能只写可执行文件名。
- 如果客户端报告连接错误，请先启动服务端，并确认两个命令使用 8080 端口。端口被占用时，给两个程序传入同一个空闲端口。
- 如果本地请求被发送到代理，请在运行客户端前将 `127.0.0.1` 加入 `NO_PROXY` 或 `no_proxy`。
- 如果 Windows 无法加载 Riwo DLL，请将 `build-http/output/bin` 或对应配置目录加入 `PATH` 的开头。
- 由于本教程配置了 `RIWO_HTTP2_SUPPORT=OFF`，`http2` 参数不可用。要测试明文 HTTP/2，请使用兼容的 nghttp2 包并以 `RIWO_HTTP2_SUPPORT=ON` 重新配置，再向服务端和客户端都传入 `http2`。未启用 OpenSSL 时，HTTP/2 仅支持明文 prior knowledge。HTTPS 需要 `RIWO_OPENSSL_SUPPORT=ON` 和 TLS 配置，本教程使用的本地服务端是明文连接。

## 相关页面 <a name="related"></a>

- [HTTP 模块](../modules/http-index.md) 介绍 HTTP 依赖、协议选择和可选压缩。
- [CMake 选项和组件](../cmake/options-reference.md) 列出本教程使用的 CMake 选项。
- [构建并安装 Riwo](../getting-started/build-install.md) 介绍安装和共享库运行时路径。
