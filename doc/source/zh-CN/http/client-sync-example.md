本示例构建同步 HTTP 客户端，并向本地 Riwo HTTP 服务端发送 GET 请求。服务端和客户端是两个独立程序，便于观察请求和响应流程。

## 示例功能 <a name="what-it-does"></a>

客户端使用 `riwo::http::client::get()` 请求 `/hello/Riwo`，检查错误码，读取完整响应消息体，并输出 HTTP 状态码和消息体。服务端路由读取 `{name}` 路径参数，并统计 `tag` 查询参数的数量。

可运行源码位于 [`examples/http/client_sync.cpp`](../../../../examples/http/client_sync.cpp) 和 [`examples/http/server.cpp`](../../../../examples/http/server.cpp)。下面的请求和路由代码从这些文件中抽取。

<!-- snippet:http.client.sync-get -->
[`examples/http/client_sync.cpp`](../../../../examples/http/client_sync.cpp)
<!-- /snippet -->

<!-- snippet:http.server.hello-route -->
[`examples/http/server.cpp`](../../../../examples/http/server.cpp)
<!-- /snippet -->

## 构建和运行 <a name="build-and-run"></a>

本示例需要 [HTTP](../modules/http-index.md)、[Crypto](../modules/crypto-index.md) 和 [System](../modules/system-index.md) 模块。下面的命令使用明文 HTTP/1.1，并关闭 HTTP/2、TLS 和压缩，因此本地运行不需要 nghttp2、OpenSSL 或 zlib。请在仓库根目录运行命令，使用 CMake 3.23 或更高版本及受支持的 C++20 编译器。

使用新的构建目录进行配置，并构建两个程序：

```sh
cmake -S . -B build-http-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-example --config Release --target riwo.example.http.server riwo.example.http.client_sync --parallel
```

打开一个终端，让服务端监听 8080 端口：

```sh
./build-http-example/output/examples/http/server 8080 http1
```

在 Windows 上使用 Visual Studio 多配置生成器时，路径中要包含配置目录。使用共享库时，还需将输出目录加入 `PATH`：

```powershell
$env:PATH = ".\build-http-example\output\bin\Release;.\build-http-example\output\bin;$env:PATH"
.\build-http-example\output\examples\http\Release\server.exe 8080 http1
```

在第二个终端运行客户端。可选的第一个参数用于覆盖默认 URL `http://127.0.0.1:8080/hello/Riwo`：

```sh
./build-http-example/output/examples/http/client_sync
./build-http-example/output/examples/http/client_sync "http://127.0.0.1:8080/hello/Riwo?tag=one&tag=two"
```

在 Windows 上使用默认 URL 时，对应的命令如下：

```powershell
.\build-http-example\output\examples\http\Release\client_sync.exe
```

单配置生成器会省略 `Release` 目录。Visual Studio 构建时请在构建命令中加入 `--config Release`；对于单配置生成器，可按需省略该参数。

## 控制流程 <a name="control-flow"></a>

1. `client_sync.cpp` 在未传入参数时选择默认 URL，创建 HTTP 客户端，并在 `get()` 调用中传入错误码对象。
2. 如果请求失败，客户端输出错误消息并以状态码 1 退出。读取响应消息体后也会进行相同的错误检查。
3. 请求成功时，客户端输出状态码和响应文本。默认请求会到达服务端的 `GET /hello/{name}` 路由，其中 `name` 为 `Riwo`，且没有 `tag` 查询参数。
4. 服务端以状态码 200 和文本消息体响应。若请求包含两个 `tag` 值，响应会显示 `(2 tags)`。

默认 URL 的输出类似：

```text
HTTP status: 200
Hello, Riwo! (0 tags)
```

如果客户端无法连接，请先启动服务端，并确认两个程序使用相同端口。如果本地请求经过代理，请将 `127.0.0.1` 加入 `NO_PROXY` 或 `no_proxy`。HTTP 教程 [构建第一个 HTTP 客户端](first-client.md) 对 HTTP/2、TLS 和压缩选项有更详细的说明。
