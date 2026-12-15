Core 的 `algorithms` 示例会对字符串进行百分号编码，并计算通配符模式与库文件名的匹配权重。

## 示例功能 <a name="what-it-does"></a>

程序调用 `riwo::to_percent_encoding()` 编码 `hello world`，再通过 `riwo::wildcard_match()` 将 `libexample.so.1` 与模式 `lib*.so*` 匹配。代码摘自 [`examples/core/algorithms.cpp`](../../../../examples/core/algorithms.cpp)：

<!-- snippet:core.algorithms.percent-and-wildcard -->
[`examples/core/algorithms.cpp`](../../../../examples/core/algorithms.cpp)
<!-- /snippet -->

`riwo.example.core.algorithms` target 链接 `riwo.core`，不接受参数，将两项结果输出到标准输出，并返回 0。

## 构建和运行 <a name="build-and-run"></a>

在仓库根目录配置示例并构建该 target：

```sh
cmake -S . -B build-core-algorithms -DCMAKE_BUILD_TYPE=Release -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-core-algorithms --config Release --target riwo.example.core.algorithms --parallel
./build-core-algorithms/output/examples/core/algorithms
```

Windows 上运行 `build-core-algorithms/output/examples/core/algorithms.exe`。多配置生成器会在可执行文件路径中加入 `Release`。使用共享库时，将对应的 `output/bin` 目录加入 `PATH`。

预期输出 `Percent encoding: hello%20world` 和一个正值的 `Wildcard match weight`。匹配权重是该模式和候选名称的评分结果。

## 跟踪控制流程 <a name="control-flow"></a>

程序将 UTF-8 字符串传给百分号编码工具并输出结果。随后用包含 `*` 通配符的模式匹配共享库文件名，再输出匹配权重。示例不访问文件系统或网络。

[Core 模块概览](../modules/core-index.md) 提供其他 Core 示例和参考入口。
