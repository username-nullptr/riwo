Core 重新导出 Asio 的可变缓冲区视图，提供只读缓冲区包装类型，并通过 `riwo::buffer()` 转发到 Asio。缓冲区类型描述内存范围，不拥有所引用的存储。

## 头文件与 CMake <a name="header-and-cmake"></a>

包含 `<riwo/core/asio/buffer.h>` 并链接 Core 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 声明 <a name="declarations"></a>

```cpp
std::string body = "hello";
auto bytes = riwo::buffer(body);
riwo::const_buffer read_only(body);
```

`bytes` 和 `read_only` 引用 `body` 的存储。异步操作使用这些视图期间，需保证 `body` 有效且不要调整其大小。

## 缓冲区生命周期 <a name="behavior"></a>

缓冲区对象只复制指针和长度元数据，不会延长字符串、数组或其他存储区的生命周期。异步读写期间，应保证存储区有效且不发生变化，直到操作完成。仅当操作可以修改存储区时才使用可写缓冲区。

### 缓冲区类型 <a name="buffer-types"></a>

#### `mutable_buffer` <a name="mutable-buffer"></a>

<!-- signature:riwo.core.asio.mutable-buffer -->

`asio::mutable_buffer` 的别名。该视图可传给写入调用方存储区的 API；操作结束前需保证存储区有效。

#### `const_buffer` <a name="const-buffer"></a>

<!-- signature:riwo.core.asio.const-buffer -->

从 `asio::const_buffer` 派生的只读缓冲区视图。便捷构造函数接受 Asio 缓冲区、可变缓冲区、以空字符结尾的字符串、`std::string` 和 `std::string_view`。

### 构造和赋值只读缓冲区 <a name="const-buffer-constructors"></a>

#### `继承的 Asio 构造函数` <a name="const-buffer-inherited-constructors"></a>

<!-- signature:riwo.core.asio.const-buffer-inherited-constructors -->

让 `asio::const_buffer` 的构造函数可用于 `riwo::const_buffer`，包括指针与长度构造形式。

#### `复制构造函数` <a name="const-buffer-copy-constructor"></a>

<!-- signature:riwo.core.asio.const-buffer-copy-constructor -->

复制指针与长度视图，不会复制所引用的字节。

#### `复制赋值运算符` <a name="const-buffer-copy-assignment"></a>

<!-- signature:riwo.core.asio.const-buffer-copy-assignment -->

从另一个 `const_buffer` 复制指针与长度视图。

#### `从 asio::const_buffer 构造` <a name="const-buffer-from-asio"></a>

<!-- signature:riwo.core.asio.const-buffer-from-asio -->

将 Asio 缓冲区的数据指针和长度复制到包装类型中。

#### `从 mutable_buffer 构造` <a name="const-buffer-from-mutable"></a>

<!-- signature:riwo.core.asio.const-buffer-from-mutable -->

为可变缓冲区的同一内存范围创建只读视图。

#### `从以空字符结尾的字符串构造` <a name="const-buffer-from-c-string"></a>

<!-- signature:riwo.core.asio.const-buffer-from-c-string -->

使用 `strlen` 获取视图长度。输入必须以空字符结尾，并在缓冲区使用期间保持有效。

#### `从 std::string 构造` <a name="const-buffer-from-string"></a>

<!-- signature:riwo.core.asio.const-buffer-from-string -->

使用字符串的数据指针和长度，不会复制字符串；缓冲区使用期间字符串必须保持有效。

#### `从 std::string_view 构造` <a name="const-buffer-from-string-view"></a>

<!-- signature:riwo.core.asio.const-buffer-from-string-view -->

使用视图的数据指针和长度。底层存储必须比所有使用该缓冲区的操作存活更久。

#### `从 mutable_buffer 赋值` <a name="const-buffer-assign-mutable"></a>

<!-- signature:riwo.core.asio.const-buffer-assign-mutable -->

将当前视图替换为可变缓冲区内存范围的只读视图。

### 创建缓冲区并获取执行器 <a name="buffer-helpers"></a>

#### `buffer(args...)` <a name="buffer"></a>

<!-- signature:riwo.core.asio.buffer -->

将参数转发给 `asio::buffer`。第一个参数为 `nullptr` 时会特殊处理并生成长度为零的缓冲区。

#### `get_executor_helper(exec)` <a name="get-executor-helper"></a>

<!-- signature:riwo.core.asio.get-executor-helper -->

参数本身是执行器时直接返回；参数是 Scheduler 或执行对象时，返回其 `get_executor()` 的结果。

## 错误和约束 <a name="errors"></a>

创建视图时不会检查指针是否指向有效且长度足够的内存范围。仅在构造函数或辅助函数明确允许时，空指针才表示空范围。将已失效的视图传给 I/O 操作可能导致无效内存访问。

## 相关文档 <a name="related"></a>

- [完成令牌与适配器](operation-tokens-api.md)
- [HTTP 消息体读取、写入与文件适配器](../http/body-api.md)
