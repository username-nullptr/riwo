同步代码接收 `riwo::error_code` 或 `std::error_code` 左值，而底层操作通过 `riwo::error_code&` 写入结果时，可使用 `riwo::adapt_error_code(error)`。

## 头文件和 CMake <a name="header-and-cmake"></a>

使用适配器时包含 `<riwo/core/operation/error_code_adapter.h>`，只需错误类型别名时包含 `<riwo/core/asio/type_traits.h>`。链接 Core 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 详细说明 <a name="behavior"></a>

让调用方的错误码变量一直存活到适配器销毁。将 `adapter.get()` 交给底层操作，退出适配器所在作用域后再读取调用方的变量。正常退出和栈展开时都会写回。

```cpp
std::error_code error;
{
	auto adapter = riwo::adapt_error_code(error);
	run_operation(adapter.get());
}
if( error )
{
	handle_error(error);
}
```

示例中的 `run_operation` 和 `handle_error` 由应用提供。

## 错误与生命周期 <a name="errors"></a>

`get()` 返回操作所读写的错误码。若操作未写入，适配器会保留其初始值。错误码引用可能被共享时，需要同步访问。使用 `get()` 返回的引用不得超出适配器的生命周期。

## 声明 <a name="declarations"></a>

### `error_code_adapter` <a name="error-code-adapter"></a>

<!-- signature:riwo.core.operation.error-code-adapter.error-code-adapter -->

在一个作用域内，将调用方的错误码引用适配成可写的 `riwo::error_code`。适配器不可复制或移动。

### `error_code_adapter(Error)` <a name="constructor"></a>

<!-- signature:riwo.core.operation.error-code-adapter.constructor -->

借用传入的左值，并以其当前值初始化可写错误码。

### `~error_code_adapter` <a name="destructor"></a>

<!-- signature:riwo.core.operation.error-code-adapter.destructor -->

将适配器当前的错误写回所借用的左值。对于 `std::error_code&`，写回标准库的错误码表示。

### `get` <a name="get"></a>

<!-- signature:riwo.core.operation.error-code-adapter.get -->

返回适配器错误码的可写引用。引用在适配器销毁前有效。

### `adapt_error_code` <a name="adapt-error-code"></a>

<!-- signature:riwo.core.operation.error-code-adapter.adapt-error-code -->

返回借用传入左值的 `error_code_adapter<Error&>`。请保持适配器存活，直到操作写完错误码。

### Asio 提供方决定的错误类型 <a name="provider-errors"></a>

#### `error_code` <a name="error-code"></a>

独立 Asio

<!-- signature:riwo.core.error-code -->

Boost.Asio

```cpp
using error_code = boost::system::error_code;
```

Riwo 完成签名传递的错误码类型。使用独立 Asio 时为 `std::error_code`，使用 Boost.Asio 时为 `boost::system::error_code`。


#### `error_category_t` <a name="error-category"></a>

独立 Asio

<!-- signature:riwo.core.error-category -->

Boost.Asio

```cpp
using error_category_t = boost::system::error_category;
```

所选提供方的错误类别基类的别名。判断错误码是否相同时也要比较类别。


#### `system_category()` <a name="system-category"></a>

独立 Asio

<!-- signature:riwo.core.system-category -->

Boost.Asio

```cpp
using boost::system::system_category;
```

引入所选提供方的系统错误类别访问函数。将返回值交给 Riwo 时，保留该提供方的类别类型。


#### `make_system_error_code(std::errc)` <a name="make-system-error-code"></a>

<!-- signature:riwo.core.make-system-error-code -->

通过 `std::make_error_code` 将 `std::errc` 转为当前构建所用的 `riwo::error_code`。此函数不会读取操作系统当前错误。


#### `errc` <a name="errc"></a>

<!-- signature:riwo.core.errc -->

当前 Asio 提供方的 `asio::error` 命名空间别名。例如，操作的文档将取消结果定义为 `riwo::errc::operation_aborted` 时，可用此名称检查结果。

## 参见 <a name="related"></a>

- [完成令牌与适配器](operation-tokens-api.md)
- [完成令牌概念与 traits](operation-token-concepts-api.md)
- [结果与可选值类型](result-types-api.md)
