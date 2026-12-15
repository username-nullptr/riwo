本示例使用 Riwo 的 awaitable HTTP 客户端 API 发送问候请求。请求和响应消息体通过协程等待，并由全局事件循环驱动。

## 示例功能 <a name="what-it-does"></a>

CMake 目标 `riwo.example.http.client_awaitable` 构建自 `examples/http/client_awaitable.cpp`。可选的第一个参数是完整请求 URL。不传参数时，客户端请求 `http://127.0.0.1:8080/hello/Riwo`。

协程通过 `client.get()` 等待响应，再通过 `reply.read_all()` 读取消息体。程序输出响应状态码和消息体，并将异常转换为错误消息和退出状态码 1。下面的片段来自可运行源码。

<!-- snippet:http.client.awaitable-get -->
[`examples/http/client_awaitable.cpp`](../../../../examples/http/client_awaitable.cpp)
<!-- /snippet -->

## 构建和运行 <a name="build-and-run"></a>

该目标链接 `riwo.http`，需要 [Crypto](../modules/crypto-index.md) 和 [System](../modules/system-index.md) 模块。请在仓库根目录使用 CMake 3.23 或更高版本及受支持的 C++20 编译器，配置明文 HTTP/1.1 构建。

```sh
cmake -S . -B build-http-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-example --config Release --target riwo.example.http.server riwo.example.http.client_awaitable --parallel
```

在一个终端启动匹配的服务端：

```sh
./build-http-example/output/examples/http/server 8080 http1
```

在另一个终端运行 awaitable 客户端。需要其他地址时，将 URL 作为第一个参数传入。

```sh
./build-http-example/output/examples/http/client_awaitable
./build-http-example/output/examples/http/client_awaitable http://127.0.0.1:8080/hello/Riwo
```

使用 Visual Studio 时，构建命令添加 `--config Release`，并运行 `build-http-example\output\examples\http\Release\client_awaitable.exe`。共享库构建可能需要将 `build-http-example\output\bin\Release` 加入 `PATH`。单配置生成器的程序路径中不包含 `Release`。

## 控制流程 <a name="control-flow"></a>

`riwo::dispatch()` 回调启动协程，`riwo::io_context().run()` 驱动其异步操作。服务端响应后，协程输出 HTTP 状态码和消息体。使用默认 URL 时，响应如下：

```text
HTTP status: 200
Hello, Riwo! (0 tags)
```

最后一行可能使用平台原生换行符。连接失败时，客户端输出 `HTTP request failed` 并以状态码 1 退出。请先启动服务端，并确认 URL 使用其监听端口。匹配的服务端配置参见 [构建第一个 HTTP 客户端](first-client.md)。

## 相关页面 <a name="related"></a>

- [HTTP 模块](../modules/http-index.md) 介绍 HTTP 依赖和协议选项。
- [Core execution 如何调度任务](../core/execution-model.md) 介绍用于运行异步工作的事件循环。
- [按模块浏览示例](../examples/catalog.md) 列出 HTTP 示例目标。
