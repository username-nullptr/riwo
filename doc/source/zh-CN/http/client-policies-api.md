`client_config` 用于设置 HTTP 客户端的默认策略。单个请求可以覆盖代理、重定向、重试和自动解压缩设置。

## 头文件和 CMake <a name="header-and-cmake"></a>

策略类型声明在 `<riwo/http/client/config.h>`，单次请求选项声明在 `<riwo/http/client/request.h>`。链接 HTTP 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 声明 <a name="declarations"></a>

以下章节介绍客户端默认策略、单次请求覆盖选项和传输进度回调。

## 客户端默认策略 <a name="client-defaults"></a>

#### `riwo::http::client_config` <a name="client-config"></a>

`<riwo/http/client/config.h>`

<!-- signature:riwo.http.client-config -->

汇集客户端请求、响应处理及连接管理的默认设置。

#### `riwo::http::client_config::protocols` <a name="client-config-protocols"></a>

<!-- signature:riwo.http.client-config.protocols -->

设置 HTTP 版本要求及协商优先顺序。

#### `riwo::http::client_config::proxy` <a name="client-config-proxy"></a>

<!-- signature:riwo.http.client-config.proxy -->

提供代理选择、绕过和认证的默认设置。

#### `riwo::http::client_config::tls` <a name="client-config-tls"></a>

<!-- signature:riwo.http.client-config.tls -->

为 TLS 连接设置默认的对端验证及信任策略。

#### `riwo::http::client_config::timeout` <a name="client-config-timeout"></a>

<!-- signature:riwo.http.client-config.timeout -->

为客户端操作提供连接与 I/O 超时设置。

#### `riwo::http::client_config::pool` <a name="client-config-pool"></a>

<!-- signature:riwo.http.client-config.pool -->

设置连接池的会话容量、等待者容量及空闲连接保留时间。

#### `riwo::http::client_config::redirects` <a name="client-config-redirects"></a>

<!-- signature:riwo.http.client-config.redirects -->

控制未指定重定向覆盖项的请求是否自动跟随重定向。

#### `riwo::http::client_config::retries` <a name="client-config-retries"></a>

<!-- signature:riwo.http.client-config.retries -->

设置传输重试的默认次数上限与适用的请求方法。

#### `riwo::http::client_config::cookies` <a name="client-config-cookies"></a>

<!-- signature:riwo.http.client-config.cookies -->

控制 Cookie 的自动存储与选择，也可提供共享 jar。

#### `riwo::http::client_config::reply_limits` <a name="client-config-reply-limits"></a>

<!-- signature:riwo.http.client-config.reply-limits -->

限制传入响应的解析范围与消息体大小。

#### `riwo::http::client_config::h2` <a name="client-config-h2"></a>

<!-- signature:riwo.http.client-config.h2 -->

构建启用 HTTP/2 时，用于设置其专用会话参数。

#### `riwo::http::client_config::auto_decompression` <a name="client-config-auto-decompression"></a>

<!-- signature:riwo.http.client-config.auto-decompression -->

将 `client_config` 传给 `basic_client` 构造函数或 `set_config()`。该配置汇总协议协商、代理和 TLS 策略、超时、连接池、重定向、重试、Cookie 和响应限制。启用 HTTP/2 构建支持时才包含 `h2` 字段。`auto_decompression` 默认值为 `true`。

`basic_client::config()` 返回配置副本。修改副本后调用 `set_config()` 应用新的默认值。请求发起时会采用当时生效的策略。需要确定行为时，应在启动请求前完成配置。

#### `riwo::http::pool_config` <a name="pool-config"></a>

`<riwo/http/client/config.h>`

<!-- signature:riwo.http.pool-config -->

配置可复用客户端会话的容量及空闲过期条件。

#### `riwo::http::pool_config::max_sessions_per_origin` <a name="pool-config-max-sessions-per-origin"></a>

<!-- signature:riwo.http.pool-config.max-sessions-per-origin -->

限制单个源的连接池会话数，默认为四个。

