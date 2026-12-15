检查编译器设置、控制特殊成员函数，并在翻译单元中安排初始化逻辑。

## 头文件与 CMake <a name="header-and-cmake"></a>

```cpp
#include <riwo/core/cxx/cplusplus.h>
#include <riwo/core/static_registration.h>
```

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 详细说明 <a name="behavior"></a>

在类定义内用不带限定符的类名调用删除宏。在程序参与链接的翻译单元的命名空间作用域中使用 `RIWO_REGISTRATION`。每次展开都会生成依赖行号的局部名称。

### 示例 <a name="example"></a>

```cpp
class session {
	RIWO_DISABLE_COPY_MOVE(session)
public:
	session() = default;
};
```

## 错误与生命周期 <a name="errors"></a>

避免依赖其他翻译单元中对象的初始化顺序。链接器可能省略静态库中未被引用的目标文件及其中的登记逻辑。

## 声明 <a name="declarations"></a>

### `RIWO_CPLUSPLUS` <a name="language"></a>

<!-- signature:riwo.core.cpp-macros.language -->

在 MSVC 下使用 `_MSVC_LANG`，其他编译器使用 `__cplusplus`。该头文件要求值至少为 `202002L`。

### `RIWO_STD_CXX` <a name="dialect"></a>

<!-- signature:riwo.core.cpp-macros.dialect -->

Riwo 的语言功能选择标记。小于 `202307L` 时为 `20`，从 `202307L` 到 `202600L` 之前为 `23`，更高的值使用实验性标记 `2b`。

### `RIWO_OS_64BIT` <a name="64-bit"></a>

<!-- signature:riwo.core.cpp-macros.64-bit -->

在头文件识别的 64 位 Windows、x86-64 和 ARM64 目标上定义。通过 `#ifdef` 判断。

### `RIWO_OS_32BIT` <a name="32-bit"></a>

<!-- signature:riwo.core.cpp-macros.32-bit -->

当未定义 `RIWO_OS_64BIT` 时，由架构判断的兜底分支定义。

### `RIWO_UNUSED` <a name="unused"></a>

<!-- signature:riwo.core.cpp-macros.unused -->

将 `x` 转换为 void。表达式仍会求值。

### `RIWO_SHARP` <a name="sharp"></a>

<!-- signature:riwo.core.cpp-macros.sharp -->

先展开实参，再将其转换成字符串字面量。

### `RIWO_CAT` <a name="cat"></a>

<!-- signature:riwo.core.cpp-macros.cat -->

展开两个实参，再将所得预处理标记拼接起来。

### `RIWO_AUTO_XX_NAME` <a name="auto-name"></a>

<!-- signature:riwo.core.cpp-macros.auto-name -->

将前缀和源文件行号组合成标识符。同一行内重复使用相同前缀可能导致名称冲突。

### `RIWO_DISABLE_COPY` <a name="disable-copy"></a>

<!-- signature:riwo.core.cpp-macros.disable-copy -->

删除指定类的复制构造函数和复制赋值运算符。

### `RIWO_DISABLE_MOVE` <a name="disable-move"></a>

<!-- signature:riwo.core.cpp-macros.disable-move -->

删除指定类的移动构造函数和移动赋值运算符。

### `RIWO_DISABLE_COPY_MOVE` <a name="disable-copy-move"></a>

<!-- signature:riwo.core.cpp-macros.disable-copy-move -->

在指定类中同时应用两种删除宏。如需默认构造函数，请显式声明。

### `RIWO_CRTP_VIRTUAL` <a name="crtp-virtual"></a>

<!-- signature:riwo.core.cpp-macros.crtp-virtual -->

默认展开为空的标注，仅在尚未定义时提供。

### `RIWO_CRTP_OVERRIDE` <a name="crtp-override"></a>

<!-- signature:riwo.core.cpp-macros.crtp-override -->

用于 CRTP 声明的重写标注，默认展开为空。

### `RIWO_DEFAULT_REGISTRATION` <a name="default-registration"></a>

<!-- signature:riwo.core.cpp-macros.default-registration -->

在当前翻译单元中定义辅助函数，并由静态初始化的对象调用它。在宏后直接写登记逻辑的函数体。

### `RIWO_REGISTRATION` <a name="registration"></a>

<!-- signature:riwo.core.cpp-macros.registration -->

登记初始化期间要执行的代码。MSVC 选择 `RIWO_DEFAULT_REGISTRATION`，另一分支通过 GNU 构造属性标注静态函数。

## 参见 <a name="related"></a>

- [SDK 版本与构建功能](build-features.md)
- [类型名与引用](type-tools.md)
