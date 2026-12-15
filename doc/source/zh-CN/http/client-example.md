本示例向本地 Riwo HTTP 服务端发送缓冲式和流式请求，展示响应消息体及 HTTP 尾部字段。使用 HTTP/1.1 时即可运行；启用 HTTP zlib 支持后，还会请求压缩示例路由。

## 示例功能 <a name="what-it-does"></a>

目标 `riwo.example.http.client` 由 `examples/http/client.cpp` 构建。程序先发送缓冲式 `POST /echo`，再读取流式 `GET /stream` 响应，并输出 `X-Chunk-Count` 尾部字段。启用 `RIWO_HTTP_ZLIB_SUPPORT` 后，程序还会请求 `/large` 并报告解码后的消息体大小。

示例使用 `riwo::http::client::fetch()` 完成缓冲式交换，使用 `send()` 和 `read_all()` 读取流式响应，并通过 `body().trailers()` 访问尾部字段。下面的代码片段直接从示例源码提取。

<!-- snippet:http.client.buffered-and-streaming -->
[`examples/http/client.cpp`](../../../../examples/http/client.cpp)
<!-- /snippet -->

## 构建和运行 <a name="build-and-run"></a>

目标链接 `riwo.http`，该模块依赖 [Crypto](../modules/crypto-index.md) 和 [System](../modules/system-index.md)。请在仓库根目录使用 CMake 3.23 或更高版本以及受支持的 C++20 编译器配置。以下配置使用明文 HTTP/1.1，并关闭可选的 HTTP/2、TLS 和压缩依赖。

```sh
cmake -S . -B build-http-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-example --config Release --target riwo.example.http.server riwo.example.http.client --parallel
```

在一个终端启动服务端。它会在 8080 端口提供 `/echo` 和 `/stream` 路由。

```sh
./build-http-example/output/examples/http/server 8080 http1
```

在另一个终端运行客户端。参数格式为 `[base-url] [auto|http1|http2]`，默认基础 URL 为 `http://127.0.0.1:8080`。

```sh
./build-http-example/output/examples/http/client http://127.0.0.1:8080 http1
```

使用 Visual Studio Release 构建时，共享库构建需要先将对应的 Riwo 运行库目录加入 `PATH`，再运行 `build-http-example\output\examples\http\Release\client.exe http://127.0.0.1:8080 http1`。构建命令需添加 `--config Release`。单配置生成器的程序路径中不包含 `Release`。

## 控制流程 <a name="control-flow"></a>

服务端以状态码 201 返回 POST 消息体。示例消息的输出开头如下：

```text
POST /echo [HTTP/1.1] -> 201
hello from http
GET /stream [HTTP/1.1] -> 200
first
second
third
Trailer X-Chunk-Count: 3
```

1. 第一个请求添加文本内容类型和一个示例请求头，再缓冲读取回显响应。
2. 第二个请求获取流式响应，读取到 EOF 后访问响应尾部字段。
3. 如果配置时启用了 HTTP zlib 支持，客户端还会输出 `/large` 的状态码和自动解码后的字节数。

字节数和协议标签会随响应与协商协议变化。教程 [构建第一个 HTTP 客户端](first-client.md) 介绍 HTTP 构建开关和服务端配置。

## 相关页面 <a name="related"></a>

- [HTTP 模块](../modules/http-index.md) 介绍 HTTP 模块依赖和可选功能。
- [按模块浏览示例](../examples/catalog.md) 列出其他 HTTP 示例目标。
