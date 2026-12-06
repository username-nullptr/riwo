# 核心

[入门手册](README.md) · [English](../en/core.md)

Core 提供所有模块共用的执行循环和基础工具，默认构建。链接 `Riwo::core`，再按所用功能包含对应头文件。

## 运行执行示例

在仓库根目录[启用示例](build.md)后执行：

~~~sh
cmake --build build --config Release --target riwo.example.core.execution
./build/output/examples/core/execution
~~~

观察即时执行、排队、延时及周期回调。示例最后由已调度的回调停止定时器并退出。Windows 按生成器选择程序路径，见[构建说明](build.md#按生成器找到程序)。

## 将校验后的值交给任务

~~~mermaid
flowchart TB
    Setting["value 保存文本"] --> Conversion{"转换为整数成功？"}
    Conversion -->|成功| Queue["post 捕获整数副本"]
    Queue --> Loop["exec 运行回调"]
    Conversion -->|失败| Error["报告输入错误"]
~~~

将以下代码放到构建页应用的 `main.cpp`。程序打印 `Scheduled value: 42`。把 `42` 改成 `no` 可以观察转换失败的分支。

~~~cpp
#include <riwo/core/execution.h>
#include <riwo/core/value.h>
#include <iostream>

int main()
{
    const riwo::value setting = "42";
    auto count = setting.get<int>();
    if (!count) {
        std::cerr << "Expected an integer\n";
        return 1;
    }

    riwo::post([number = *count] {
        std::cout << "Scheduled value: " << number << '\n';
        riwo::exit();
    });
    return riwo::exec();
}
~~~

`post` 把回调排入队列，由 `exec` 驱动默认上下文。需要的工作完成后调用 `exit`。`dispatch` 在兼容上下文中可能即时执行。`post` 可以避免就地调用。状态更新与任务需要有明确先后顺序时，在同一所属 strand 上先更新，再提交任务。本例按值捕获整数，排队时回调自己持有它。

## 查找常用工具

| 需求 | 头文件 | 第一步 |
| --- | --- | --- |
| 转换设置或字段值 | `<riwo/core/value.h>` | 检查 `get<T>()` 的转换结果后再使用。 |
| 解析或合并 URL | `<riwo/core/url.h>` | 检查 `is_valid()`，解析相对引用时传入基准地址。 |
| 定位可执行文件旁的资源 | `<riwo/core/executable.h>` | 用 `executable::resolve`，检查 expected 结果。 |
| 文本匹配或 URL 部件编码 | `<riwo/core/wildcard.h>`、`<riwo/core/percent_encoding.h>` | 从算法示例查看输入与输出。 |
| 保护线程临界区 | `<riwo/core/atomic_mutex.h>` | 用作用域管理锁。需要挂起协程时选择协程同步原语。 |

[Core 示例](../../examples/README.md#core) · [Core 进阶工具](advanced/core.md) · [执行与 I/O](io-model.md)
