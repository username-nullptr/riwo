HTTP 客户端可以存储响应中的 `Set-Cookie` 字段，并为后续请求筛选匹配的 Cookie。Cookie jar 是线程安全的内存存储，可通过 `std::shared_ptr` 在多个客户端之间共享。

## 头文件和 CMake <a name="header-and-cmake"></a>

Cookie jar 声明在 `<riwo/http/client/cookie_jar.h>`，Cookie 值与序列化函数声明在 `<riwo/http/protocol/cookie.h>`。链接 HTTP 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 声明 <a name="declarations"></a>

以下参考内容覆盖 Cookie 值类型、解析与序列化、内存 Cookie jar 和 HTTP 客户端集成。

## Cookie 值 <a name="cookie-values"></a>

### `riwo::http::cookie_pair` 和 `cookie_extension` <a name="cookie-value-types"></a>

#### `riwo::http::cookie_pair` <a name="cookie-pair"></a>

<!-- signature:riwo.http.cookie-pair -->

保存 HTTP Cookie 请求头中的一个名称和值。

#### `riwo::http::cookie_extension` <a name="cookie-extension"></a>

<!-- signature:riwo.http.cookie-extension -->

表示额外的 Set-Cookie 属性及其可选值。

#### `riwo::http::cookie_pair::name` <a name="cookie-pair-name"></a>

<!-- signature:riwo.http.cookie-pair.name -->

在 Cookie 字段中写在等号前的名称。

#### `riwo::http::cookie_pair::value` <a name="cookie-pair-value"></a>

<!-- signature:riwo.http.cookie-pair.value -->

在名称及等号之后序列化的值。

#### `riwo::http::cookie_extension::name` <a name="cookie-extension-name"></a>

<!-- signature:riwo.http.cookie-extension.name -->

写作扩展属性名称的标记。

#### `riwo::http::cookie_extension::value` <a name="cookie-extension-value"></a>

<!-- signature:riwo.http.cookie-extension.value -->

`cookie_pair` 拥有一个请求 Cookie 的名称和值。`cookie_extension` 拥有一个属性名和可选属性值，用于表示 `response_cookie` 未建模的 Cookie 属性。

#### `riwo::http::response_cookie` <a name="response-cookie"></a>

`<riwo/http/protocol/cookie.h>`

<!-- signature:riwo.http.response-cookie -->

表示尚未由 jar 解析域、路径与有效期的单个 Set-Cookie 响应字段。

#### `riwo::http::response_cookie::name` <a name="response-cookie-name"></a>

<!-- signature:riwo.http.response-cookie.name -->

Set-Cookie 名值对发送的 Cookie 标识符。

#### `riwo::http::response_cookie::value` <a name="response-cookie-value"></a>

<!-- signature:riwo.http.response-cookie.value -->

Set-Cookie 名值对发送的负载。

#### `riwo::http::response_cookie::domain` <a name="response-cookie-domain"></a>

<!-- signature:riwo.http.response-cookie.domain -->

可选的 Domain 属性。缺省时，jar 将作用域限制为来源主机。

#### `riwo::http::response_cookie::path` <a name="response-cookie-path"></a>

<!-- signature:riwo.http.response-cookie.path -->

可选的 Path 属性。省略时，jar 根据来源路径确定作用域。

#### `riwo::http::response_cookie::expires` <a name="response-cookie-expires"></a>

<!-- signature:riwo.http.response-cookie.expires -->

可选的绝对过期时间。存储时优先使用给定的 Max-Age。

#### `riwo::http::response_cookie::max_age` <a name="response-cookie-max-age"></a>

<!-- signature:riwo.http.response-cookie.max-age -->

以秒为单位的可选相对有效期。值不大于零时移除匹配的已存 Cookie。

#### `riwo::http::response_cookie::same_site` <a name="response-cookie-same-site"></a>

<!-- signature:riwo.http.response-cookie.same-site -->

设置序列化时写出的 SameSite 属性。unspecified 表示省略。

#### `riwo::http::response_cookie::secure` <a name="response-cookie-secure"></a>

<!-- signature:riwo.http.response-cookie.secure -->

添加 Secure，且 jar 仅向安全目标发送该 Cookie。

#### `riwo::http::response_cookie::http_only` <a name="response-cookie-http-only"></a>

<!-- signature:riwo.http.response-cookie.http-only -->

添加 HttpOnly，让 jar 在非 HTTP 上下文中筛除该 Cookie。

#### `riwo::http::response_cookie::extensions` <a name="response-cookie-extensions"></a>

<!-- signature:riwo.http.response-cookie.extensions -->

