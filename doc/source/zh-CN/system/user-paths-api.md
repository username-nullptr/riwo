查询当前用户，并展开以主目录标记开头的路径。

## 头文件和 CMake <a name="header-and-cmake"></a>

包含公开头文件并链接 System 组件。

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS system)
target_link_libraries(app PRIVATE Riwo::system)
```

## 声明 <a name="declarations"></a>

每个条目均展示安装头文件中的声明并说明用途。

### `riwo::system::current_user_name` <a name="riwo-system-user-riwo-system-current-user-name"></a>

<!-- signature:riwo.system.user.riwo.system.current_user_name -->

返回当前进程所属账户的名称。无法识别账户时，结果包含操作系统错误。

### `riwo::system::home_directory` <a name="riwo-system-user-riwo-system-home-directory"></a>

<!-- signature:riwo.system.user.riwo.system.home_directory -->

返回当前用户的主目录。无法确定目录时，结果包含操作系统错误。

### `riwo::system::expand_user_path` <a name="riwo-system-user-riwo-system-expand-user-path"></a>

<!-- signature:riwo.system.user.riwo.system.expand_user_path -->

将路径开头的 `~`、`~/` 或 `~\` 替换为当前用户的主目录。其他波浪号形式保持不变。

## 行为 <a name="behavior"></a>

expand_user_path() 展开路径开头的波浪号，可选地允许后面跟斜杠或反斜杠。它不会展开其他用户名称。使用路径前先检查 expected 结果。

## 错误和生命周期 <a name="errors"></a>

账户查询和路径展开可能失败，因此使用结果值之前要检查 expected。返回的字符串和路径拥有自身内容。

## 相关文档 <a name="related"></a>

- [System 文件示例](files-example.md)
- [System 模块](../modules/system-index.md)