#### `riwo::http::pool_config::max_waiters_per_origin` <a name="pool-config-max-waiters-per-origin"></a>

<!-- signature:riwo.http.pool-config.max-waiters-per-origin -->

限制单个源因会话容量不足而排队的请求数。

#### `riwo::http::pool_config::idle_timeout` <a name="pool-config-idle-timeout"></a>

<!-- signature:riwo.http.pool-config.idle-timeout -->

客户端连接池按 origin 分区。`max_sessions_per_origin` 限制同一 origin 的活动会话和连接中会话数量，默认值为 4。`max_waiters_per_origin` 限制等待会话的请求数，默认值为 1024。会话数量上限为 0 时禁用连接池会话。`idle_timeout` 控制空闲会话保留时间，默认值为 60 秒。等待连接池的最长时间由 `timeout_policy::pool_wait` 单独限制。

复用同一个客户端即可复用其连接池。替换客户端配置会重建内部请求状态，其中包括内部连接池。多个客户端需要共享连接时，应使用同一个外部管理的 session，而不是依赖各自的内部池。

#### `riwo::http::redirect_policy` <a name="redirect-policy"></a>

`<riwo/http/client/config.h>`

<!-- signature:riwo.http.redirect-policy -->

设置重定向次数上限及是否允许从 HTTPS 降级到 HTTP。

#### `riwo::http::redirect_policy::max_redirects` <a name="redirect-policy-max-redirects"></a>

<!-- signature:riwo.http.redirect-policy.max-redirects -->

限制每个请求跟随的重定向次数，零表示不跟随。

#### `riwo::http::redirect_policy::allow_https_to_http` <a name="redirect-policy-allow-https-to-http"></a>

<!-- signature:riwo.http.redirect-policy.allow-https-to-http -->

默认最多跟随 5 次重定向。存在 `Location` 时，客户端会处理状态码 301、302、303、307 和 308。303 会把非 HEAD 请求改为 GET。301 或 302 会把 POST 改为 GET。307 和 308 保留原方法和请求体。重发请求体要求 body source 可重放。跨 origin 跳转时会移除转发的认证头。默认拒绝从 HTTPS 降级到 HTTP，只有设置 `allow_https_to_http` 后才允许。

#### `riwo::http::retry_policy` <a name="retry-policy"></a>

`<riwo/http/client/config.h>`

<!-- signature:riwo.http.retry-policy -->

控制传输失败后的总尝试次数与可重试请求方法。

#### `riwo::http::retry_policy::max_attempts` <a name="retry-policy-max-attempts"></a>

<!-- signature:riwo.http.retry-policy.max-attempts -->

限制总尝试次数，包含最初的请求。

#### `riwo::http::retry_policy::retry_idempotent` <a name="retry-policy-retry-idempotent"></a>

<!-- signature:riwo.http.retry-policy.retry-idempotent -->

允许重试符合条件的幂等请求，仍须满足投递状态与消息体可重放条件。

#### `riwo::http::retry_policy::retry_non_idempotent` <a name="retry-policy-retry-non-idempotent"></a>

<!-- signature:riwo.http.retry-policy.retry-non-idempotent -->

`max_attempts` 表示总尝试次数，包含首次请求，默认值为 2。默认允许重试幂等方法。其他方法只有在 `retry_non_idempotent = true` 时才允许重试。只有在上一次尝试可以确定未被处理时，客户端才会重试。带有请求体 source 的请求还要求 source 可重放。这些检查用于避免在投递结果未知时自动重复请求。

## 单次请求选项 <a name="request-options"></a>

使用 `request_options` 为本次请求覆盖客户端策略，后续请求仍可沿用客户端默认值。

### `riwo::http::request_options` <a name="request-options-type"></a>

`<riwo/http/client/request.h>`

<!-- signature:riwo.http.request-options -->

保存单次请求的策略覆盖项与观察器。未设置的可选覆盖项沿用客户端配置。

#### `riwo::http::request_options::proxy` <a name="request-options-proxy"></a>

<!-- signature:riwo.http.request-options.proxy -->