使用这个拥有数据的值解析、构造或序列化 `Set-Cookie` 响应字段。`domain` 和 `path` 表示可选属性。Cookie jar 存储时，`max_age` 优先于 `expires`。`same_site` 默认值为 `unspecified`，`secure` 与 `http_only` 默认值为 `false`。未知属性可以保存在 `extensions` 中，并在序列化时写回。

Cookie jar 会根据响应 origin 检查名称、大小、安全属性和显式域名。未提供有效路径属性时，它根据 origin URL 计算默认路径。`max_age` 非正数或已过期的 `expires` 会删除匹配的已存储 Cookie。名称以 `__Secure-`、`__Host-`、`__Http-` 或 `__Host-Http-` 开头时还会应用额外检查。

#### `riwo::http::cookie_same_site` <a name="cookie-same-site"></a>

`<riwo/http/protocol/cookie.h>`

<!-- signature:riwo.http.cookie-same-site -->

`strict`、`lax` 和 `none` 分别对应 SameSite 属性的三个值。`unspecified` 表示不设置该属性。`none` 必须同时设置 `secure`，否则 Cookie jar 会拒绝存储。

#### `riwo::http::cookie_site_context` <a name="cookie-site-context"></a>

`<riwo/http/client/cookie_jar.h>`

<!-- signature:riwo.http.cookie-site-context -->

默认的 `non_browser` 上下文跳过 SameSite 导航过滤。`same_site` 表示同站请求。`cross_site` 拒绝发送 `Strict` Cookie。只有在 HTTP API 上下文中通过安全 HTTP 方法进行顶层导航时，才会发送 `Lax` Cookie 和未指定 SameSite 的 Cookie。标记为 `None` 的 Cookie 不受这一跨站限制。

#### `riwo::http::cookie_request_context` <a name="cookie-request-context"></a>

<!-- signature:riwo.http.cookie-request-context -->

将此上下文传给 `cookie_jar::select()`。默认使用 `non_browser`、GET 方法和 HTTP API，顶层导航默认关闭。请根据实际请求设置各字段。`http_api` 标志还控制 `HttpOnly` Cookie 的可见性。

#### `riwo::http::cookie_request_context::site` <a name="cookie-request-context-site"></a>

<!-- signature:riwo.http.cookie-request-context.site -->

决定跨站请求是否应用 SameSite 筛选。

#### `riwo::http::cookie_request_context::request_method` <a name="cookie-request-context-request-method"></a>

<!-- signature:riwo.http.cookie-request-context.request-method -->

SameSite 处理符合条件的导航时，用于判断请求方法是否安全。

#### `riwo::http::cookie_request_context::top_level_navigation` <a name="cookie-request-context-top-level-navigation"></a>

<!-- signature:riwo.http.cookie-request-context.top-level-navigation -->

将导航标记为顶层，以便进行跨站 SameSite 检查。

#### `riwo::http::cookie_request_context::http_api` <a name="cookie-request-context-http-api"></a>

<!-- signature:riwo.http.cookie-request-context.http-api -->

HTTP API 访问时为 true。设为 false 会排除 HttpOnly Cookie。

#### `riwo::http::cookie_entry` <a name="cookie-entry"></a>

<!-- signature:riwo.http.cookie-entry -->

jar 快照中已解析的 Cookie 记录，带有实际作用域、过期时间与排序元数据。

#### `riwo::http::cookie_entry::name` <a name="cookie-entry-name"></a>

<!-- signature:riwo.http.cookie-entry.name -->

已存名称，与域和路径一起标识一条 Cookie 记录。

#### `riwo::http::cookie_entry::value` <a name="cookie-entry-value"></a>

<!-- signature:riwo.http.cookie-entry.value -->

条目匹配时复制到 Cookie 请求字段的值。

#### `riwo::http::cookie_entry::domain` <a name="cookie-entry-domain"></a>

<!-- signature:riwo.http.cookie-entry.domain -->

匹配目标时使用的规范化主机或域作用域。

#### `riwo::http::cookie_entry::path` <a name="cookie-entry-path"></a>

<!-- signature:riwo.http.cookie-entry.path -->

保存用于匹配的已解析请求路径作用域。

#### `riwo::http::cookie_entry::expires` <a name="cookie-entry-expires"></a>

<!-- signature:riwo.http.cookie-entry.expires -->

已解析的绝对过期时间。空 optional 表示未记录过期日期。

#### `riwo::http::cookie_entry::same_site` <a name="cookie-entry-same-site"></a>

<!-- signature:riwo.http.cookie-entry.same-site -->

与请求上下文比对的已存 SameSite 策略。

#### `riwo::http::cookie_entry::secure` <a name="cookie-entry-secure"></a>

