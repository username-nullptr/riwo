查询已链接库的信息、查看环境的文本编码信息，并识别当前调用线程。

## 头文件与 CMake <a name="header-and-cmake"></a>

```cpp
#include <riwo/core/global.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 详细说明 <a name="behavior"></a>

使用 `version_string()` 报告链接版本，使用 `text_code()` 获取与平台有关的环境描述。区域设置字符串可能同时包含语言和编码。

### 示例 <a name="example"></a>

```cpp
auto version = riwo::version_string();
auto caller = riwo::this_thread_id();
```

## 错误与生命周期 <a name="errors"></a>

修改进程环境前应先复制依赖环境存储的字符串。强制终止会跳过正常清理，包括栈展开。

## 声明 <a name="declarations"></a>

### `riwo::version_string` <a name="version"></a>

<!-- signature:riwo.core.runtime-info.version -->

返回指向编译时确定的 Riwo 版本字符串的借用指针。

### `riwo::text_code` <a name="text-code"></a>

<!-- signature:riwo.core.runtime-info.text-code -->

在 Unix 和 Apple 平台返回当前的 `LANG` 环境字符串，在 Windows 上按进程 ANSI 代码页编号查询描述。缺失或无法识别时返回 `"Unknown"`。

### `riwo::this_thread_id` <a name="thread-id"></a>

<!-- signature:riwo.core.runtime-info.thread-id -->

返回调用线程的 `std::thread::id`。可将其与工作线程句柄保存的 ID 比较。

### `riwo::forced_termination` <a name="forced-termination"></a>

<!-- signature:riwo.core.runtime-info.forced-termination -->

立即终止当前进程，调用之后不会返回。需要有序退出 Riwo 事件循环时使用 `riwo::exit()`。

## 参见 <a name="related"></a>

- [SDK 版本与构建功能](build-features.md)
- [riwo::exit()](exit.md)
- [jthread 类](jthread.md)