已设置时，覆盖本次请求使用的客户端代理策略。

#### `riwo::http::request_options::redirects` <a name="request-options-redirects"></a>

<!-- signature:riwo.http.request-options.redirects -->

已设置时，覆盖本次请求的自动重定向策略。

#### `riwo::http::request_options::retries` <a name="request-options-retries"></a>

<!-- signature:riwo.http.request-options.retries -->

已设置时，覆盖本次请求的传输重试策略。

#### `riwo::http::request_options::auto_decompression` <a name="request-options-auto-decompression"></a>

<!-- signature:riwo.http.request-options.auto-decompression -->

已设置时，控制本次请求是否自动解压响应体。

#### `riwo::http::request_options::upload_progress` <a name="request-options-upload-progress"></a>

<!-- signature:riwo.http.request-options.upload-progress -->

请求体字节传输时通知的回调。消息体长度未知时，总量可以为空。

#### `riwo::http::request_options::download_progress` <a name="request-options-download-progress"></a>

<!-- signature:riwo.http.request-options.download-progress -->

带值的可选策略覆盖对应客户端默认值。未设置的选项继承自 `client_config`。进度回调只属于当前请求，并在操作启动时复制到请求状态中。回调捕获的对象需要存活到请求完成。

`request::set_options()` 会整体替换选项对象。`set_proxy()`、`set_redirects()`、`set_retries()` 和 `set_auto_decompression()` 等便捷成员只更新对应选项。`on_upload_progress()` 与 `on_download_progress()` 设置进度回调，不影响其他选项。

#### `riwo::http::progress_observer` <a name="progress-observer"></a>

`<riwo/http/client/request.h>`

<!-- signature:riwo.http.progress-observer -->

回调参数分别是已传输字节数和总长度。总长度为 0 表示长度未知。重定向或重试可能开启新的传输尝试，因此进度值按当前尝试计算。回调可能随着数据块传输而频繁调用，应避免执行耗时工作。

## 行为 <a name="behavior"></a>

对客户端中大多数请求通用的策略放入客户端配置。依赖具体 URL、请求体或用户操作的差异放入 `request_options`。例如，某个下载请求可以提高响应体上限、关闭自动解压缩并注册下载进度回调，同时不改变其他请求的默认配置。

```cpp
#include <riwo/http/client.h>
#include <cstdint>
#include <iostream>
#include <utility>

int main()
{
	riwo::http::client client;
	riwo::url url {"https://example.com/download"};
	riwo::http::request request {riwo::http::method::get, url};
	riwo::http::request_options options;
	options.redirects = riwo::http::redirect_policy {.max_redirects = 2};
	options.download_progress = [](uint64_t transferred, uint64_t total) {
		std::cout << transferred << " / " << total << '\n';
	};
	request.set_options(std::move(options));
	auto reply = client.send(std::move(request));
	if( reply.status().code() >= 400 )
		std::cerr << "HTTP status: " << reply.status().code() << '\n';
}
```

同步调用在操作失败时抛出 `riwo::system_error`。异步调用可以传入 `riwo::use_awaitable` 或完成处理器，并保持客户端执行器持续运行直到操作完成。收到 HTTP 错误状态仍然表示 HTTP 交换成功，需要单独检查 `reply.status()`。

## 错误 <a name="errors"></a>

传输、超时、TLS、协议和响应体限制失败都会作为操作错误报告。同步 token 通过抛出 `riwo::system_error` 报告，异步 token 则通过完成结果传递错误。重定向次数耗尽、需要重发但请求体不可重放、连接池等待超时也可能使操作失败。404 或 503 等 HTTP 状态属于响应数据，应通过 `reply.status()` 检查。

## 相关页面 <a name="related"></a>

- [`riwo::http::basic_client`](basic-client.md#client)
- [`riwo::http::request`](request.md#request)
- [`riwo::http::basic_reply`](basic-reply.md#reply)
- [HTTP Cookie 与 Cookie jar](cookies-api.md)
- [HTTP 传输层、会话与交换对象](transport-session-api.md)