<!-- signature:riwo.http.cookie-entry.secure -->

选择时要求目标使用安全 scheme，则为 true。

#### `riwo::http::cookie_entry::http_only` <a name="cookie-entry-http-only"></a>

<!-- signature:riwo.http.cookie-entry.http-only -->

选择时要求 HTTP API 上下文，则为 true。

#### `riwo::http::cookie_entry::host_only` <a name="cookie-entry-host-only"></a>

<!-- signature:riwo.http.cookie-entry.host-only -->

为 true 时要求主机完全匹配，否则可匹配符合条件的子域。

#### `riwo::http::cookie_entry::persistent` <a name="cookie-entry-persistent"></a>

<!-- signature:riwo.http.cookie-entry.persistent -->

标识带有有效期或到期日期的 Cookie。

#### `riwo::http::cookie_entry::creation_index` <a name="cookie-entry-creation-index"></a>

<!-- signature:riwo.http.cookie-entry.creation-index -->

选择顺序相同时用于排序的稳定创建序号。替换记录时保留该序号。

#### `riwo::http::cookie_entry::last_access_index` <a name="cookie-entry-last-access-index"></a>

<!-- signature:riwo.http.cookie-entry.last-access-index -->

条目包含用于匹配的规范化域和路径、过期时间、安全标志、域属性是否仅限当前主机，以及是否通过持久属性创建。`creation_index` 与 `last_access_index` 表示 jar 内部排序和淘汰状态。通过 `entries()` 返回的拥有数据的快照读取条目。

### 解析和序列化 <a name="cookie-utilities"></a>

#### `parse_cookie_fields()` <a name="parse-cookie-fields"></a>

`<riwo/http/protocol/cookie.h>`

<!-- signature:riwo.http.parse-cookie-fields -->

将请求 `Cookie` 字段解析为名称和值对。字段格式错误时通过 `sys_expected` 返回错误。不需要使用 Cookie jar 时，可以直接使用这些协议级函数。

#### `parse_set_cookie()` <a name="parse-set-cookie"></a>

`<riwo/http/protocol/cookie.h>`

<!-- signature:riwo.http.parse-set-cookie -->

解析一个 `Set-Cookie` 字段，返回 `response_cookie` 或解析错误。将解析结果传给 `cookie_jar::store()` 后，还会执行 origin 与存储策略检查。

#### `serialize_cookie()` 和 `serialize_set_cookie()` <a name="serialize-cookie"></a>

`<riwo/http/protocol/cookie.h>`

<!-- signature:riwo.http.serialize-cookie -->

`serialize_cookie()` 序列化请求 Cookie 对。`serialize_set_cookie()` 序列化一个响应 Cookie，输入无效时可能抛出 `std::invalid_argument`。`set_cookie()` 将序列化后的响应 Cookie 追加到指定字段中。

#### `riwo::http::serialize_set_cookie` <a name="serialize-set-cookie"></a>

<!-- signature:riwo.http.serialize-set-cookie -->

将一个响应 Cookie 格式化为 Set-Cookie 字段值。名称或属性无效时可能抛出 `riwo::invalid_argument`。

#### `riwo::http::set_cookie` <a name="set-cookie"></a>

<!-- signature:riwo.http.set-cookie -->

向响应头追加序列化的 Set-Cookie 字段，保留其他 Cookie 字段。

## 存储与筛选 Cookie <a name="cookie-jar"></a>

调用 `store()` 时传入响应来源。下次请求前，使用目标 URL 和请求上下文调用 `select()`。

### `riwo::http::cookie_jar` <a name="cookie-jar-type"></a>

`<riwo/http/client/cookie_jar.h>`

<!-- signature:riwo.http.cookie-jar -->

存储接受的响应 Cookie，并按主机、路径与上下文选择请求名值对。

#### `riwo::http::cookie_jar::cookie_jar` <a name="cookie-jar-constructor"></a>

<!-- signature:riwo.http.cookie-jar.constructor -->

用给定限制与校验回调创建空 jar。

#### `riwo::http::cookie_jar::~cookie_jar` <a name="cookie-jar-destructor"></a>

<!-- signature:riwo.http.cookie-jar.destructor -->

Cookie jar 不可复制和移动。创建一次后，可通过 `cookie_jar_ptr` 与多个客户端共享状态。其公开成员会在内部同步访问。`entries()` 返回拥有数据的快照，`select()` 返回复制后的名称和值，因此返回数据不借用 jar 内部存储。

#### `store(origin, response_cookie)` <a name="cookie-jar-store-cookie"></a>

<!-- signature:riwo.http.cookie-jar.store-cookie -->

