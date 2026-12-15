本示例上传本地文件、下载服务端文件，并测试条件请求和范围请求。

## 示例功能 <a name="what-it-does"></a>

目标 `riwo.example.http.client_file` 构建自 `examples/http/client_file.cpp`。程序通过 `request::set_file()` 上传文件并报告上传进度，将下载响应保存到磁盘并报告下载进度。如果服务端返回 ETag，客户端会发送 `If-None-Match` 请求。下载文件非空时，程序还会请求开头的字节范围。

配套服务端目标为 `riwo.example.http.server_file`，构建自 `examples/http/server_file.cpp`。客户端和服务端分别接收上传、下载路径。下面的代码来自客户端源码。

<!-- snippet:http.client.file-transfer -->
[`examples/http/client_file.cpp`](../../../../examples/http/client_file.cpp)
<!-- /snippet -->

## 构建和运行 <a name="build-and-run"></a>

两个目标都链接 `riwo.http`，该模块依赖 [Crypto](../modules/crypto-index.md) 和 [System](../modules/system-index.md)。请在仓库根目录使用 CMake 3.23 或更高版本及受支持的 C++20 编译器进行配置。

```sh
cmake -S . -B build-http-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-example --config Release --target riwo.example.http.server_file riwo.example.http.client_file --parallel
```

创建演示目录和两个文件。服务端从 `source.bin` 提供下载，并将上传内容写入 `received.bin`。客户端上传 `upload.bin`，并将下载响应写入 `downloaded.bin`。

```sh
mkdir -p build-http-example/file-demo
printf 'download from Riwo\n0123456789abcdef\n' > build-http-example/file-demo/source.bin
printf 'upload to Riwo\n' > build-http-example/file-demo/upload.bin
```

在一个终端启动文件服务端。参数格式为 `<download-file> [port] [upload-file] [auto|http1|http2]`。

```sh
./build-http-example/output/examples/http/server_file build-http-example/file-demo/source.bin 8083 build-http-example/file-demo/received.bin http1
```

在第二个终端运行客户端，参数格式为 `<upload-file> [download-file] [base-url] [auto|http1|http2]`。

```sh
./build-http-example/output/examples/http/client_file build-http-example/file-demo/upload.bin build-http-example/file-demo/downloaded.bin http://127.0.0.1:8083 http1
```

使用 Visual Studio 时，构建命令添加 `--config Release`，使用 `output\examples\http\Release` 中的可执行文件。共享库构建需要将 `output\bin\Release` 加入 `PATH`。单配置构建的输出路径中省略 `Release`。路径相对于每个进程的当前工作目录，因此请如上所示从仓库根目录运行两条命令。

## 控制流程 <a name="control-flow"></a>

上传路由保存请求消息体，并以状态码 201 和写入字节数响应。下载路由通过 ETag 和范围请求支持提供 `source.bin`。客户端先保存完整响应，再发送条件请求和字节范围请求。

输出包含协商协议、状态码、传输进度和绝对目标路径。例如，成功上传返回状态码 `201`，条件请求通常返回 `304`，范围请求返回 `206` 并读取最多 16 字节。具体字节数取决于输入文件。零字节文件会跳过范围请求。

服务端需要指定一个已存在的下载文件。请确认输出目录可写。要观察完整的 16 字节范围，请使用至少 16 字节的下载文件。HTTP 构建配置参见 [构建第一个 HTTP 客户端](first-client.md)。

## 相关页面 <a name="related"></a>

- [HTTP 模块](../modules/http-index.md) 介绍 HTTP 请求和响应 API。
- [按模块浏览示例](../examples/catalog.md) 列出其他 HTTP 示例。
