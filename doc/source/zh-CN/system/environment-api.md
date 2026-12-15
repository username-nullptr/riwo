读取或修改当前进程环境中的命名变量。读取单个应用设置时查询变量名，需要全部变量名及对应值时可枚举整个环境。

- [查询变量]({{api:riwo.system.environment.get}})
- [设置变量]({{api:riwo.system.environment.set}})
- [枚举变量]({{api:riwo.system.environment.all}})

## 头文件和 CMake {#header-and-cmake}

包含 `<riwo/system/environment.h>`，使用已安装的 System 组件配置目标。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS system)
target_link_libraries(app PRIVATE Riwo::system)
```

## 声明 {#declarations}

以下声明位于 `riwo::system::environment` 命名空间。

### `value_t` {#value-type}

{{signature:riwo.system.environment.value-type}}

以拥有自身存储的字符串表示变量值。已设置的变量也可以取空字符串。

### `values_t` {#values-type}

{{signature:riwo.system.environment.values-type}}

`all()` 返回该类型的映射，键为变量名，值为对应的字符串。

### `get` {#get}

{{signature:riwo.system.environment.get}}

按 `name` 查找变量。先检查外层结果是否记录了系统错误，再检查内层可选值是否存在。内层有值时可读取字符串，包括空字符串。

### `set` {#set}

{{signature:riwo.system.environment.set}}

创建 `name` 或替换已有值。将 `overwrite` 设为 `false` 会保留已有值。修改范围为当前进程的环境。

### `unset` {#unset}

{{signature:riwo.system.environment.unset}}

移除 `name`。对于有效变量名，即使该变量原本就不存在，移除操作也会成功。

### `all` {#all}

{{signature:riwo.system.environment.all}}

枚举当前进程环境并返回新的映射。后续 `set()` 或 `unset()` 修改进程环境时，已返回的映射仍保存枚举时取得的值。

## 行为 {#behavior}

设置变量后读取其值，使用结束时可以移除变量。示例在打印前检查查询结果的两个层次。从 shell 启动程序时，程序修改自身的进程环境，父 shell 保留原有的变量值。

{{snippet:system.environment.set-read-unset}}

## 错误和边界情况 {#errors}

查询的外层结果失败时，`result.error()` 给出系统错误。外层成功且内层无值，说明变量不存在。写入或移除变量后，应检查返回的 `sys_expected<>` 并在失败时读取错误。

## 执行和生命周期 {#execution-and-lifetime}

这些同步操作作用于整个进程。返回的字符串与映射自行管理其数据。若多个线程会更新同一个名称，而应用要求一组读写视同单次操作，应由调用方协调这组操作。例如，Windows 版 `set(..., false)` 会先查询已有值，再按需单独执行写入。

## 相关文档 {#related}

- {{page:system.example.environment}}
- {{page:module.system}}