根据响应 origin 检查属性后存储一个 Cookie。被拒绝时返回 `false`，存储或删除成功时返回 `true`。因此，过期 Cookie 即使删除了同名已存储项，也会返回 `true`。

#### `store(origin, response_headers)` <a name="cookie-jar-store-fields"></a>

<!-- signature:riwo.http.cookie-jar.store-fields -->

解析所有 `Set-Cookie` 字段并返回成功存储的数量。格式无效或被策略拒绝的字段会跳过。

#### `select(target, context)` <a name="cookie-jar-select"></a>

<!-- signature:riwo.http.cookie-jar.select -->

根据目标主机、路径和 scheme 筛选 Cookie，同时删除过期项并更新最近访问顺序。仅主机 Cookie 只匹配完全相同的主机。域 Cookie 也匹配子域。Secure Cookie 只会用于 HTTPS。`context.http_api` 为 `false` 时不返回 `HttpOnly` Cookie。结果按路径从长到短排序，路径相同时按创建顺序排序。

`cookie_request_context` 控制 SameSite 筛选。默认 `non_browser` 上下文不会过滤 SameSite 值。对于 `cross_site` 请求，`strict` Cookie 会被排除。`lax` 和 `unspecified` Cookie 只有在通过 HTTP API 发起、使用安全方法且属于顶层导航时才会返回。只要其他检查通过，`none` Cookie 仍可返回。

`cookie_request_context` 有四个输入，分别为 `site`、`request_method`、`top_level_navigation` 和 `http_api`。默认值对应非浏览器 HTTP API 行为。只有应用能够判断站点关系时，才应选择 `same_site` 或 `cross_site`。

#### `clear()`、`entries()` 和 `size()` <a name="cookie-jar-inspection"></a>

#### `riwo::http::cookie_jar::clear` <a name="cookie-jar-clear"></a>

<!-- signature:riwo.http.cookie-jar.clear -->

移除所有已存记录。

#### `riwo::http::cookie_jar::entries` <a name="cookie-jar-entries"></a>

<!-- signature:riwo.http.cookie-jar.entries -->

清理已过期记录，再返回其余条目的自有快照。

#### `riwo::http::cookie_jar::size` <a name="cookie-jar-size"></a>

<!-- signature:riwo.http.cookie-jar.size -->

`clear()` 删除所有 Cookie。`entries()` 返回当前条目的快照，`size()` 返回当前数量。两个查询成员都会先删除过期项。

#### `cookie_jar_config` 与容量限制 <a name="cookie-jar-config"></a>

<!-- signature:riwo.http.cookie-jar-config -->

`cookie_jar` 在整个生命周期内持有此配置。`cookie_jar_ptr` 是 `cookie_config` 和 HTTP 客户端使用的共享指针类型。

#### `riwo::http::cookie_jar_ptr` <a name="cookie-jar-ptr"></a>

<!-- signature:riwo.http.cookie-jar-ptr -->

jar 的共享所有权类型，可让多个客户端使用同一 Cookie 存储。

#### `riwo::http::cookie_jar_config::max_cookie_size` <a name="cookie-jar-config-max-cookie-size"></a>

<!-- signature:riwo.http.cookie-jar-config.max-cookie-size -->

可接受存储的已序列化 Set-Cookie 值的字节数上限。

#### `riwo::http::cookie_jar_config::max_cookies_per_domain` <a name="cookie-jar-config-max-cookies-per-domain"></a>

<!-- signature:riwo.http.cookie-jar-config.max-cookies-per-domain -->

限制每个存储域保留的条目数，超出时会淘汰条目。

#### `riwo::http::cookie_jar_config::max_cookies` <a name="cookie-jar-config-max-cookies"></a>

<!-- signature:riwo.http.cookie-jar-config.max-cookies -->

限制所有域合计保留的条目数。

#### `riwo::http::cookie_jar_config::public_suffix` <a name="cookie-jar-config-public-suffix"></a>

<!-- signature:riwo.http.cookie-jar-config.public-suffix -->

可选判定函数，用于校验 Cookie 的 Domain 属性时识别公共后缀。

#### `riwo::http::cookie_jar_config::max_persistent_age` <a name="cookie-jar-config-max-persistent-age"></a>

<!-- signature:riwo.http.cookie-jar-config.max-persistent-age -->

