`riwo::http::method_properties` 描述请求方法的安全性与幂等性。构造语义明确的扩展方法时，可传入这些属性。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含 `<riwo/http/protocol/method.h>`，也可使用汇总头文件 `<riwo/http/protocol.h>`。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS http)
target_link_libraries(app PRIVATE Riwo::http)
```

## 详细说明 <a name="behavior"></a>

请求的意图是读取信息而非改变状态时，可设置 `safe`。重复执行同一请求与执行一次的预期效果相同时，可设置 `idempotent`。方法对象在构造时复制并归一化这些标志，输入结构体保留原值。

## 示例 <a name="example"></a>

```cpp
riwo::http::method_properties props{.safe = false, .idempotent = true};
riwo::http::method replace("REPLACE", props);
bool idempotent = replace.is_idempotent();
```

## 公开 API <a name="declarations"></a>

### `riwo::http::method_properties` <a name="method-properties"></a>

<!-- signature:riwo.http.method-properties -->

聚合值类型，两个标志的初始值均为 `false`。

### `method_properties::safe` <a name="safe"></a>

<!-- signature:riwo.http.method-properties.safe -->

标记方法为安全。传入 `safe = true` 时，构造的方法也会标记为幂等。

### `method_properties::idempotent` <a name="idempotent"></a>

<!-- signature:riwo.http.method-properties.idempotent -->

在 `safe` 为 false 的情况下，也可标记方法为幂等。

### `operator==(method_properties, method_properties)` <a name="equals"></a>

<!-- signature:riwo.http.method-properties.equals -->

直接比较两个存储的标志，不执行归一化。

## 错误 <a name="errors"></a>

这两个字段是布尔值。[`riwo::http::method::method`](method.md#from-properties) 构造函数会校验令牌，并在匹配内置拼写时检查归一化后的属性。

## 参见 <a name="related"></a>

另见 [`riwo::http::method`](method.md#method) 和[重试配置](client-policies-api.md)。
