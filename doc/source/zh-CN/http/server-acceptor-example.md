本示例将 HTTP 服务端默认的 acceptor 替换为自定义适配器，并在每次接受连接时记录对端地址。

## 示例功能 {#what-it-does}

`tracing_acceptor` 持有 TCP acceptor，异步接受 socket，输出远端地址，再通过 `basic_acceptor_wrap` 将 socket 交还服务端。HTTP 处理器对 `GET /` 返回简短问候。CMake target 为 `riwo.example.http.server_acceptor`，源码为 `examples/http/server_acceptor.cpp`，链接 `riwo.http`。

{{snippet:http.server-acceptor.tracing}}

## 构建和运行 {#build-and-run}

[HTTP]({{page:module.http}}) 依赖 [Crypto]({{page:module.crypto}}) 和 [System]({{page:module.system}}) 模块。下面的配置选择 HTTP/1.1，并关闭可选的 HTTP/2、TLS 和压缩支持。

```sh
cmake -S . -B build-http-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-example --config Release --target riwo.example.http.server_acceptor --parallel
./build-http-example/output/examples/http/server_acceptor 8086
```

使用 Visual Studio 时，将命令中的程序路径替换为 `build-http-example/output/examples/http/Release/server_acceptor.exe`，参数保持一致。使用共享库时，将 `build-http-example/output/bin/Release` 加入 `PATH`。

第一个可选参数设置监听端口，默认值为 `8086`。在另一个终端使用 `curl http://127.0.0.1:8086/` 请求根路由。

## 控制流程 {#control-flow}

1. `tracing_acceptor` 将 TCP accept 操作适配为 `basic_acceptor_wrap` 所需的类型。
2. HTTP 服务端包装传入的 acceptor，并注册 `GET /` 处理器。
3. 处理器写入问候文本，自定义 acceptor 则为每个新连接记录对端地址。

服务端会输出 `Listening on http://127.0.0.1:8086`。客户端请求到达后，还会输出带客户端地址的 `Accepted` 行，并返回 `Hello from a custom acceptor`。HTTP 服务端和传输定制概览见 {{page:module.http}}。

## 相关页面 {#related}

- {{page:examples.catalog}}列出所有 HTTP 示例 target。
- {{page:module.http}}介绍 HTTP 配置和服务端抽象。
- {{page:http.first-client}}演示标准服务端和客户端流程。
