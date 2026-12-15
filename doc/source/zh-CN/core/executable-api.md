按正在运行的程序所在位置查找配置或资源文件。即使用户从其他工作目录启动程序，这些函数也以当前进程的可执行文件为参照。

- [解析相对路径]({{api:riwo.core.executable.resolve}})
- [查询可执行文件目录]({{api:riwo.core.executable.directory}})

## 头文件和 CMake {#header-and-cmake}

包含 `<riwo/core/executable.h>`，使用已安装的 Core 组件配置目标。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS core)
target_link_libraries(app PRIVATE Riwo::core)
```

## 声明 {#declarations}

以下声明位于 `riwo::executable` 命名空间。

### `path_t` {#path-type}

{{signature:riwo.core.executable.path-type}}

这些函数使用的路径类型。取得成功结果后，可直接调用 `parent_path()`、`filename()` 等文件系统路径操作。

### `path` {#path}

{{signature:riwo.core.executable.path}}

返回操作系统报告的当前进程的可执行文件路径。

### `directory` {#directory}

{{signature:riwo.core.executable.directory}}

返回 `path()` 查询结果的父目录，可用作随应用分发的资源文件的基准目录。

### `resolve` {#resolve}

{{signature:riwo.core.executable.resolve}}

`value` 为相对路径时，将其拼接到可执行文件所在目录；`value` 为绝对路径时直接使用该路径。两种形式均调用 `lexically_normal()`，按路径组成部分处理 `.` 和 `..`，无须查询目标文件。

## 行为 {#behavior}

假设 `config/app.ini` 随可执行文件分发，将该相对路径传入 `resolve()`。成功时可把结果交给文件打开接口；文件是否存在、是否有权限读取，由打开操作另行检查。

{{snippet:core.executable-paths.resolve}}

## 错误和边界情况 {#errors}

先检查 `sys_expected` 是否成功，再解引用。`path()` 通过 `result.error()` 返回操作系统的查询错误。`directory()` 以及需要查询可执行目录的 `resolve()` 都会传递此错误。绝对路径分支仅对输入值进行规范化。

## 执行和生命周期 {#execution-and-lifetime}

三个查询均在调用线程上完成，每次返回独立的 `std::filesystem::path` 值。`resolve()` 仅在调用期间读取输入路径。

## 相关文档 {#related}

- {{page:core.example.executable-paths}}
- {{page:module.core}}
