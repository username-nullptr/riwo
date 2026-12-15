`riwo::http::method` 表示区分大小写的 HTTP 请求方法。可以使用 `method::get` 等命名值，也可以传入扩展令牌。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/http/protocol/method.h>`，也可使用汇总头文件 `<riwo/http/protocol.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 详细说明 <a name="behavior"></a>

令牌 `GET` 匹配内置方法。`get` 是不同的扩展方法，两个属性默认均为 false。知道扩展方法的语义时，可通过 [`riwo::http::method_properties`](method-properties.md#method-properties) 设置这两个属性。Riwo 客户端可根据幂等性判断请求是否符合重试条件；还要单独确认请求体能否重放。

## 示例 <a name="example"></a>

```cpp
using riwo::http::method;
method read = method::get;
method extension("PROPFIND", {.safe = true});
bool idempotent = extension.is_idempotent();
```

## 公开 API <a name="declarations"></a>

### `riwo::http::method` <a name="method"></a>

<!-- signature:riwo.http.method -->

拥有扩展方法的令牌。标准方法使用内置拼写和属性。

### `method::well_known` <a name="well-known"></a>

<!-- signature:riwo.http.method.well-known -->

命名值使用大写线路拼写。PascalCase 名称是小写名称的别名。`DELETE` 使用 `delete_`。

| 方法令牌 | 安全 | 幂等 |
| --- | --- | --- |
| GET、HEAD、OPTIONS、TRACE | 是 | 是 |
| PUT、DELETE | 否 | 是 |
| POST、PATCH、CONNECT | 否 | 否 |

### `method(well_known)` <a name="from-enumerator"></a>

<!-- signature:riwo.http.method.from-enumerator -->

选择内置方法及其固定属性。

### `method(token)` <a name="from-token"></a>

<!-- signature:riwo.http.method.from-token -->

复制或移动输入拼写。精确匹配标准拼写时选用内置属性。扩展令牌的两个属性均为 false。

### `method(token, properties)` <a name="from-properties"></a>

<!-- signature:riwo.http.method.from-properties -->

应用显式属性。安全方法会归一化为幂等。标准拼写要求归一化后的属性与内置值一致。

### `method(const method&)` <a name="copy"></a>

<!-- signature:riwo.http.method.copy -->

复制令牌和属性。副本独立拥有扩展令牌。

### `operator=(const method&)` <a name="copy-assign"></a>

<!-- signature:riwo.http.method.copy-assign -->

将当前方法替换为 `other` 的副本。

### `method(method&&)` <a name="move"></a>

<!-- signature:riwo.http.method.move -->

移动令牌和属性。随后 `other` 的文本为空、没有已知方法，两个属性均为 false。

### `operator=(method&&)` <a name="move-assign"></a>

<!-- signature:riwo.http.method.move-assign -->

移动 `other` 的值以替换当前方法。自赋值时保留原值。

### `text()` <a name="text"></a>

<!-- signature:riwo.http.method.text -->

返回原始令牌。标准令牌引用静态存储。扩展令牌视图有效至对象被更改、移动或销毁。

### `known()` <a name="known"></a>

<!-- signature:riwo.http.method.known -->

精确匹配标准方法时返回对应枚举项；扩展方法或已被移走值的对象返回空 optional。

### `is_safe()` <a name="is-safe"></a>

<!-- signature:riwo.http.method.is-safe -->

返回此方法的安全标志。仅在构造时指定 `safe = true` 的扩展方法为安全方法。

### `is_idempotent()` <a name="is-idempotent"></a>

<!-- signature:riwo.http.method.is-idempotent -->

返回幂等标志。安全的扩展方法归一化后为幂等。

### `operator==(method, method)` <a name="equals"></a>

<!-- signature:riwo.http.method.equals -->

比较原始令牌文本。相等判断和 `std::hash<method>` 都依据令牌，不使用属性标志。

## 错误 <a name="errors"></a>

字符串构造函数在令牌为空或含有无效 HTTP 令牌字符时抛出 `riwo::invalid_argument`。如果显式属性归一化后仍与内置方法的属性冲突，相应重载也会抛出此异常。枚举重载要求传入已命名的 `well_known` 值。

## 参见 <a name="related"></a>

另见[请求构造](request.md)、[重试配置](client-policies-api.md)和 [`riwo::http::method_properties`](method-properties.md#method-properties)。
