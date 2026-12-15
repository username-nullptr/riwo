`riwo::http::status` 保存 HTTP 响应的状态码。请求操作成功后，可根据状态码决定如何处理响应。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/http/protocol/status.h>`，也可使用汇总头文件 `<riwo/http/protocol.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 详细说明 <a name="behavior"></a>

构造响应时可使用 `status::created` 等命名常量。若对端可能返回没有枚举项的状态码，用 `code()` 取得数字比较。`text()` 提供 Riwo 内置英文短语，与服务器发来的文本无关。

`allows_body()` 按状态码判断。读写消息体时还应考虑请求方法与响应的分帧方式。

## 示例 <a name="example"></a>

```cpp
using riwo::http::status;
status result(599);
auto number = result.code();  // 599
bool service_unavailable = (result == status::service_unavailable);
```

## 公开 API <a name="declarations"></a>

### `riwo::http::status` <a name="status"></a>

<!-- signature:riwo.http.status -->

保存响应码的可复制值类型。移走对象的值后，源对象的码会重置为 0。

### `status::well_known` <a name="well-known"></a>

<!-- signature:riwo.http.status.well-known -->

按数字顺序列出命名值。例如 204 可用 `status::no_content` 表示。合法范围内没有命名常量的码可通过数字构造函数使用。

### `status(well_known)` <a name="from-enumerator"></a>

<!-- signature:riwo.http.status.from-enumerator -->

保存命名常量的数字值。此重载不会校验由整数强制转换而来的枚举值。

### `status(uint16_t)` <a name="from-code"></a>

<!-- signature:riwo.http.status.from-code -->

保存 100 至 599（含端点）的码，包括 599 这类没有对应枚举项的码。

### `status(const status&)` <a name="copy"></a>

<!-- signature:riwo.http.status.copy -->

复制已存储的码。

### `operator=(const status&)` <a name="copy-assign"></a>

<!-- signature:riwo.http.status.copy-assign -->

用传入状态对象的码替换当前值。

### `status(status&&)` <a name="move"></a>

<!-- signature:riwo.http.status.move -->

转移状态码，并将 `other.code()` 重置为 0。

### `operator=(status&&)` <a name="move-assign"></a>

<!-- signature:riwo.http.status.move-assign -->

移动状态码并将源对象的码重置为 0。自赋值时保留当前码。

### `enum_code()` <a name="enum-code"></a>

<!-- signature:riwo.http.status.enum-code -->

将状态码转为 `well_known`。未列出的码保留其数字值，但没有对应的枚举项。

### `code()` <a name="code"></a>

<!-- signature:riwo.http.status.code -->

返回已存储的数字。对象的值已被移走时返回 0。

### `text()` <a name="text"></a>

<!-- signature:riwo.http.status.text -->

返回内置英文短语的静态视图，如 204 对应 `"No Content"`。未列出的码返回 `"Status"`。

### `allows_body()` <a name="allows-body"></a>

<!-- signature:riwo.http.status.allows-body -->

低于 200 的码与 204、205、304 返回 false，其他合法码返回 true。HEAD 响应无论状态码如何都不发送消息体。

### `operator well_known()` <a name="to-enumerator"></a>

<!-- signature:riwo.http.status.to-enumerator -->

隐式转换，结果与 `enum_code()` 相同。

### `operator uint16_t()` <a name="to-code"></a>

<!-- signature:riwo.http.status.to-code -->

隐式转换，结果与 `code()` 相同。

### `operator==(status, well_known)` <a name="equals-enumerator"></a>

<!-- signature:riwo.http.status.equals-enumerator -->

比较对象中存储的码与枚举项的数字值。

### `operator==(well_known, status)` <a name="enumerator-equals"></a>

<!-- signature:riwo.http.status.enumerator-equals -->

比较左侧枚举项与右侧对象中存储的码。

### `operator==(status, status)` <a name="equals-status"></a>

<!-- signature:riwo.http.status.equals-status -->

比较两个对象中存储的状态码。

## 错误 <a name="errors"></a>

数字构造函数接受 100 至 599（含端点）。超出范围会抛出 `riwo::invalid_argument`。带有 404 等状态码的响应仍可以成功接收。

## 参见 <a name="related"></a>

另见 [HTTP 响应](basic-reply.md)、[协议诊断](protocol-api.md)和 [`riwo::http::method`](method.md#method)。
