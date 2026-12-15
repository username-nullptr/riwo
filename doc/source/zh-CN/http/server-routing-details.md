## 头文件和 CMake {#header-and-cmake}

按所用的接口包含下列头文件。

- `<riwo/http/server/router.h>`
- `<riwo/http/server/middleware.h>`
- `<riwo/http/server/file.h>`

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 使用约定 {#behavior}

`route_pattern::match()` 匹配请求路径并产生参数和排序信息。中间件可在请求处理前后运行，并通过 `exception()` 报告是否已处理异常。文件响应根据请求元数据选择普通、条件或字节范围结果。`file_response_source::response()` 单独返回响应头，消息体字节由读取操作提供。

## 公开声明 {#declarations}

### `file_response_options` {#members-file-response-options}

#### `riwo::http::file_response_options::content_type` {#runtime-server-file-file-response-options-content-type}

{{signature:riwo.http.runtime.server-file.file-response-options-content-type}}

文件响应的可选 Content-Type 覆盖值。

#### `riwo::http::file_response_options::content_disposition` {#runtime-server-file-file-response-options-content-disposition}

{{signature:riwo.http.runtime.server-file.file-response-options-content-disposition}}

文件响应的可选 Content-Disposition 头。

#### `riwo::http::file_response_options::cache_control` {#runtime-server-file-file-response-options-cache-control}

{{signature:riwo.http.runtime.server-file.file-response-options-cache-control}}

文件响应的可选 Cache-Control 头。

#### `riwo::http::file_response_options::max_ranges` {#runtime-server-file-file-response-options-max-ranges}

{{signature:riwo.http.runtime.server-file.file-response-options-max-ranges}}

范围响应所接受的字节区间数量上限。

#### `riwo::http::file_response_options::max_range_overhead` {#runtime-server-file-file-response-options-max-range-overhead}

{{signature:riwo.http.runtime.server-file.file-response-options-max-range-overhead}}

评估范围响应时允许的额外字节上限。

### `file_response_source` {#members-file-response-source}

#### `riwo::http::file_response_source::file_response_source` {#runtime-server-file-file-response-source}

{{signature:riwo.http.runtime.server-file.file-response-source}}

结合路径与请求头构造文件响应，并按给定选项应用条件与 Range 语义。

#### `riwo::http::file_response_source::~file_response_source` {#runtime-server-file-file-response-source-destroy-file-response-source}

{{signature:riwo.http.runtime.server-file.file-response-source-destroy-file-response-source}}

释放自有文件资源。应在析构前调用 finish() 观察可能延迟出现的文件错误。

#### `riwo::http::file_response_source::file_response_source` {#runtime-server-file-file-response-source-2}

{{signature:riwo.http.runtime.server-file.file-response-source-2}}

将源对象持有的状态与资源转移到目标对象。

#### `riwo::http::file_response_source::operator =` {#runtime-server-file-file-response-source-operator-assign}

{{signature:riwo.http.runtime.server-file.file-response-source-operator-assign}}

将源对象持有的状态与资源转移到目标对象。

#### `riwo::http::file_response_source::read_some` {#runtime-server-file-file-response-source-read-some}

{{signature:riwo.http.runtime.server-file.file-response-source-read-some}}

读取所选表示形式的下一段字节，适用时包括 multipart 边界。

#### `riwo::http::file_response_source::read_some` {#runtime-server-file-file-response-source-read-some-2}

{{signature:riwo.http.runtime.server-file.file-response-source-read-some-2}}

读取所选表示形式的下一段字节，适用时包括 multipart 边界。操作由给定回调报告完成。

#### `riwo::http::file_response_source::finish` {#runtime-server-file-file-response-source-finish}

{{signature:riwo.http.runtime.server-file.file-response-source-finish}}

结束响应数据源，若有待报告的文件错误则返回。

#### `riwo::http::file_response_source::finish` {#runtime-server-file-file-response-source-finish-2}

{{signature:riwo.http.runtime.server-file.file-response-source-finish-2}}

结束响应数据源，若有待报告的文件错误则返回。操作由给定回调报告完成。

#### `riwo::http::file_response_source::rewind` {#runtime-server-file-file-response-source-rewind}

{{signature:riwo.http.runtime.server-file.file-response-source-rewind}}

尝试将所选表示形式重置到起始位置以便重放。操作由给定回调报告完成。

#### `riwo::http::file_response_source::cancel` {#runtime-server-file-file-response-source-cancel}

{{signature:riwo.http.runtime.server-file.file-response-source-cancel}}

取消从该文件数据源读取。

#### `riwo::http::file_response_source::response` {#runtime-server-file-file-response-source-response}

{{signature:riwo.http.runtime.server-file.file-response-source-response}}

返回借用的响应头，包含为请求选出的状态和头字段。

#### `riwo::http::file_response_source::has_body` {#runtime-server-file-file-response-source-has-body}

{{signature:riwo.http.runtime.server-file.file-response-source-has-body}}

报告计划的响应是否包含要传输的消息体。

#### `riwo::http::file_response_source::size` {#runtime-server-file-file-response-source-size}

{{signature:riwo.http.runtime.server-file.file-response-source-size}}

已知时返回计划发送的消息体大小。

#### `riwo::http::file_response_source::replayable` {#runtime-server-file-file-response-source-replayable}

{{signature:riwo.http.runtime.server-file.file-response-source-replayable}}

报告所选文件响应能否从开头再次读取。

### `basic_middleware` {#members-basic-middleware}

#### `riwo::http::basic_middleware::executor_type` {#runtime-server-middleware-basic-middleware-executor-type}

{{signature:riwo.http.runtime.server-middleware.basic-middleware-executor-type}}

表示此接口使用的执行器类型。

#### `riwo::http::basic_middleware::executor_t` {#runtime-server-middleware-basic-middleware-executor-t}

{{signature:riwo.http.runtime.server-middleware.basic-middleware-executor-t}}

executor_type 的别名。

#### `riwo::http::basic_middleware::exchange_t` {#runtime-server-middleware-basic-middleware-exchange-t}

{{signature:riwo.http.runtime.server-middleware.basic-middleware-exchange-t}}

表示传给请求回调的服务端交换类型。

#### `riwo::http::basic_middleware::ptr_t` {#runtime-server-middleware-basic-middleware-ptr-t}

{{signature:riwo.http.runtime.server-middleware.basic-middleware-ptr-t}}

`std::shared_ptr<basic_middleware>` 的共享所有权别名。保留该指针可维持所引用对象的有效期。

#### `riwo::http::basic_middleware::basic_middleware` {#runtime-server-middleware-basic-middleware}

{{signature:riwo.http.runtime.server-middleware.basic-middleware}}

按默认状态初始化 basic_middleware 对象。

#### `riwo::http::basic_middleware::~basic_middleware` {#runtime-server-middleware-basic-middleware-destroy-basic-middleware}

{{signature:riwo.http.runtime.server-middleware.basic-middleware-destroy-basic-middleware}}

按 basic_middleware 的所有权契约释放对象持有的资源。

#### `riwo::http::basic_middleware::exception` {#runtime-server-middleware-basic-middleware-exception}

{{signature:riwo.http.runtime.server-middleware.basic-middleware-exception}}

服务发生异常时调用。返回 true 表示中间件已经处理异常，默认实现返回 false。

### `basic_controller` {#members-basic-controller}

#### `riwo::http::basic_controller::exchange_t` {#runtime-server-middleware-basic-controller-exchange-t}

{{signature:riwo.http.runtime.server-middleware.basic-controller-exchange-t}}

表示传给请求回调的服务端交换类型。

#### `riwo::http::basic_controller::ptr_t` {#runtime-server-middleware-basic-controller-ptr-t}

{{signature:riwo.http.runtime.server-middleware.basic-controller-ptr-t}}

`std::shared_ptr<basic_controller>` 的共享所有权别名。保留该指针可维持所引用对象的有效期。

#### `riwo::http::basic_controller::service` {#runtime-server-middleware-basic-controller-service}

{{signature:riwo.http.runtime.server-middleware.basic-controller-service}}

实现此协程以处理已注册控制器路由上的请求。

### 公开类型与自由函数 {#members-types-and-free-functions}

#### `riwo::http::basic_aop` {#runtime-server-middleware-basic-aop}

{{signature:riwo.http.runtime.server-middleware.basic-aop}}

此接口中 `basic_middleware<Exec>` 的别名。

#### `riwo::http::basic_ctrlr_aop` {#runtime-server-middleware-basic-ctrlr-aop}

{{signature:riwo.http.runtime.server-middleware.basic-ctrlr-aop}}

此接口中 `basic_controller<Exec>` 的别名。

#### `riwo::http::middleware` {#runtime-server-middleware-middleware}

{{signature:riwo.http.runtime.server-middleware.middleware}}

使用默认执行器特化的 `basic_middleware`。

#### `riwo::http::middleware_ptr_t` {#runtime-server-middleware-middleware-ptr-t}

{{signature:riwo.http.runtime.server-middleware.middleware-ptr-t}}

`middleware::ptr_t` 的共享所有权别名。保留该指针可维持所引用对象的有效期。

#### `riwo::http::controller` {#runtime-server-middleware-controller}

{{signature:riwo.http.runtime.server-middleware.controller}}

使用默认执行器特化的 `basic_controller`。

#### `riwo::http::controller_ptr_t` {#runtime-server-middleware-controller-ptr-t}

{{signature:riwo.http.runtime.server-middleware.controller-ptr-t}}

`controller::ptr_t` 的共享所有权别名。保留该指针可维持所引用对象的有效期。

#### `riwo::http::aop` {#runtime-server-middleware-aop}

{{signature:riwo.http.runtime.server-middleware.aop}}

此接口中 `middleware` 的别名。

#### `riwo::http::aop_ptr_t` {#runtime-server-middleware-aop-ptr-t}

{{signature:riwo.http.runtime.server-middleware.aop-ptr-t}}

`middleware_ptr_t` 的共享所有权别名。保留该指针可维持所引用对象的有效期。

#### `riwo::http::ctrlr_aop` {#runtime-server-middleware-ctrlr-aop}

{{signature:riwo.http.runtime.server-middleware.ctrlr-aop}}

此接口中 `controller` 的别名。

#### `riwo::http::ctrlr_aop_ptr_t` {#runtime-server-middleware-ctrlr-aop-ptr-t}

{{signature:riwo.http.runtime.server-middleware.ctrlr-aop-ptr-t}}

`controller_ptr_t` 的共享所有权别名。保留该指针可维持所引用对象的有效期。

### 概念约束 {#members-concept-constraints}

#### `riwo::http::concepts::middleware_list` {#runtime-server-middleware-concepts-middleware-list}

{{signature:riwo.http.runtime.server-middleware.concepts-middleware-list}}

要求每个中间件参数都能转换成对应执行器特化的共享指针。

### `route_match` {#members-route-match}

#### `riwo::http::route_match::path_parameters` {#runtime-server-router-route-match-path-parameters}

{{signature:riwo.http.runtime.server-router.route-match-path-parameters}}

包含模式匹配提取出的具名参数。

#### `riwo::http::route_match::specificity` {#runtime-server-router-route-match-specificity}

{{signature:riwo.http.runtime.server-router.route-match-specificity}}

用于在多个匹配路由之间选择的具体程度评分。

#### `riwo::http::route_match::wildcard_rank` {#runtime-server-router-route-match-wildcard-rank}

{{signature:riwo.http.runtime.server-router.route-match-wildcard-rank}}

从通配符匹配得到的排序信息。

### `route_pattern` {#members-route-pattern}

#### `riwo::http::route_pattern::route_pattern` {#runtime-server-router-route-pattern}

{{signature:riwo.http.runtime.server-router.route-pattern}}

保存并解析给定路由模式。具名参数语法无效时可能构造失败。

#### `riwo::http::route_pattern::~route_pattern` {#runtime-server-router-route-pattern-destroy-route-pattern}

{{signature:riwo.http.runtime.server-router.route-pattern-destroy-route-pattern}}

按 route_pattern 的所有权契约释放对象持有的资源。

#### `riwo::http::route_pattern::route_pattern` {#runtime-server-router-route-pattern-2}

{{signature:riwo.http.runtime.server-router.route-pattern-2}}

复制给定对象及其状态。

#### `riwo::http::route_pattern::operator =` {#runtime-server-router-route-pattern-operator-assign}

{{signature:riwo.http.runtime.server-router.route-pattern-operator-assign}}

将另一个对象的状态复制到当前对象。

#### `riwo::http::route_pattern::route_pattern` {#runtime-server-router-route-pattern-3}

{{signature:riwo.http.runtime.server-router.route-pattern-3}}

将源对象持有的状态与资源转移到目标对象。

#### `riwo::http::route_pattern::operator =` {#runtime-server-router-route-pattern-operator-assign-2}

{{signature:riwo.http.runtime.server-router.route-pattern-operator-assign-2}}

将源对象持有的状态与资源转移到目标对象。

#### `riwo::http::route_pattern::text` {#runtime-server-router-route-pattern-text}

{{signature:riwo.http.runtime.server-router.route-pattern-text}}

返回借用的已存路由模式视图。

#### `riwo::http::route_pattern::exact` {#runtime-server-router-route-pattern-exact}

{{signature:riwo.http.runtime.server-router.route-pattern-exact}}

模式不含通配符或具名路径参数时为 true。

## 错误与生命周期 {#errors}

路由模式有误时可能在构造阶段失败。文件响应可能返回没有消息体的状态。包含消息体时，检查 `read_some()` 与 `finish()` 报告的错误，并保持输出缓冲区有效直至异步操作完成。

## 相关页面 {#related}

- {{page:api.http.server-routing}}
- {{page:api.http.server}}
- {{page:http.example.server-file}}
- {{page:http.example.server-aop}}
