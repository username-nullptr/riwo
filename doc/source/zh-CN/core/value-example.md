Core 的 `value` 示例会转换文本和数值、格式化消息，并检查一次失败的数值转换。

## 示例功能 <a name="what-it-does"></a>

示例将文本、整数和小数保存为 `riwo::value`。它把文本转换为整数、输出格式化值，并检查将非数字字符串转换为 `int` 的结果。代码摘自 [`examples/core/value.cpp`](../../../../examples/core/value.cpp)：

<!-- snippet:core.value.convert-and-format -->
[`examples/core/value.cpp`](../../../../examples/core/value.cpp)
<!-- /snippet -->

`riwo.example.core.value` target 链接 `riwo.core`，不需要参数，会将转换结果输出到标准输出，并返回 0。

## 构建和运行 <a name="build-and-run"></a>

配置示例并构建 value target：

```sh
cmake -S . -B build-core-value -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-core-value --config Release --target riwo.example.core.value --parallel
./build-core-value/output/examples/core/value
```

Windows 上运行 `build-core-value/output/examples/core/value.exe`。多配置生成器会将程序放在 `build-core-value/output/examples/core/Release/`。共享库构建时，将对应的 `output/bin` 目录加入 `PATH`。

输出包含 `42 as int: 42`、`3.5 as double: 3.5`、`answer = 42` 和 `Invalid conversion has value: false`。

## 跟踪控制流程 <a name="control-flow"></a>

`to_int()` 和 `to_double()` 返回可选转换结果，示例使用 `value_or()` 输出结果。格式化调用接收格式字符串和整数值。最后一次转换尝试将 `not-a-number` 转为 `int`，然后输出结果是否含有有效值。失败路径不会抛出异常，也不会终止程序。

其他示例见 [Core 模块概览](../modules/core-index.md)。
