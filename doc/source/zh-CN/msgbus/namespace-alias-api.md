## 声明 {#declarations}

Msgbus 头文件通过命名空间别名公开 `riwo::concepts`。这样可以在 Msgbus 命名空间内使用这些约束名称，同时不会重复定义另一组概念。

## 头文件和 CMake {#header-and-cmake}

使用此别名时包含 `<riwo/msgbus/global.h>`。使用已安装的 Riwo 时，通过 CMake 链接 `msgbus` 组件。

```cmake
find_package(Riwo REQUIRED COMPONENTS msgbus)
target_link_libraries(my_app PRIVATE Riwo::msgbus)
```

### `riwo::msgbus::core_concepts` {#core-concepts-namespace-alias}

{{signature:riwo.msgbus.core-concepts}}

在 Msgbus 声明中引用 Riwo 通用概念时可以使用此别名，例如 `riwo::msgbus::core_concepts::exec`。它与 `riwo::concepts` 指向同一命名空间，因此概念身份和约束均不变。

## 行为 {#behavior}

这是一个编译期名称别名。它不会创建命名空间对象、改变概念查找规则或影响运行时行为。

## 错误 {#errors}

别名本身不会在运行时失败。使用受约束声明时，如果概念名称不可用或约束不满足，C++ 编译器会给出诊断。

## 相关 API {#related}

- [`riwo::msgbus::concepts::callback_for`]({{api:riwo.msgbus.concepts.callback-for}}) 说明 Msgbus 公开的回调约束。
