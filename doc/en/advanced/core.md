# Core integration rules

[Advanced guide](README.md) · [简体中文](../../zh_CN/advanced/core.md)

## Select the header and scheduling path

| Task | Include | Rule |
| --- | --- | --- |
| Schedule work | `<riwo/core/execution.h>` | Use `post` to queue work. `dispatch` can run inline on a compatible context, so the caller must tolerate reentrancy. |
| Handle absence, failure, or formatting | `optional.h`, `expected.h`, `sys_expected.h`, `formatters.h` in `riwo/core/` | Include the interface you name. Use `sys_expected` where the result's error is a system error code. |
| Convert values or parse addresses | `<riwo/core/value.h>`, `url.h`, `percent_encoding.h` | Validate conversions and URL structure explicitly. Apply escaping to the component being built. |
| Transfer model data | `<riwo/core/serialization/codec.h>` and `<riwo/core/serialization/endian.h>` | Agree on type layout and byte order. Bound the frame length and element counts before calling a decoder on external data. |

Submit a delayed task with `post(duration, work)` or recurring work with `start_timer(period, work)`. Keep the returned canceller. Calling it stops future ticks once observed. Let a callback already running finish before releasing captured data or stopping the executor. Periodic work with slow ticks can produce closely spaced later callbacks. Choose the task's executor explicitly where completion order and affinity matter. [Shared executor rules](io-model.md) · [Timer example](../../../examples/core/execution.cpp)

## Handle input as values

A `value` stores text, even when constructed from a number. A failed conversion is an application input error when the field requires a number. Use the converted result only if it contains a value. The [value example](../../../examples/core/value.cpp) prints a successful conversion and a false result for `not-a-number`.

For a relative URL, validate and choose a base before calling `url::resolve`. Apply percent encoding to a path segment or other component before assembling the URL. When interpreting received URLs, parse their structure first and then decode the selected part. Keep these rules together with validation of the permitted schemes and destinations in the consuming module.

Use `executable::resolve` for resources relative to the binary. Choose [System](system.md) for per-user configuration or data paths. Toolkit's [typed configuration](toolkit.md) builds on Core values and tracks the source of the selected input.

## Frame and decode an application record

Link this example to `Riwo::core`. `RIWO_SERIALIZE_FIELDS` encodes fields in the declared order. The codec's decoded value carries the byte count consumed by the record. This program prints `42 7 in 6 bytes`.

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

Use a separate framing layer when reading records from a stream. Buffer one bounded frame, select the codec version from application metadata, decode at the frame's start offset, and verify the consumed count. Pass any bytes belonging to the next frame separately. Fixed integral fields use native representation. For interchange between architectures, define byte order and field widths in the wire format and perform the conversion explicitly. Check application size and count limits before decoding untrusted container lengths. A missing field or truncated scalar can raise an exception. Convert this to the input error expected by the consuming protocol.

[Codec API](../../../riwo/core/serialization/codec.h) · [Custom record handling](../../../riwo/core/serialization/detail/codec_custom.h) · [Byte order helpers](../../../riwo/core/serialization/endian.h)

## Choose a queue and define backpressure

~~~mermaid
flowchart TB
    Input["Producer has an item"] --> Space{"Queue admits item?"}
    Space -->|Yes| Admit["Keep item in queue"]
    Space -->|Full| Wait["Pause or reject at the producer"]
    Admit --> Drain["Consume and release capacity"]
~~~

| Outcome | Meaning and next step |
| --- | --- |
| `enqueue` or `emplace` returns false | Capacity prevented admission. Keep, reject, or retry the input according to the application's policy. |
| `dequeue` returns an empty optional | This attempt saw no available item. Stop when producer completion and data drainage are both established. |
| `force_emplace` succeeds | The operation may remove older items to make room. Observe its dropped-item count when loss matters. |
| Element construction throws | The queue remains usable and its size is unchanged by that construction. |
| Moving the result out of a dequeue throws | The element was removed. Handle the exception as a failed delivery and continue using the queue. |

The [bounded queue example](../../../examples/core/lock_free_queue.cpp) uses a fixed circular queue, a producer completion flag, and an explicit retry when the queue is full. It prints `Consumed 100 items`. Use a bounded wait strategy appropriate to your service if reattempting would monopolize an event-loop thread. A `size`, `empty`, or `full` observation is a concurrent snapshot. Synchronize producer shutdown before moving or destroying the queue.

For dynamic circular queues, `set_capacity` changes admission. Shrinking preserves existing entries and allocated storage. Call `compact` when the application needs an opportunity to reclaim storage. Its result reports progress, and later calls may reclaim a block once no operation still references it. Use balanced atomic locks by default. Reserve low-latency spinning for very short bounded thread critical sections. For coroutines, see the [suspending primitives](coroutines.md).

[Core design and queue internals](../detail/core.md) · [Core examples](../../../examples/README.md#core)
