Riwo 安装包会为构建时启用的组件导出 CMake 目标。本页创建一个小型应用程序，让 CMake 查找 [Core](../modules/core-index.md) 并链接导入目标 `Riwo::core`。

## 概览 <a name="overview"></a>

Riwo 会将 `RiwoConfig.cmake`、版本文件和 `RiwoTargets.cmake` 安装到安装前缀下的 CMake 包目录。配置使用者项目时，将 `CMAKE_PREFIX_PATH` 设为该前缀；也可以将 `Riwo_DIR` 直接设为包含 `RiwoConfig.cmake` 的目录。

包使用小写组件名和带命名空间的导入目标，例如组件 `core` 和目标 `Riwo::core`。只有 Riwo 构建时启用的库才可被查找。组件名称和依赖关系见[模块概览](introduction.md#overview)。

## 创建使用者项目 <a name="behavior"></a>

创建一个包含以下两个文件的目录。将 `/absolute/path/to/riwo-install` 替换为传给 `cmake --install` 的安装前缀。

`CMakeLists.txt`：

```cmake
cmake_minimum_required(VERSION 3.23)
project(riwo_consumer LANGUAGES CXX)

find_package(Riwo CONFIG REQUIRED COMPONENTS core)

add_executable(consumer main.cpp)
target_link_libraries(consumer PRIVATE Riwo::core)
```

`main.cpp`：

```cpp
#include <riwo/core/execution.h>
#include <iostream>

int main()
{
	riwo::post([] {
		std::cout << "Riwo Core is running\n";
		riwo::exit();
	});
	return riwo::exec();
}
```

在使用者项目目录中配置并构建：

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH=/absolute/path/to/riwo-install -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
```

`Riwo::core` 会提供头文件搜索路径、[Core](../modules/core-index.md) 的传递依赖和 C++20 编译特性。使用此安装包流程时，不需要手工添加仓库头文件路径或单独链接 Asio。

## 验证和排错 <a name="related"></a>

运行生成的 `consumer` 程序。它会输出 `Riwo Core is running`，然后在 `riwo::exit()` 停止事件循环后退出。在 Windows 上，请使用 `.exe` 文件名。运行共享库构建的程序时，确保系统能找到安装后的 Riwo 运行库。Unix 共享库会在模块库之间使用相对于当前库的搜索路径。

如果 CMake 找不到 Riwo，请确认 `CMAKE_PREFIX_PATH` 指向安装前缀，而不是 `include` 目录；也可以将 `Riwo_DIR` 设为精确的包目录。如果 CMake 报告缺少组件，请使用对应的 `RIWO_BUILD_<COMPONENT>=ON` 选项重新构建并安装 Riwo。更多信息见[构建指南](build-install.md)、[CMake 选项](../cmake/options-reference.md)和[Core API 页面](../core/execution-api.md)。
