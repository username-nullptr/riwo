`riwo::http::request` 描述一条待发送的 HTTP 请求。先选择请求方法、目标 URL 并设置请求头。如果服务端需要正文，再附加正文。提交时，将请求移动给客户端。

- [构造请求并设置请求头](#request-head)
- [选择正文来源](#request-body)
- [配置单次请求](#request-options)
- [查看 POST 示例](#send-post)

## 头文件与 CMake <a name="header-and-cmake"></a>

包含 `<riwo/http/client/request.h>`。同一源文件还需使用 HTTP 客户端时，可以直接包含 `<riwo/http/client.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 声明 <a name="declarations"></a>

### `riwo::http::request` <a name="request"></a>

<!-- signature:riwo.http.request -->

请求对象只能移动。请在提交前完成配置。设置函数返回 `request&`，可链式调用。`url()`、`headers()` 和 `options()` 返回对请求对象内部数据的引用。

### 构造与请求头 <a name="request-head"></a>

#### `request(method, url)` <a name="constructor"></a>

<!-- signature:riwo.http.request.constructor -->

使用指定的方法和目标 URL 构造请求。`method_t` 是 `http::method` 的别名，`url_t` 是 `riwo::url` 的别名。新请求没有正文，也没有单独设置的请求策略。

#### `method_t` <a name="request-method-type"></a>

<!-- signature:riwo.http.request.method-type -->

`http::method` 的别名。请求保存此类型的请求方法，`method()` 返回该类型。

#### `url_t` <a name="request-url-type"></a>

<!-- signature:riwo.http.request.url-type -->

`riwo::url` 的别名。请求拥有该 URL，`url()` 返回其引用。

#### `~request()` <a name="request-destructor"></a>

<!-- signature:riwo.http.request.destructor -->

释放请求拥有的元数据和持有的正文源。通过 `set_borrowed_body()` 提供的字节仍由原所有者管理。

#### `request(request&&)` <a name="request-move-constructor"></a>

<!-- signature:riwo.http.request.move-constructor -->

转移源请求及其正文描述、请求头和选项。源对象重置为 URL 为空、字段使用默认值的 GET 请求。借用的请求正文仍属于原存储。

#### `operator=(request&&)` <a name="request-move-assignment"></a>

<!-- signature:riwo.http.request.move-assignment -->

替换当前请求，按移动构造的规则重置源请求，并返回 `*this`。自移动赋值没有效果。

#### `method()` <a name="method"></a>

<!-- signature:riwo.http.request.method -->

按值返回请求方法。

#### `url()` <a name="url"></a>

<!-- signature:riwo.http.request.url -->

返回对请求所存目标 URL 的引用。

#### `headers()` <a name="headers"></a>

<!-- signature:riwo.http.request.headers -->

返回可修改的请求头字段。例如，发送 JSON 请求前调用 `headers().add("Content-Type", "application/json")`。请根据正文的实际字节格式设置内容类型。

#### `headers() const` <a name="headers-const"></a>

<!-- signature:riwo.http.request.headers-const -->

返回同一组请求头字段的只读引用。

### 正文与尾部字段 <a name="request-body"></a>

#### `set_body()` <a name="set-body"></a>

<!-- signature:riwo.http.request.set-body -->

用缓冲区的字节长度设置正文。请求保存的是对字节的视图。即使已将请求移动给客户端，也要让底层存储保持有效、内容保持原样，直到 `send()` 或 `fetch()` 完成。

#### `set_borrowed_body()` <a name="set-borrowed-body"></a>

<!-- signature:riwo.http.request.set-borrowed-body -->

行为及生命周期要求与 `set_body()` 一致。该名称可在调用处明确表示正文是借用的。

#### `set_file()` <a name="set-file"></a>

<!-- signature:riwo.http.request.set-file -->

保存待上传文件的路径。客户端在准备发送时打开文件并获取长度，然后分块读取。请保持文件可读且内容稳定，直至操作完成。文件打开或读取失败由客户端操作报告。

#### `set_source()` <a name="set-source"></a>

<!-- signature:riwo.http.request.set-source -->

保存一个正文源。如果其 `size()` 有值，请求会记录正文长度，否则按长度未知的流处理。需要让请求持有字节时，可使用 `memory_body_source`。它的 `const_buffer` 构造函数复制字节，接收向量的构造函数按值取得拥有字节的 `std::vector<std::byte>`。自定义正文源提供 `size()`、`replayable()`、`read_some()`、`rewind()` 和 `cancel()`。客户端根据 `replayable()` 的结果判断能否重发该正文。

#### `set_trailers()` <a name="set-trailers"></a>

<!-- signature:riwo.http.request.set-trailers -->

设置在正文之后发送的尾部字段。请先选定正文，再调用此函数，因为每次设置正文都会清除先前的尾部字段。正文描述为 `body_spec::empty()` 的请求不能设置非空尾部字段。

#### `body_description()` <a name="body-description"></a>

<!-- signature:riwo.http.request.body-description -->

按值返回当前的正文分帧描述，包括可选的字节长度及已配置的尾部字段名称。用 `set_file()` 指定文件后，客户端准备发送时才会记录文件长度。

#### `has_body_source()` <a name="has-body-source"></a>

<!-- signature:riwo.http.request.has-body-source -->

如果已配置缓冲区、正文源或非空文件路径，返回 `true`。例如，已选定的零字节缓冲区也算作正文源。

### 单次请求选项 <a name="request-options"></a>

#### `set_options()` <a name="set-options"></a>

<!-- signature:riwo.http.request.set-options -->

整体替换 `request_options`，其中包括进度回调。未设置的可选字段沿用客户端的相应默认值。只需修改一项时，可调用该项的设置函数。

#### `options()` <a name="options"></a>

<!-- signature:riwo.http.request.options -->

返回对请求选项的只读引用。这里看到的是该对象所设置的覆盖值，客户端发送时才将其与默认值合并。

#### `set_proxy()` <a name="set-proxy"></a>

<!-- signature:riwo.http.request.set-proxy -->

覆盖此请求的客户端代理策略。代理示例用此成员指定 HTTP 正向代理。[代理示例](proxy-client-example.md)

#### `set_redirects()` <a name="set-redirects"></a>

<!-- signature:riwo.http.request.set-redirects -->

覆盖重定向策略。将 `redirect_policy::max_redirects` 设为 `0`，可由应用自行处理重定向。默认客户端最多跟随五次重定向，并禁止从 HTTPS 降级到 HTTP。

#### `set_retries()` <a name="set-retries"></a>

<!-- signature:riwo.http.request.set-retries -->

覆盖重试策略。`retry_policy::max_attempts` 包含第一次尝试。默认客户端对符合重试条件的幂等请求最多尝试两次，并禁用非幂等请求的重试。

#### `set_auto_decompression()` <a name="set-auto-decompression"></a>

<!-- signature:riwo.http.request.set-auto-decompression -->

覆盖响应正文的自动解压设置。省略参数时启用自动解压。解码需要 HTTP 构建启用相应的编解码支持。[HTTP 模块](../modules/http-index.md)

#### `on_upload_progress()` <a name="on-upload-progress"></a>

<!-- signature:riwo.http.request.on-upload-progress -->

注册上传进度回调，接收已传输字节数和总字节数。长度未知时，总字节数为 `0`。请让按引用捕获的对象保持有效，直到客户端操作完成。

#### `on_download_progress()` <a name="on-download-progress"></a>

<!-- signature:riwo.http.request.on-download-progress -->

注册响应正文的下载进度回调，参数同样是已传输和总字节数。`send()` 返回响应头后，调用者读取正文时仍可能触发回调。请让按引用捕获的对象保持有效，直到正文读取完成。[文件传输示例](client-file-example.md)

### 协议选项 <a name="protocol-options"></a>

#### `set_connect_protocol()` <a name="set-connect-protocol"></a>

<!-- signature:riwo.http.request.set-connect-protocol -->

为扩展 `CONNECT` 请求记录协议名。请求方法必须为 `CONNECT`，协议名不能为空。实际交换需要传输协议和对端支持扩展 CONNECT。

#### `connect_protocol()` <a name="connect-protocol"></a>

<!-- signature:riwo.http.request.connect-protocol -->

按值返回可选的扩展 CONNECT 协议名。

#### `set_upgrade_protocol()` <a name="set-upgrade-protocol"></a>

<!-- signature:riwo.http.request.set-upgrade-protocol -->

为 HTTP Upgrade 请求记录非空的协议名。协议协商在提交请求后进行。

#### `upgrade_protocol()` <a name="upgrade-protocol"></a>

<!-- signature:riwo.http.request.upgrade-protocol -->

按值返回可选的 Upgrade 协议名。

## 详细说明 <a name="behavior"></a>

需要逐块读取响应正文时调用 `send()`。希望在限定大小的缓冲区中接收完整正文时调用 `fetch()`。两个操作都按值接收请求，因此提交已有请求对象时使用 `std::move(request)`。

对于字符串字面量或其他存储稳定的缓冲区，可用 `set_body()`。动态生成的正文如果可能提前离开作用域，可将字节复制到 `memory_body_source`，再用 `set_source()` 设置正文。上传大文件时，用 `set_file()` 分块读取，无需把整个文件载入内存。

### 发送 POST 请求 <a name="send-post"></a>

客户端示例向本地服务端的 `/echo` 路由发送文本。示例设置 `Content-Type` 并附加字符串字面量作为正文，然后将 POST 请求移动给 `fetch()`，读取服务端回显的字节。第二个请求演示如何读取流式响应及其尾部字段。[构建并运行客户端示例](client-example.md)

<!-- snippet:http.client.buffered-and-streaming -->
[`examples/http/client.cpp`](../../../../examples/http/client.cpp)
<!-- /snippet -->

### 重定向、重试与正文重放 <a name="retry-and-redirect"></a>

客户端处理带有 `Location` 的 `301`、`302`、`303`、`307` 和 `308` 重定向。遇到 `301` 或 `302` 时，它会将 POST 改成 GET。遇到 `303` 时，它会将 HEAD 以外的请求改成 GET。这些转换会舍弃正文。重定向保留正文时，正文源必须支持重放。缓冲区正文会直接复用，因此在整个操作期间都要保持底层存储有效。跟随跨源重定向时，客户端会移除请求中提供的 `Authorization`、`Proxy-Authorization` 和 `Cookie` 请求头。

重试策略只适用于满足条件的失败。如果传输状态为 `request_delivery::possibly_processed`，对端可能已经处理过请求，客户端不会自动重试。正文源必须报告支持重放，客户端才会重试该正文。缓冲区正文会使用同一段借用字节重新发送，因此所有尝试期间都要保持底层存储有效。例如，只能读取一次的流可以从 `replayable()` 返回 `false`，表示无法重新生成已经读过的字节。

## 错误处理 <a name="errors"></a>

如果请求方法不是 CONNECT 或协议名为空，`set_connect_protocol()` 会抛出 `riwo::invalid_argument`。`set_upgrade_protocol()` 接收空协议名时也会抛出该异常。尚未配置正文的请求在设置非空尾部字段时，`set_trailers()` 同样会抛出该异常。

提交后的 URL、文件、协议及传输错误由 `send()` 或 `fetch()` 的完成令牌报告。同步操作可传入 `error_code` 左值显式检查错误。操作成功后，检查响应状态以处理 `404` 等 HTTP 响应。[HTTP 错误](protocol-api.md#errc)

## 相关文档 <a name="related"></a>

- [`riwo::http::basic_client`](basic-client.md#client)
- [`riwo::http::basic_reply`](basic-reply.md#reply)
- [构建第一个 HTTP 客户端](first-client.md)
- [HTTP 客户端文件传输示例](client-file-example.md)
