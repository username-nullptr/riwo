Riwo 异常类沿用对应标准异常的接口，并可为诊断消息附加源码位置。

## 头文件与 CMake <a name="header-and-cmake"></a>

```cpp
#include <riwo/core/cxx/exception.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 详细说明 <a name="behavior"></a>

需要从实参生成消息时使用格式化构造函数。在出错处调用 `loc_throw()` 可附上文件、行号和函数名。包装函数可接收默认值为 `current()` 的 `std::source_location` 并向下转交，让消息指向包装函数的调用处。

### 示例 <a name="example"></a>

```cpp
void validate_port(int port)
{
	if( port < 1 or port > 65535 )
		riwo::out_of_range::loc_throw("Port outside 1..65535");
}
```

## 错误与生命周期 <a name="errors"></a>

仅接收消息和源码位置的 `loc_throw()` 总会抛出异常。系统和文件系统版本先检查传入的错误码。可按 Riwo 类捕获具体异常，也可按标准基类共用处理逻辑。

## 声明 <a name="declarations"></a>

### `riwo::with_location` <a name="with-location"></a>

<!-- signature:riwo.core.exceptions.with-location -->

返回包含消息、源文件、行号和函数名的字符串。默认捕获调用处的位置。

### `riwo::runtime_error` <a name="runtime-error"></a>

<!-- signature:riwo.core.exceptions.runtime-error -->

报告运行期间的错误。继承 `std::runtime_error` 的构造函数，析构函数使用默认实现且不抛异常。

### `runtime_error(fmt, args...)` <a name="runtime-error-format"></a>

<!-- signature:riwo.core.exceptions.runtime-error-format -->

使用 `std::format` 将 `fmt` 和实参格式化为异常消息。

### `riwo::runtime_error::loc_throw` <a name="runtime-error-loc-throw"></a>

<!-- signature:riwo.core.exceptions.runtime-error-loc-throw -->

抛出 `riwo::runtime_error`，携带消息和给定源码位置。

### `riwo::invalid_argument` <a name="invalid-argument"></a>

<!-- signature:riwo.core.exceptions.invalid-argument -->

报告不满足前置条件的实参。继承 `std::invalid_argument` 的构造函数，析构函数使用默认实现且不抛异常。

### `invalid_argument(fmt, args...)` <a name="invalid-argument-format"></a>

<!-- signature:riwo.core.exceptions.invalid-argument-format -->

使用 `std::format` 将 `fmt` 和实参格式化为异常消息。

### `riwo::invalid_argument::loc_throw` <a name="invalid-argument-loc-throw"></a>

<!-- signature:riwo.core.exceptions.invalid-argument-loc-throw -->

抛出 `riwo::invalid_argument`，携带消息和给定源码位置。

### `riwo::logic_error` <a name="logic-error"></a>

<!-- signature:riwo.core.exceptions.logic-error -->

报告程序约定或不变式遭到破坏。继承 `std::logic_error` 的构造函数，析构函数使用默认实现且不抛异常。

### `logic_error(fmt, args...)` <a name="logic-error-format"></a>

<!-- signature:riwo.core.exceptions.logic-error-format -->

使用 `std::format` 将 `fmt` 和实参格式化为异常消息。

### `riwo::logic_error::loc_throw` <a name="logic-error-loc-throw"></a>

<!-- signature:riwo.core.exceptions.logic-error-loc-throw -->

抛出 `riwo::logic_error`，携带消息和给定源码位置。

### `riwo::length_error` <a name="length-error"></a>

<!-- signature:riwo.core.exceptions.length-error -->

报告请求的长度超过支持范围。继承 `std::length_error` 的构造函数，析构函数使用默认实现且不抛异常。

### `length_error(fmt, args...)` <a name="length-error-format"></a>

<!-- signature:riwo.core.exceptions.length-error-format -->

使用 `std::format` 将 `fmt` 和实参格式化为异常消息。

### `riwo::length_error::loc_throw` <a name="length-error-loc-throw"></a>

<!-- signature:riwo.core.exceptions.length-error-loc-throw -->

抛出 `riwo::length_error`，携带消息和给定源码位置。

### `riwo::out_of_range` <a name="out-of-range"></a>

<!-- signature:riwo.core.exceptions.out-of-range -->

报告索引或值超出了允许范围。继承 `std::out_of_range` 的构造函数，析构函数使用默认实现且不抛异常。

### `out_of_range(fmt, args...)` <a name="out-of-range-format"></a>

<!-- signature:riwo.core.exceptions.out-of-range-format -->

使用 `std::format` 将 `fmt` 和实参格式化为异常消息。

### `riwo::out_of_range::loc_throw` <a name="out-of-range-loc-throw"></a>

<!-- signature:riwo.core.exceptions.out-of-range-loc-throw -->

抛出 `riwo::out_of_range`，携带消息和给定源码位置。

### `riwo::system_error` <a name="system-error"></a>

<!-- signature:riwo.core.exceptions.system-error -->

携带系统错误码和消息。错误码为零时，`loc_throw` 重载正常返回。继承 `std::system_error` 的构造函数，析构函数使用默认实现且不抛异常。

### `system_error(ec, fmt, args...)` <a name="system-format"></a>

<!-- signature:riwo.core.exceptions.system-format -->

保留 `ec` 并格式化附加消息。

### `system_error(value, category, fmt, args...)` <a name="system-category-format"></a>

<!-- signature:riwo.core.exceptions.system-category-format -->

用整数值和错误类别构造错误码，并附上格式化消息。

### `system_error::loc_throw(ec, loc)` <a name="system-location"></a>

<!-- signature:riwo.core.exceptions.system-location -->

当错误码非零时抛出 `riwo::system_error`，消息中包含源文件、行号和函数名。

### `system_error::loc_throw(ec, msg, loc)` <a name="system-message"></a>

<!-- signature:riwo.core.exceptions.system-message -->

当错误码非零时抛出异常，在源码位置后附上调用方的消息。

### `riwo::filesystem_error` <a name="filesystem-error"></a>

<!-- signature:riwo.core.exceptions.filesystem-error -->

携带文件系统错误码和最多两个路径。错误码为零时，`loc_throw` 重载正常返回。继承 `std::filesystem::filesystem_error` 的构造函数，析构函数使用默认实现且不抛异常。

### `filesystem_error::loc_throw(msg, ec, loc)` <a name="filesystem-location"></a>

<!-- signature:riwo.core.exceptions.filesystem-location -->

当错误码非零时抛出文件系统异常，携带消息和源码位置。

### `filesystem_error::loc_throw(msg, path, ec, loc)` <a name="filesystem-path"></a>

<!-- signature:riwo.core.exceptions.filesystem-path -->

出错时可通过 `path1()` 获取相关路径。

### `filesystem_error::loc_throw(msg, path1, path2, ec, loc)` <a name="filesystem-paths"></a>

<!-- signature:riwo.core.exceptions.filesystem-paths -->

出错时保存两个路径，适用于重命名等操作。可通过 `path1()` 和 `path2()` 读取。

## 参见 <a name="related"></a>

- [error_code_adapter 错误码适配器](error-code-adapter.md)
- [结果与可选值类型](result-types-api.md)
- [异步结果适配器](async-expected.md)
