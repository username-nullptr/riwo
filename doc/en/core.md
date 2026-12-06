# Core

[User guide](README.md) · [简体中文](../zh_CN/core.md)

Core contains the execution loop and basic utilities used by every Riwo module. It is built by default. Link `Riwo::core` and include the header for the facility you use.

## Run the execution example

From the repository root with [examples enabled](build.md):

~~~sh
cmake --build build --config Release --target riwo.example.core.execution
./build/output/examples/core/execution
~~~

Watch the immediate work, queued work, delayed callback, and the recurring timer. A scheduled callback stops the timer and exits the example. On Windows use the executable path for your generator in the [build guide](build.md#locate-the-executable-on-your-generator).

## Post work with a validated value

~~~mermaid
flowchart TB
    Setting["Value stores text"] --> Conversion{"Integer conversion succeeded?"}
    Conversion -->|yes| Queue["post owns a copy of the integer"]
    Queue --> Loop["exec runs the callback"]
    Conversion -->|no| Error["Report bad input"]
~~~

Put the following in `main.cpp` of the application from the build guide. It prints `Scheduled value: 42`. Changing `42` to `no` exercises the invalid-input path.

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

`post` queues the callback and `exec` drives the default context. Use `exit` once the work you need has finished. `dispatch` can run immediately on a compatible context. `post` avoids an inline call. If a state update and the task must run in order, use the same owner strand and update the state before posting. In this example the callback captures a value, so it owns that number while queued.

## Find everyday utilities

| Need | Header | First action |
| --- | --- | --- |
| Convert a setting or header value | `<riwo/core/value.h>` | Check the result of `get<T>()` before using the converted value. |
| Parse or resolve a URL | `<riwo/core/url.h>` | Check `is_valid()` and supply a base when resolving a relative reference. |
| Resolve a file beside the binary | `<riwo/core/executable.h>` | Use Check the expected result from `executable::resolve`. |
| Match text or encode a URI component | `<riwo/core/wildcard.h>`, `<riwo/core/percent_encoding.h>` | See the algorithms example for input and output. |
| Protect a thread critical section | `<riwo/core/atomic_mutex.h>` | Use scoped ownership. For suspending waits, choose a coroutine primitive. |

[Core examples](../../examples/README.md#core) · [Advanced Core utilities](advanced/core.md) · [Execution and I/O](io-model.md)
