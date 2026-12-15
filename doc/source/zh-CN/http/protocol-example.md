本示例在内存中连接两个 HTTP 协议引擎，无需监听套接字或外部服务端。

## 示例功能 <a name="what-it-does"></a>

CMake 目标 `riwo.example.http.protocol` 构建自 `examples/http/protocol.cpp`。程序创建客户端和服务端协议引擎，将生成的字节直接传给对端，提交 GET 请求和空的 200 响应，并报告传输字节数。始终演示 HTTP/1.1。启用 HTTP/2 支持宏后，还会编译 HTTP/2 往返流程。

辅助函数 `pump()` 会重复调用 `produce()` 和 `ingest()`，直到源引擎没有待写字节。下面的片段展示如何运行两种协议版本。

<!-- snippet:http.protocol.engine-round-trip -->
[`examples/http/protocol.cpp`](../../../../examples/http/protocol.cpp)
<!-- /snippet -->

传输循环会将生成的每段字节传入对端引擎，并在对端暂停或无法消费输入时停止。

<!-- snippet:http.protocol.engine-pump -->
[`examples/http/protocol.cpp`](../../../../examples/http/protocol.cpp)
<!-- /snippet -->

客户端提交请求头后，服务端观察请求事件并保存流标识，随后提交响应头。

<!-- snippet:http.protocol.request-response-events -->
[`examples/http/protocol.cpp`](../../../../examples/http/protocol.cpp)
<!-- /snippet -->

## 构建和运行 <a name="build-and-run"></a>

示例目标链接 `riwo.http`，该模块依赖 [Crypto](../modules/crypto-index.md) 和 [System](../modules/system-index.md)。请在仓库根目录使用 CMake 3.23 或更高版本以及受支持的 C++20 编译器进行配置。

```sh
cmake -S . -B build-http-example -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_CRYPTO=ON -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_HTTP=ON -DRIWO_HTTP2_SUPPORT=OFF -DRIWO_OPENSSL_SUPPORT=OFF -DRIWO_HTTP_ZLIB_SUPPORT=OFF
cmake --build build-http-example --config Release --target riwo.example.http.protocol --parallel
```

直接运行程序即可，无需启动 `http.server` 示例或网络监听器。

```sh
./build-http-example/output/examples/http/protocol
```

使用 Visual Studio 时，构建命令添加 `--config Release`，并运行 `build-http-example\output\examples\http\Release\protocol.exe`。共享库构建可能需要将 `build-http-example\output\bin\Release` 加入 `PATH`。单配置生成器的输出路径中不包含 `Release`。

## 控制流程 <a name="control-flow"></a>

对于每种协议版本，客户端提交一个 GET 请求。泵送函数将请求字节传入服务端引擎，服务端生成请求头事件并保存流标识。随后服务端提交空的 200 响应，泵送函数将响应字节传回客户端，直到客户端收到响应头事件。

HTTP/1.1 会输出一行。启用 HTTP/2 支持后，还会输出另一行：

```text
HTTP/1.1: <request byte count> request bytes, <response byte count> response bytes, status 200
```

字节数由配置的协议实现运行时生成。如果协议引擎意外暂停或数据接收失败，程序会输出 `HTTP protocol example failed` 并以状态码 1 退出。HTTP 模块和可选协议依赖参见 [HTTP 模块](../modules/http-index.md)。

## 相关页面 <a name="related"></a>

- [HTTP 模块](../modules/http-index.md) 介绍 HTTP 协议支持和模块依赖。
- [按模块浏览示例](../examples/catalog.md) 列出网络 HTTP 客户端和服务端示例。
