## 概述 <a name="overview"></a>

HTTP 服务端根据请求方法和路径匹配路由，再通过请求交换对象运行处理器。本页介绍路由模式、中间件、服务端策略和文件响应。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/http/server.h>` 并链接 `Riwo::http`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 行为 <a name="behavior"></a>

## 声明 <a name="declarations"></a>

以下条目说明路由匹配、中间件、服务端策略和文件响应声明。

## 路由模式 <a name="patterns"></a>

### `riwo::http::route_pattern` <a name="route-pattern"></a>

<!-- signature:riwo.http.route-pattern -->

编译路径模式以供重复匹配。匹配只检查路径，不检查查询字符串。字面路由优先于模式路由。`*` 匹配零个或多个路径字符，`?` 匹配一个字符，`{name}` 捕获一个非空路径段。该类型可复制和移动。模式无效时构造会抛出 `riwo::invalid_argument`。

### `route_pattern::match()` <a name="route-match"></a>

<!-- signature:riwo.http.route-pattern.match -->

路径不匹配时返回空 optional。匹配成功时，`route_match` 包含具名路径参数和 specificity 分值。两个模式的 specificity 相同时，`wildcard_rank` 较小者优先。返回的参数视图引用匹配结果中的数据，不应比匹配结果活得更久。

### `route_match` <a name="route-match-type"></a>

<!-- signature:riwo.http.route-match -->

包含捕获到的 `path_parameters`、模式 `specificity` 和用于排列同等 specificity 模式的 `wildcard_rank`。

## 中间件与 controller <a name="middleware"></a>

### `riwo::http::basic_middleware` <a name="middleware-type"></a>

<!-- signature:riwo.http.middleware -->

继承此类型，可在请求处理器前后执行异步工作。`before()` 在剩余中间件链和处理器之前运行。返回 `true` 表示中间件已完成交换，后续链和处理器不再运行。处理器之后运行 `after()`；处理器抛出异常时运行 `exception()`。当前分发器会等待 `after()` 完成，但忽略它的布尔返回值。中间件实例通过 `shared_ptr` 共享，应满足服务执行器下的并发使用要求。

### `basic_middleware::before()` <a name="middleware-before"></a>

<!-- signature:riwo.http.middleware.before -->

生成响应并短路请求时返回 `true`。返回 `false` 则继续运行下一个中间件或处理器。

### `basic_middleware::after()` <a name="middleware-after"></a>

<!-- signature:riwo.http.middleware.after -->

在处理器成功运行后调用。分发器会等待该钩子完成，但忽略其布尔返回值。可用它执行清理、指标记录等不会替换响应的后处理。

### `riwo::http::basic_controller` <a name="controller"></a>

<!-- signature:riwo.http.controller -->

继承 `basic_controller` 并实现 `service(exchange)`，即可组合中间件钩子和必需的异步服务处理器。在需要共享此行为的路由上注册 controller。

## 服务端策略与文件响应 <a name="server-policy"></a>

### `riwo::http::server_config` <a name="server-config"></a>

<!-- signature:riwo.http.server-config -->

配置协议支持、请求限制、超时、会话、默认响应、压缩、资源根目录和 HTTP/1 流水线。默认响应默认启用；编译环境支持 gzip 时默认启用压缩。只有启用 `RIWO_HTTP_HTTP2_SUPPORT` 时才包含 HTTP/2 配置字段。

### `riwo::http::file_response_options` <a name="file-response-options"></a>

<!-- signature:riwo.http.file-response-options -->

为文件响应覆盖 content type、content disposition 和 cache control。`max_ranges` 限制请求的字节范围数量，`max_range_overhead` 限制 multipart ranges 产生的额外发送字节数。

### `riwo::http::file_response_source` <a name="file-response-source"></a>

<!-- signature:riwo.http.file-response-source -->

根据路径和请求头构造响应 source。生成的响应头会处理条件请求和字节范围。使用 `response()` 检查生成的状态与响应头，再通过常规响应 API 发送 source。对于不应包含响应体的响应，`has_body()` 返回假。该 source 只能移动；如果底层文件仍可读取，则可以 rewind 以支持重试。

### `basic_server_exchange::respond_file()` <a name="respond-file"></a>

<!-- signature:riwo.http.server-exchange.respond-file -->

将文件作为响应体流式发送，并应用指定的文件响应选项。操作会持有路径和选项。文件访问、响应 framing 或传输失败会通过完成令牌报告。传输过程中可取消 exchange。

## 错误 <a name="errors"></a>

路由处理器失败时，会通过服务端请求操作报告错误。文件响应也可能在打开或读取目标文件时失败。

## 相关页面 <a name="related"></a>

- [HTTP 请求处理与响应](server-api.md)
- [HTTP 消息体读取、写入与文件适配器](body-api.md)
- [HTTP 服务端示例](server-example.md)
- [HTTP 中间件与 controller 示例](server-aop-example.md)
- [HTTP 服务端文件示例](server-file-example.md)
