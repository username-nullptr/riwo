将返回 `sys_expected` 的协程适配为接收完成令牌的操作，或启动基于回调的 I/O 操作。

## 头文件与 CMake <a name="header-and-cmake"></a>

```cpp
#include <riwo/core/async_expected.h>
#include <cstdint>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 详细说明 <a name="behavior"></a>

调用方接收错误码和值时使用 `initiate_expected`。future 或协程需要保留 expected 对象时使用 `initiate_preserved_expected`。`capture_async_argument` 借用左值，如果操作可能晚于输入对象结束，请传入有独立存储的值。

### 示例 <a name="example"></a>

```cpp
std::array<std::uint8_t, 3> source{1, 2, 3};
auto bytes = riwo::copy_buffer_data<std::vector<std::uint8_t>>(source);
auto captured = riwo::capture_async_argument(std::move(bytes));
auto &stored = riwo::unwrap_async_argument(captured);
```

## 错误与生命周期 <a name="errors"></a>

先检查完成错误再读取值。计时操作会请求取消未获选的分支，并可能需要等待它结束。请让借用的参数和执行上下文一直存活到完成。

## 声明 <a name="declarations"></a>

### `riwo::is_array_buffer` <a name="is-array-buffer"></a>

<!-- signature:riwo.core.async-expected.is-array-buffer -->

识别元素可平凡复制且不带 const 和 volatile 限定的 `std::array`。

### `riwo::is_array_buffer_v` <a name="is-array-buffer-v"></a>

<!-- signature:riwo.core.async-expected.is-array-buffer-v -->

读取编译期结果 `is_array_buffer<T>::value`。

### `riwo::is_vector_buffer` <a name="is-vector-buffer"></a>

<!-- signature:riwo.core.async-expected.is-vector-buffer -->

识别元素可平凡复制且可写 `data()` 返回 `T*` 的 `std::vector<T>`。`std::vector<bool>` 不满足条件。

### `riwo::is_vector_buffer_v` <a name="is-vector-buffer-v"></a>

<!-- signature:riwo.core.async-expected.is-vector-buffer-v -->

读取编译期结果 `is_vector_buffer<T>::value`。

### `riwo::is_string_buffer` <a name="is-string-buffer"></a>

<!-- signature:riwo.core.async-expected.is-string-buffer -->

识别字符类型受支持的 `std::basic_string`，也支持自定义字符 traits 和分配器。

### `riwo::is_string_buffer_v` <a name="is-string-buffer-v"></a>

<!-- signature:riwo.core.async-expected.is-string-buffer-v -->

读取编译期结果 `is_string_buffer<T>::value`。

### `riwo::is_buffer` <a name="is-buffer"></a>

<!-- signature:riwo.core.async-expected.is-buffer -->

接受已识别的数组、向量和字符串缓冲区类型。

### `riwo::is_buffer_v` <a name="is-buffer-v"></a>

<!-- signature:riwo.core.async-expected.is-buffer-v -->

读取编译期结果 `is_buffer<T>::value`。

### `riwo::copy_buffer_data` <a name="copy-buffer-data"></a>

<!-- signature:riwo.core.async-expected.copy-buffer-data -->

返回可调整大小的目标缓冲区。类型相同时转发源对象，允许移动。类型不同时按字节复制，目标元素数向上取整。数组只能作为源。

### `riwo::expected_value_or_throw` <a name="value-or-throw"></a>

<!-- signature:riwo.core.async-expected.value-or-throw -->

成功时移出值。失败时将规范化的错误码交给 `system_error::loc_throw()`。

### `riwo::expected_value_or_error` <a name="value-or-error"></a>

<!-- signature:riwo.core.async-expected.value-or-error -->

成功时清除 `error` 并移出值。失败时写入规范化的错误码，返回值初始化的 `Value`。使用结果前先检查 `error`。

### `riwo::capture_async_argument` <a name="capture-async-argument"></a>

<!-- signature:riwo.core.async-expected.capture-async-argument -->

将左值保存为引用包装对象。右值用于构造由调用方持有的无 cv 和引用限定的对象。

### `riwo::unwrap_async_argument` <a name="unwrap-async-argument"></a>

<!-- signature:riwo.core.async-expected.unwrap-async-argument -->

返回所包装目标或已保存参数本身的引用。引用的有效期取决于对应存储。

### `riwo::exception_error` <a name="exception-error"></a>

<!-- signature:riwo.core.async-expected.exception-error -->

空异常指针表示成功。系统异常保留规范化后的错误码，`bad_alloc` 转为 `not_enough_memory`，其他异常转为 `io_error`。

### `riwo::post_completion` <a name="post-completion"></a>

<!-- signature:riwo.core.async-expected.post-completion -->

通过关联的即时执行器交付完成结果，默认使用 `exec`。处理函数携带关联分配器和转发的参数，可能在调用期间直接执行。

### `riwo::initiate_expected` <a name="initiate-expected"></a>

<!-- signature:riwo.core.async-expected.initiate-expected -->

运行返回可等待系统结果的工厂。完成签名为 `void(error_code, Value)`，失败时第二个参数为 `Value{}`。

### `riwo::initiate_preserved_expected` <a name="initiate-preserved-expected"></a>

<!-- signature:riwo.core.async-expected.initiate-preserved-expected -->

失败时仍交付 `sys_expected<Value>`。如果识别到 `redirect_error` 令牌，操作也会通过首个错误码参数传递错误。

### `riwo::initiate_expected_void` <a name="initiate-expected-void"></a>

<!-- signature:riwo.core.async-expected.initiate-expected-void -->

将返回可等待 `sys_expected<void>` 的工厂适配到 `void(error_code)` 完成签名。

### `riwo::initiate_io` <a name="initiate-io"></a>

<!-- signature:riwo.core.async-expected.initiate-io -->

启动以错误码和值完成的操作。正的 `redirect_time` 时长启用计时路径，非正时长选择直接路径。

### `riwo::initiate_timed_io` <a name="initiate-timed-io"></a>

<!-- signature:riwo.core.async-expected.initiate-timed-io -->

以显式超时启动操作，并保存可在启动失败时提供 `Value` 的回退函数。时长转换为纳秒。

### `riwo::initiate_io_void` <a name="initiate-io-void"></a>

<!-- signature:riwo.core.async-expected.initiate-io-void -->

启动仅返回错误码的 I/O 操作。正的 `redirect_time` 时长启用计时器，完成时只交付错误码。

### `riwo::concepts::array_buffer` <a name="array-buffer"></a>

<!-- signature:riwo.core.async-expected.array-buffer -->

识别元素可平凡复制且不带 const 和 volatile 限定的 `std::array`。

### `riwo::concepts::vector_buffer` <a name="vector-buffer"></a>

<!-- signature:riwo.core.async-expected.vector-buffer -->

识别元素可平凡复制且可写 `data()` 返回 `T*` 的 `std::vector<T>`。`std::vector<bool>` 不满足条件。

### `riwo::concepts::string_buffer` <a name="string-buffer"></a>

<!-- signature:riwo.core.async-expected.string-buffer -->

识别字符类型受支持的 `std::basic_string`，也支持自定义字符 traits 和分配器。

### `riwo::concepts::buffer` <a name="buffer"></a>

<!-- signature:riwo.core.async-expected.buffer -->

接受已识别的数组、向量和字符串缓冲区类型。

## 参见 <a name="related"></a>

- [riwo::as_expected_t](as-expected.md)
- [完成令牌与适配器](operation-tokens-api.md)
- [结果与可选值类型](result-types-api.md)
- [缓冲区视图与辅助函数](buffers-api.md)
