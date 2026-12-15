本示例通过 HTTP 服务端的文件辅助接口和范围请求支持提供本地文件，并接收上传的请求消息体。

## 示例功能 <a name="what-it-does"></a>

CMake target `riwo.example.http.server_file` 构建自 `examples/http/server_file.cpp`，并链接 `riwo.http`。第一个参数是必填的下载文件。服务端将其父目录设为资源根目录，把 `GET /download` 映射到该文件，并将 `POST /upload` 映射到目标文件。程序会输出实际使用的绝对路径。静态文件响应包含 ETag 和字节范围支持。

<!-- snippet:http.server-file.routes -->
[`examples/http/server_file.cpp`](../../../../examples/http/server_file.cpp)
<!-- /snippet -->

## 构建和运行 <a name="build-and-run"></a>

[HTTP](../modules/http-index.md) 依赖 [Crypto](../modules/crypto-index.md) 和 [System](../modules/system-index.md)。请在仓库根目录创建一个简单文件，关闭可选的 HTTP/2、TLS 和压缩后构建 target，再启动服务端。

```sh
cmake -S . -B build-http-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-example --config Release --target riwo.example.http.server_file --parallel
./build-http-example/output/examples/http/server_file README.md 8083 build-http-uploaded.bin http1
```

使用 Visual Studio 时，将命令中的程序路径替换为 `build-http-example/output/examples/http/Release/server_file.exe`，参数保持一致。使用共享库时，将 `build-http-example/output/bin/Release` 加入 `PATH`。

参数格式为 `<download-file> [port] [upload-file] [auto|http1|http2]`。下载路径必填。默认端口为 `8083`，上传路径为 `riwo-http-exp-uploaded.bin`，协议为 `auto`。在上述配置中请像示例命令一样使用 `http1`。服务端会读取所选下载文件，并将 POST 到 `/upload` 的字节写入所选上传路径。

在另一个终端下载文件或上传一段内容。

```sh
curl http://127.0.0.1:8083/download -o downloaded.md
curl -X POST --data-binary @README.md http://127.0.0.1:8083/upload
curl -H "Range: bytes=0-15" http://127.0.0.1:8083/download
```

## 控制流程 <a name="control-flow"></a>

1. 程序将下载和上传路径解析为绝对路径，并将下载文件的父目录设置为 `resource_root`。
2. `GET /download` 调用 `server_exchange::respond_file()`。`POST /upload` 调用 `save_file()`，然后以状态码 201 返回写入字节数。
3. 服务端开始监听并进入全局事件循环。其他路径会收到 `404 not found`。

启动时会输出监听 URL、下载文件和上传目标。上传成功时响应文本类似 `uploaded 123 bytes`，具体数量取决于输入文件。相关 API 为 `server_exchange::respond_file()` 和 `server_exchange::save_file()`，介绍见 [HTTP 模块](../modules/http-index.md)。

## 相关页面 <a name="related"></a>

- [按模块浏览示例](../examples/catalog.md)列出 HTTP 示例和 target 名称。
- [HTTP 模块](../modules/http-index.md)说明 HTTP 服务端选项和文件响应。
- [构建第一个 HTTP 客户端](first-client.md)演示较小的本地客户端与服务端往返。
