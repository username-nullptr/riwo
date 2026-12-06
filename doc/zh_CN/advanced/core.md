# Core 接入规则

[进阶手册](README.md) · [English](../../en/advanced/core.md)

## 选择头文件和调度方式

| 任务 | 头文件 | 规则 |
| --- | --- | --- |
| 调度任务 | `<riwo/core/execution.h>` | 用 `post` 将工作排队。`dispatch` 可在兼容上下文即时运行，调用方需要允许重入。 |
| 表示缺失、失败或格式化 | `riwo/core/` 下的 `optional.h`、`expected.h`、`sys_expected.h`、`formatters.h` | 直接引入使用的接口。错误是系统错误码时可用 `sys_expected`。 |
| 转换值或解析地址 | `<riwo/core/value.h>`、`url.h`、`percent_encoding.h` | 显式校验转换结果和 URL 结构。按当前构建的部件选择转义方式。 |
| 传输数据模型 | `<riwo/core/serialization/codec.h>` 和 `<riwo/core/serialization/endian.h>` | 双方约定类型布局和字节序。解码外部输入前限制报文长度和元素数。 |

用 `post(duration, work)` 延时调度，用 `start_timer(period, work)` 运行周期任务。保存返回的取消句柄。观察到取消后会停止后续触发，释放捕获数据或停止执行器前还要等待已经开始的回调。周期回调耗时超过周期时，后续触发可能接连发生。执行顺序和归属有要求时显式指定执行器。 [公共执行规则](io-model.md) · [定时示例](../../../examples/core/execution.cpp)

## 处理输入值

即使从数值构造，`value` 也以文本保存。字段要求数字时，转换失败应作输入错误处理，只有转换结果有值才使用。[值示例](../../../examples/core/value.cpp)演示成功转换以及 `not-a-number` 的失败结果。

解析相对 URL 前选择并校验基准地址，再使用 `url::resolve`。构建 URL 时按路径段或其他部件编码。读取时先解析结构，再解码所需部件。使用 URL 的上层模块负责限制允许的 scheme 与目的地址。

相对可执行文件的资源路径用 `executable::resolve`。用户配置和数据目录见 [System](system.md)。需要追踪各字段的来源时，可使用 Toolkit 的[类型化配置](toolkit.md)。

## 为应用记录定界和解码

将下列例子链接 `Riwo::core`。`RIWO_SERIALIZE_FIELDS` 按声明顺序编码字段。解码结果附带这条记录实际消费的字节数。程序应打印 `42 7 in 6 bytes`。

~~~cpp
#include <riwo/core/serialization/codec.h>
#include <cstdint>
#include <iostream>

struct sample {
    std::uint32_t id {};
    std::uint16_t quality {};
    RIWO_SERIALIZE_FIELDS(id, quality)
};

int main()
try {
    auto bytes = riwo::streamer<sample>::encode({42, 7});
    auto decoded = riwo::streamer<sample>::decode(bytes);
    if (decoded.size != bytes.size())
        return 1;

    std::cout << decoded->id << ' ' << decoded->quality
              << " in " << decoded.size << " bytes\n";
    return 0;
}
catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 2;
}
~~~

从字节流读记录时，由单独的定界层先缓冲一帧有大小上限的数据，根据应用元数据选择编码版本，从帧起始偏移解码并核对消费长度。属于下一帧的字节另行保留。定长整数字段使用本机表示。如果需要跨架构传输，在线上格式中定义字节序和字段宽度，并显式转换。在解码不受信任的容器长度前，先校验应用允许的长度和元素个数。缺失字段或被截断的标量可能抛异常，在调用边界转换为消费方需要的输入错误。

[编码接口](../../../riwo/core/serialization/codec.h) · [自定义记录处理](../../../riwo/core/serialization/detail/codec_custom.h) · [字节序工具](../../../riwo/core/serialization/endian.h)

## 选择队列及背压行为

~~~mermaid
flowchart TB
    Input["生产者有待入队数据"] --> Space{"队列有空间？"}
    Space -->|是| Admit["队列持有数据"]
    Space -->|已满| Wait["暂停生产或拒绝"]
    Admit --> Drain["消费后释放容量"]
~~~

| 结果 | 含义与下一步 |
| --- | --- |
| `enqueue` 或 `emplace` 返回 false | 容量未能接纳本次数据，应用按自身约定保留、拒绝或重试输入。 |
| `dequeue` 返回空 optional | 本次尝试没有读到元素。确认生产者已结束且数据已取完后再退出。 |
| `force_emplace` 成功 | 可能会移除旧元素腾出空间，关心丢失时检查返回的移除数量。 |
| 构造元素抛异常 | 队列仍可继续使用，本次构造不改变队列大小。 |
| 出队时移动结果抛异常 | 该元素已经移除。将异常作为交付失败处理，队列仍可使用。 |

[有界队列示例](../../../examples/core/lock_free_queue.cpp)采用固定容量环形队列，通过生产者完成标志和满队列重试收尾，输出 `Consumed 100 items`。如果重试会长期占住事件循环，按服务要求选择有界等待策略。`size`、`empty`、`full` 都是并发快照。移动或销毁前先同步生产者和消费者的退出。

动态环形队列的 `set_capacity` 改变接纳上限。缩小容量保留现有元素和已分配存储。应用需要尝试释放存储时调用 `compact`。返回值反映本次进展，仍被访问的块可在之后继续回收。线程锁优先使用默认的平衡策略。低延迟自旋适用于极短且有界的线程临界区。协程等待使用[协程同步原语](coroutines.md)。

[Core 设计与队列内部](../detail/core.md) · [Core 示例](../../../examples/README.md#core)