默认序列化 Cookie 大小上限为 4096 字节，每个域最多存储 50 个 Cookie，总数上限为 3000。超过限制时淘汰最近访问时间最早的条目。持久 Cookie 的默认最长保留时间为 400 天。将 `max_persistent_age` 设为空 optional 可以取消年龄上限。`public_suffix` 回调可以拒绝 `Domain` 属性值为公共后缀且不同于 origin 主机的 Cookie。如果属性值等于 origin 主机，jar 会将其作为仅限当前主机的 Cookie 处理。Riwo 不包含公共后缀数据库，应用需要该检查时必须提供回调。

`persistent` 表示 Cookie 带有 `Expires` 或 `Max-Age`。它不代表 Cookie jar 会写入磁盘。Cookie jar 没有文件持久化接口。

## 在 HTTP 客户端启用 Cookie <a name="client-cookie-config"></a>

`cookie_config` 包含启用标志和可选共享 jar。`client_config::cookies.enabled` 默认值为 `true`。启用后若没有显式传入 jar，HTTP 客户端会创建一个。设置 `cookies.jar` 可让多个客户端共享同一存储。每个使用共享 jar 的客户端都必须启用 Cookie。`basic_client::cookie_store()` 返回当前共享 jar，禁用 Cookie 时返回空指针。

#### `riwo::http::cookie_config` <a name="cookie-config"></a>

<!-- signature:riwo.http.cookie-config -->

控制自动 Cookie 处理及客户端使用的 jar。

#### `riwo::http::cookie_config::enabled` <a name="cookie-config-enabled"></a>

<!-- signature:riwo.http.cookie-config.enabled -->

启用客户端自动存储与选择 Cookie。

#### `riwo::http::cookie_config::jar` <a name="cookie-config-jar"></a>

<!-- signature:riwo.http.cookie-config.jar -->

```cpp
auto jar = std::make_shared<riwo::http::cookie_jar>();
riwo::http::client_config config;
config.cookies.jar = jar;
riwo::http::client first {config};
riwo::http::client second {config};
```

客户端会在常规请求过程中存储响应 Cookie 并筛选请求 Cookie。需要手动控制时，收到响应头后调用 `store()`，构造请求前调用 `select()`。启用自动 Cookie 处理时，不要重复添加 `Cookie` 头，除非该请求确实需要显式指定其值。

### Cookie 时间点与相等比较 <a name="cookie-value-operations"></a>

#### `cookie_entry::time_point_t` <a name="cookie-entry-time-point"></a>

<!-- signature:riwo.http.cookie.entry-time-point -->

`std::chrono::system_clock::time_point` 的别名。`cookie_entry::expires` 使用此时间点类型。

#### `operator==(cookie_entry, cookie_entry)` <a name="cookie-entry-equality"></a>

<!-- signature:riwo.http.cookie.entry-equality -->

比较所有存储字段，包括过期时间、标志、创建索引和最近访问索引。

#### `operator==(cookie_pair, cookie_pair)` <a name="cookie-pair-equality"></a>

<!-- signature:riwo.http.cookie.pair-equality -->

分别按成员的相等规则比较两组 Cookie 的 `name` 和 `value`。

#### `operator==(cookie_extension, cookie_extension)` <a name="cookie-extension-equality"></a>

<!-- signature:riwo.http.cookie.extension-equality -->

比较扩展属性的名称和可选值。未设置的值只与同样未设置的值相等。

#### `operator==(response_cookie, response_cookie)` <a name="cookie-response-equality"></a>

<!-- signature:riwo.http.cookie.response-equality -->

比较所有成员，包括可选属性、安全标志及按顺序排列的扩展属性。

## 行为 <a name="behavior"></a>

客户端解析每个 `Set-Cookie` 字段后，由 jar 根据响应 origin 校验并存储通过检查的值。发送请求前，客户端按目标和请求上下文筛选尚未过期的 Cookie，并序列化到请求中。多个客户端可以通过共享 `cookie_jar_ptr` 使用同一状态。jar 的成员会同步访问，返回的条目和筛选结果则是独立副本。

## 错误 <a name="errors"></a>

`parse_cookie_fields()` 和 `parse_set_cookie()` 会对格式错误的输入返回解析错误。`cookie_jar::store()` 在校验或策略拒绝 Cookie 时返回 `false`，响应头重载会跳过被拒绝的字段。存储和筛选时会删除过期值。无效值可能使序列化操作抛出 `std::invalid_argument`。超出容量限制时会淘汰旧条目，Cookie jar 不会将数据写入磁盘。

## 相关页面 <a name="related"></a>

- [`riwo::http::basic_client`](basic-client.md#client)
- [`riwo::http::request`](request.md#request)
- [`riwo::http::basic_reply`](basic-reply.md#reply)
- [HTTP 客户端策略与请求选项](client-policies-api.md)
- [HTTP 客户端 Cookie 示例](client-cookies-example.md)
