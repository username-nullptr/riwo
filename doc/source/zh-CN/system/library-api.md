解析并加载共享库，然后访问导出函数并明确管理模块生命周期。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含公开头文件并链接 System 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS system)
target_link_libraries(app PRIVATE Riwo::system)
```

## 声明 <a name="declarations"></a>

每个条目均展示安装头文件中的声明并说明用途。

### `riwo::system::lib_dependency_search` <a name="riwo-system-library-riwo-system-lib-dependency-search"></a>

<!-- signature:riwo.system.library.riwo.system.lib_dependency_search -->

选择动态库依赖项的搜索方式。

### `riwo::system::lib_dependency_search::platform_default` <a name="riwo-system-library-riwo-system-lib-dependency-search-platform-default"></a>

<!-- signature:riwo.system.library.riwo.system.lib_dependency_search.platform_default -->

使用操作系统默认的依赖库搜索行为。

### `riwo::system::lib_dependency_search::library_and_system` <a name="riwo-system-library-riwo-system-lib-dependency-search-library-and-system"></a>

<!-- signature:riwo.system.library.riwo.system.lib_dependency_search.library_and_system -->

先搜索库所在目录，再按平台系统规则继续搜索。

### `riwo::system::library_options` <a name="riwo-system-library-riwo-system-library-options"></a>

<!-- signature:riwo.system.library.riwo.system.library_options -->

公开字段：

- `search_dirs` — 按给定顺序搜索的目录。
- `version` — 请求的动态库版本。
- `search` — 查找依赖库时使用的策略。
- `exact_path` — 将传入名称视为精确路径。
- `bind_now` — 平台支持时请求立即绑定符号。

### `riwo::system::library` <a name="riwo-system-library-riwo-system-library"></a>

<!-- signature:riwo.system.library.riwo.system.library -->

保存库名称和解析选项。构造时可能解析候选路径，但不会加载动态库。

### `riwo::system::library::path_t` <a name="riwo-system-library-riwo-system-library-path-t"></a>

<!-- signature:riwo.system.library.riwo.system.library.path_t -->

用于标识和报告动态库文件的文件系统路径类型。

### `riwo::system::library::error_stage` <a name="riwo-system-library-riwo-system-library-error-stage"></a>

<!-- signature:riwo.system.library.riwo.system.library.error_stage -->

标识动态库解析或加载阶段发生的错误。

### `riwo::system::library::error_stage::resolve` <a name="riwo-system-library-riwo-system-library-error-stage-resolve"></a>

<!-- signature:riwo.system.library.riwo.system.library.error_stage.resolve -->

标识搜索动态库文件时发生的失败。

### `riwo::system::library::error_stage::load` <a name="riwo-system-library-riwo-system-library-error-stage-load"></a>

<!-- signature:riwo.system.library.riwo.system.library.error_stage.load -->

标识加载已解析的动态库文件时发生的失败。

### `riwo::system::library::error` <a name="riwo-system-library-riwo-system-library-error"></a>

<!-- signature:riwo.system.library.riwo.system.library.error -->

公开数据成员：

- `stage` — 表示失败发生在解析阶段还是加载阶段。
- `code` — 操作系统错误码。
- `attempted_paths` — 解析过程中尝试过的候选路径。
- `message` — 面向用户的诊断信息。

### `riwo::system::library::library 重载 1` <a name="riwo-system-library-riwo-system-library-library"></a>

<!-- signature:riwo.system.library.riwo.system.library.library -->

保存库名称和解析选项。构造时可能解析候选路径，但不会加载动态库。

### `riwo::system::library::~library` <a name="riwo-system-library-riwo-system-library-destructor"></a>

<!-- signature:riwo.system.library.riwo.system.library.destructor -->

释放此对象拥有的资源。

### `riwo::system::library::library 重载 2` <a name="riwo-system-library-riwo-system-library-library-overload-2"></a>

<!-- signature:riwo.system.library.riwo.system.library.library.overload-2 -->

保存指定库文件的路径和选项。构造时不会加载动态库。

### `riwo::system::library::operator =` <a name="riwo-system-library-riwo-system-library-operator-equals"></a>

<!-- signature:riwo.system.library.riwo.system.library.operator-equals -->

将 other 的所有权移动到此对象。

### `riwo::system::library::resolve` <a name="riwo-system-library-riwo-system-library-resolve"></a>

<!-- signature:riwo.system.library.riwo.system.library.resolve -->

搜索匹配的库文件，但不加载它。结果包含找到的路径或解析错误。

### `riwo::system::library::open` <a name="riwo-system-library-riwo-system-library-open"></a>

<!-- signature:riwo.system.library.riwo.system.library.open -->

解析已配置的名称并加载动态库。失败时，错误会指出失败阶段和尝试过的路径。

### `riwo::system::library::load` <a name="riwo-system-library-riwo-system-library-load"></a>

<!-- signature:riwo.system.library.riwo.system.library.load -->

将已解析的动态库加载到当前进程。

### `riwo::system::library::unload` <a name="riwo-system-library-riwo-system-library-unload"></a>

<!-- signature:riwo.system.library.riwo.system.library.unload -->

没有绑定接口继续依赖库时卸载动态库。

### `riwo::system::library::interface 重载 1` <a name="riwo-system-library-riwo-system-library-interface"></a>

<!-- signature:riwo.system.library.riwo.system.library.interface -->

查找指定的导出符号。带类型的重载将地址转换为请求的函数指针类型；符号不存在时返回空 optional。

### `riwo::system::library::interface 重载 2` <a name="riwo-system-library-riwo-system-library-interface-overload-2"></a>

<!-- signature:riwo.system.library.riwo.system.library.interface.overload-2 -->

查找指定的导出符号并将其转换为请求的函数指针类型。符号不存在时返回空 optional。

### `riwo::system::library::interface 重载 3` <a name="riwo-system-library-riwo-system-library-interface-overload-3"></a>

<!-- signature:riwo.system.library.riwo.system.library.interface.overload-3 -->

查找指定的导出符号并将其转换为请求的函数指针类型。符号不存在时返回空 optional。

### `riwo::system::library::bind` <a name="riwo-system-library-riwo-system-library-bind"></a>

<!-- signature:riwo.system.library.riwo.system.library.bind -->

返回可调用对象，其副本会使动态库保持加载状态。

### `riwo::system::library::create` <a name="riwo-system-library-riwo-system-library-create"></a>

<!-- signature:riwo.system.library.riwo.system.library.create -->

调用导出的工厂函数，并将返回对象与对应的销毁函数绑定。对象所有者会在析构前保持动态库加载。

### `riwo::system::library::exists` <a name="riwo-system-library-riwo-system-library-exists"></a>

<!-- signature:riwo.system.library.riwo.system.library.exists -->

检查已加载动态库是否导出指定符号。

### `riwo::system::library::is_loaded` <a name="riwo-system-library-riwo-system-library-is-loaded"></a>

<!-- signature:riwo.system.library.riwo.system.library.is_loaded -->

报告动态库是否已加载。

### `riwo::system::library::file_name` <a name="riwo-system-library-riwo-system-library-file-name"></a>

<!-- signature:riwo.system.library.riwo.system.library.file_name -->

返回打开动态库时传入的文件名。

### `riwo::system::library::loaded_path` <a name="riwo-system-library-riwo-system-library-loaded-path"></a>

<!-- signature:riwo.system.library.riwo.system.library.loaded_path -->

返回已加载动态库解析得到的路径。

## 行为 <a name="behavior"></a>

调用 resolve() 检查路径解析结果。open() 会合并解析与加载。已知导出 ABI 时使用类型化接口。bind() 会让可调用对象持有模块生命周期。原始符号指针仍在使用或模块代码仍有调用时，不要卸载动态库。

## 错误和生命周期 <a name="errors"></a>

resolve() 和 open() 会返回包含失败阶段和尝试路径的结构化错误。其他可能失败的操作通过结果返回系统错误。绑定函数会延长动态库生命周期。未类型化接口指针只在动态库保持加载时有效。

## 相关文档 <a name="related"></a>

- [System 动态库示例](dynamic-library-example.md)
- [System 模块](../modules/system-index.md)
