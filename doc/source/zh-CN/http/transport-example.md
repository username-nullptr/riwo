本示例向 HTTP 客户端注入内存字节流和 connector，然后检查客户端写出的请求。

## 示例功能 {#what-it-does}

target `riwo.example.http.transport` 构建自 `examples/http/transport.cpp`，并链接 `riwo.http`。`scripted_stream` 通过预置的响应字符串实现 HTTP 字节流契约，`scripted_connector` 则在 `connect()` 时返回该流。客户端无需建立网络 socket，即可解析 `http://memory.example/` 的响应，输出响应消息体，并打印捕获到的 HTTP 请求。

{{snippet:http.transport.scripted-client}}

## 构建和运行 {#build-and-run}

[HTTP]({{page:module.http}}) 依赖 [Crypto]({{page:module.crypto}}) 和 [System]({{page:module.system}})。使用其他 HTTP 示例相同的 HTTP/1.1 配置构建 target。

```sh
cmake -S . -B build-http-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-example --config Release --target riwo.example.http.transport --parallel
./build-http-example/output/examples/http/transport
```

使用 Visual Studio 时，将命令中的程序路径替换为 `build-http-example/output/examples/http/Release/transport.exe`，参数保持一致。使用共享库时，将 `build-http-example/output/bin/Release` 加入 `PATH`。

程序没有命令行参数。所有操作都在内存中完成，无需服务端或空闲端口。

## 控制流程 {#control-flow}

1. 程序创建共享的 scripted state，其中包含完整 HTTP/1.1 响应和空请求缓冲区。
2. connector 将完成处理投递到 executor，并向 `basic_client` 返回自定义字节流。
3. 客户端发送 GET 请求、读取缓冲响应，然后先输出响应消息体，再输出字节流捕获的序列化请求。

消息体输出为 `served without a socket`。捕获请求以 `GET / HTTP/1.1` 开始，并包含 `Host: memory.example`。这个模式可在无需网络 I/O 的情况下测试公开的 `byte_stream_model`、`basic_transport_connector` 和 `basic_client` 扩展点。HTTP transport 概览见 {{page:module.http}}。

## 相关页面 {#related}

- {{page:examples.catalog}}列出全部 HTTP 示例。
- {{page:module.http}}介绍 HTTP transport 和客户端抽象。
- {{page:http.first-client}}演示常规 HTTP 客户端与服务端请求。
