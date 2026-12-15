`riwo::http::basic_client<Exec>` 在指定的执行器上发送 HTTP 请求。使用默认执行器类型 `asio::any_io_executor` 时，可直接使用别名 `riwo::http::client`。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 [`<riwo/http/client/client.h>`](../../../../riwo/http/client/client.h) 或汇总头文件 `<riwo/http/client.h>`，并链接 HTTP 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 详细说明 <a name="behavior"></a>

### 选择接收响应体的方式 <a name="choose-an-operation"></a>

- 用 [get()](#client-get) 发起采用默认请求设置的 GET，或用 [post()](#client-post) 发起借用缓冲区的 POST。需要自定义请求头、请求方法或其他选项时，用 [send()](#client-send)。这三个函数在收到响应头后即提供响应对象。较大的响应体可通过 `reply.body()` 分块读取，也可用 `reply.read_all()` 收集剩余字节。
- 用 [fetch()](#client-fetch) 将完整响应体读入内存，再用 `reply.buffered_body()` 访问已缓冲的字节。
- 当应用分块生成请求体时，用 [open()](#client-open) 创建交换对象，从中取得请求体写入器和响应体读取器。

把单次请求的设置写入 [`riwo::http::request`](request.md#request)，再提交给客户端。通过 `<riwo/http/client/config.h>` 中的 `client_config` 可设置协议、代理、TLS、超时、连接池、重定向、重试、Cookie 和响应限制的默认值。建议在客户端交给多个请求处理流程前完成配置。共享同一个实例时，修改配置与发起操作需要串行执行。

### 重定向和重试默认行为 <a name="redirect-and-retry"></a>

`send()` 和 `fetch()` 会跟随状态码为 301、302、303、307 或 308 的重定向。`client_config::redirects.max_redirects` 默认限制为五次。除非启用 `allow_https_to_http`，客户端不会跟随从 HTTPS 降级到 HTTP 的重定向。收到 303 时，非 HEAD 请求会改为 GET。收到 301 或 302 时，POST 会改为 GET。收到 307 或 308 时，请求方法和请求体保持不变。重定向需要重新发送请求体时，该请求体来源必须支持重放。跨源重定向会从转发的请求中移除凭据。

重试次数上限默认为两次总尝试。默认会重试幂等方法，不会重试其他方法。只有在上次请求确定没有被处理时才会重试。再次发送前，请求体来源也必须支持重放。若请求设置了自己的重定向或重试选项，则会覆盖客户端对应的默认设置。

### 完成方式和错误处理 <a name="errors"></a>

- 使用默认令牌时，调用阻塞并返回结果。操作失败时抛出 `riwo::system_error`。
- 同步调用也可以传入 `riwo::error_code` 左值。先检查错误码，再访问返回的响应或交换对象。
- 在 Riwo 协程中传入 `riwo::use_awaitable`，也可以传入接受 `(riwo::error_code, result)` 的完成回调。异步操作需要执行器保持运行。`open()` 的结果类型为 `exchange_t`，其他请求方法的结果类型为 `reply_t`。

单独检查 HTTP 状态。例如，请求可能成功收到 `404` 响应，且响应体仍然可读。请求成功后，后续读取响应体仍可能失败，请在读取处检查错误。

### 请求与响应的生命周期 <a name="lifetime"></a>

请求操作按值接收 `request`。提交已构造的请求时使用 `std::move`。如果请求通过缓冲区视图借用字节，操作完成之前都要保持底层存储有效。移动 `request` 会移动其中的视图，字节仍位于原存储。使用响应提供的视图或引用时，也要保持返回的 [`riwo::http::basic_reply`](basic-reply.md#reply) 对象有效。

### 示例 <a name="example"></a>

这个同步片段使用 `riwo::http::client` 对象 `client`、目标地址 `url` 和 `riwo::error_code` 对象 `error`。它在访问结果前分别检查请求错误和响应体读取错误。完整示例还提供服务端地址和将字节作为文本打印的辅助函数。

<!-- snippet:http.client.sync-get -->
[`examples/http/client_sync.cpp`](../../../../examples/http/client_sync.cpp)
<!-- /snippet -->

## 公有成员 <a name="declarations"></a>

### `riwo::http::basic_client` <a name="client"></a>

<!-- signature:riwo.http.client -->

客户端仅支持移动。移动构造或移动赋值会转移配置和请求状态。多次请求可以复用同一个客户端，并继续使用它的连接池和 Cookie 容器。

`executor_type` 和 `executor_t` 均表示执行器类型 `Exec`。`config_t` 表示 `client_config`，`reply_t` 表示 `basic_reply<executor_t>`，`exchange_t` 表示 `basic_client_exchange<executor_t>`，`client_session_ptr` 表示 `std::shared_ptr<client_session>`。

### `riwo::http::client` <a name="client-alias"></a>

<!-- signature:riwo.http.client.alias -->

这个别名采用默认执行器类型。仍可在构造时传入兼容的执行器，指定客户端在哪个执行器上运行。

### 成员类型 <a name="member-types"></a>

#### `executor_type` <a name="client-executor-type"></a>

<!-- signature:riwo.http.client.executor-type -->

传给 `basic_client<Exec>` 的执行器类型 `Exec`。

#### `executor_t` <a name="client-executor-t"></a>

<!-- signature:riwo.http.client.executor-t -->

`executor_type` 的简写。

#### `config_t` <a name="client-config-t"></a>

<!-- signature:riwo.http.client.config-t -->

[`riwo::http::client_config`](client-policies-api.md#client-config) 的别名，供构造函数、`config()` 和 `set_config()` 使用。

#### `exchange_t` <a name="client-exchange-t"></a>

<!-- signature:riwo.http.client.exchange-t -->

`open()` 返回的 [`riwo::http::basic_client_exchange`](transport-session-api.md#client-exchange) 特化，使用该客户端的执行器。

#### `reply_t` <a name="client-reply-t"></a>

<!-- signature:riwo.http.client.reply-t -->

`send()`、`fetch()`、`get()` 和 `post()` 返回的 [`riwo::http::basic_reply`](basic-reply.md#reply) 特化，使用该客户端的执行器。

#### `client_session_ptr` <a name="client-client-session-ptr"></a>

<!-- signature:riwo.http.client.client-session-ptr -->

指向 [`riwo::http::client_session`](transport-session-api.md#client-session) 的共享指针。通过接受会话的构造函数，把该会话交给客户端使用。

### 构造函数 <a name="constructors"></a>

#### `basic_client(config)` <a name="client-constructor-default"></a>

<!-- signature:riwo.http.client.constructor-default -->

采用 Riwo 默认的 I/O 执行器，并按传入的配置创建客户端。省略参数时使用 `client_config{}`。

#### `basic_client(executor, config)` <a name="client-constructor-executor"></a>

<!-- signature:riwo.http.client.constructor-executor -->

使用应用提供的兼容执行器或调度器构造客户端。执行异步操作期间，相应的 I/O 上下文需要保持有效并运行。

#### `basic_client(session, config)` <a name="client-constructor-session"></a>

<!-- signature:riwo.http.client.constructor-session -->

采用 Riwo 默认的 I/O 执行器和传入的会话。会话指针为空时，客户端使用自己的连接池。

#### `basic_client(executor, session, config)` <a name="client-constructor-executor-session"></a>

<!-- signature:riwo.http.client.constructor-executor-session -->

同时指定执行器和会话。会话指针为空时，客户端使用自己的连接池。

#### `basic_client(connector, config)` <a name="client-constructor-connector"></a>

<!-- signature:riwo.http.client.constructor-connector -->

采用 Riwo 默认的 I/O 执行器。客户端的连接池使用传入的连接器打开传输连接。连接器指针为空时抛出 `riwo::invalid_argument`。

#### `basic_client(executor, connector, config)` <a name="client-constructor-executor-connector"></a>

<!-- signature:riwo.http.client.constructor-executor-connector -->

同时指定执行器和连接器，连接器指针必须非空。可参考 [HTTP 自定义传输示例](transport-example.md) 中的内存连接示例。

#### `basic_client(basic_client&&)` <a name="client-move-constructor"></a>

<!-- signature:riwo.http.client.move-constructor -->

转移源客户端的执行器、配置和会话状态。移动后，源客户端在同一执行器上恢复为默认配置，不再持有注入的会话或连接器。

#### `operator=(basic_client&&)` <a name="client-move-assignment"></a>

<!-- signature:riwo.http.client.move-assignment -->

用源客户端的状态替换当前状态并返回 `*this`。源客户端按移动构造时的规则重置。自移动赋值保持当前状态。

#### `~basic_client()` <a name="client-destructor"></a>

<!-- signature:riwo.http.client.destructor -->

释放该包装对象对其状态的引用。会话或 Cookie jar 在仍有其他所有者持有时可以继续存活。

### `send()` <a name="client-send"></a>

<!-- signature:riwo.http.client.send -->

发送请求并在收到响应头后完成。检查操作结果后，再调用响应对象的 `status()` 或 `headers()`。通过 `body()` 分块处理响应体，或调用 `read_all()` 收集剩余字节。要停止读取响应体，可调用响应对象的 `cancel()`。

### `fetch()` <a name="client-fetch"></a>

<!-- signature:riwo.http.client.fetch -->

发送请求并在缓冲完整响应体后完成。用 `buffered_body()` 访问已缓冲的数据，返回的 `span` 借用响应对象内的存储。请求和响应体读取过程中的错误都由同一个令牌报告。当响应体超过 `client_config::reply_limits.max_buffered_body` 时，报告 `http::errc::buffer_limit_exceeded`。默认缓冲上限为 8 MiB。响应可能超过上限时，可以改用 `send()` 并分块读取。

### `get()` <a name="client-get"></a>

<!-- signature:riwo.http.client.get -->

从可以构造 `riwo::url` 的值创建 GET 请求，再将请求和令牌交给 `send()`。返回的响应对象提供响应体读取器。要为 GET 设置自定义请求头，可以用 `method::get` 构造 `request`，再调用 `send()` 或 `fetch()`。

### `post()` <a name="client-post"></a>

<!-- signature:riwo.http.client.post -->

构造 POST 请求，借用 `body` 指向的字节，再调用 `send()`。在操作完成之前保持这些字节有效。需要设置 `Content-Type`、提供自有数据或使用文件作为请求体时，构造 `request` 后调用 `send()` 或 `fetch()`。

### `open()` <a name="client-open"></a>

<!-- signature:riwo.http.client.open -->

为请求打开交换并返回 `exchange_t`。打开前在 `request` 中设置请求头和选项。[`riwo::http::body_spec`](server-api.md#body-spec) 指定请求体的分帧方式。已知请求体大小时用 `body_spec::known(size)`，边生成边写入时用 `body_spec::streaming()`。通过 `exchange.request_body()` 写入数据，最后一块写完后调用写入器的 `finish()`，再用 `exchange.wait_reply()` 取得响应头，用 `exchange.reply_body()` 读取响应体。调用 `exchange.cancel()` 可取消交换。

### `open(method, url, spec, token)` <a name="client-open-with-method"></a>

<!-- signature:riwo.http.client.open-with-method -->

根据 `request_method` 和 `url` 构造请求，再将请求体描述和令牌传给 `open()`。仅需设置请求方法和地址时，可直接使用这个重载。

### `config()` <a name="client-config"></a>

<!-- signature:riwo.http.client.config -->

返回当前 `client_config` 的副本。配置中持有的共享对象（如 Cookie 容器）仍由多个对象共享。修改副本后传给 `set_config()`，即可应用新配置。

### `set_config()` <a name="client-set-config"></a>

<!-- signature:riwo.http.client.set-config -->

替换客户端配置，并重建后续请求使用的状态。客户端继续使用原执行器。客户端采用内部连接池时，新状态会创建新的连接池。要继续使用已启用的 Cookie 容器，请在新配置中保留 `cookies.jar`。函数返回当前客户端的引用。

### `get_executor()` <a name="client-get-executor"></a>

<!-- signature:riwo.http.client.get-executor -->

返回客户端绑定的执行器的副本。可以在同一个执行器上调度工作，或将其用于构造需要相同执行器的组件。

### `cookie_store()` <a name="client-cookie-store"></a>

<!-- signature:riwo.http.client.cookie-store -->

返回当前共享的 Cookie 容器。若 Cookie 功能已禁用，则返回空指针。启用 Cookie 且配置中没有提供容器时，客户端会创建一个。要让多个客户端共享 Cookie，请在各自的配置中启用该功能，并将同一个容器赋给 `client_config::cookies.jar`。

## 另请参阅 <a name="related"></a>

- [`riwo::http::request`](request.md#request) 和 [`riwo::http::basic_reply`](basic-reply.md#reply)
- [构建第一个 HTTP 客户端](first-client.md)
- [同步 HTTP 客户端示例](client-sync-example.md)
- [HTTP 缓冲与流式客户端示例](client-example.md) 和 [HTTP awaitable 客户端示例](client-awaitable-example.md)
- [HTTP 客户端文件传输示例](client-file-example.md)、[HTTP 客户端 Cookie 示例](client-cookies-example.md) 和 [HTTP 代理客户端示例](proxy-client-example.md)
