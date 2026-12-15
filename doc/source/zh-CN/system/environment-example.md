`environment` 示例读取当前用户和主目录，设置一个环境变量，将其读回，然后在返回前删除该变量。

## 示例功能 <a name="what-it-does"></a>

如果查询成功，示例会输出当前用户和主目录。它将 `RIWO_SYSTEM_EXAMPLE` 设为 `available`，读取并输出该值，然后取消设置。环境变化仅作用于示例进程，不会修改父级 shell。

target 为 `riwo.example.system.environment`，源码是 [`examples/system/environment.cpp`](../../../../examples/system/environment.cpp)，依赖 `riwo.system`。程序不接受参数。设置环境变量失败时会向 stderr 输出错误并以非零状态退出。

<!-- snippet:system.environment.set-read-unset -->
[`examples/system/environment.cpp`](../../../../examples/system/environment.cpp)
<!-- /snippet -->

## 构建和运行 <a name="build-and-run"></a>

启用 System 和示例，然后构建并运行该 target：

```sh
cmake -S . -B build-system-environment -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_SYSTEM=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-system-environment --config Release --target riwo.example.system.environment --parallel
./build-system-environment/output/examples/system/environment
```

Windows 上使用 `environment.exe`。Visual Studio 多配置构建会将其放在 `output/examples/system/Release/`。共享库构建请将对应的 `output/bin` 路径加入 `PATH`。

在对应查询成功的主机上，输出包含 `Current user:`、`Home directory:` 和 `RIWO_SYSTEM_EXAMPLE: available`。成功设置变量后，程序以状态码 0 退出。

## 跟踪控制流程 <a name="control-flow"></a>

程序将用户和主目录查询视为可选结果，仅在成功时输出。随后调用 `environment::set()` 并检查其结果。`environment::get()` 返回 optional，因此示例会同时检查查询是否成功以及变量是否存在。最后调用 `unset()`。由于该变量属于示例进程，清理失败不会阻止程序退出。

[System 模块概览](../modules/system-index.md) 介绍 System 功能。[示例目录](../examples/catalog.md) 列出其他示例。
