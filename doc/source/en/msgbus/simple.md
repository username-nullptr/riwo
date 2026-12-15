The `simple` Msgbus example uses two local participants to publish and receive messages in the default and a named domain. It demonstrates domain registration, topic subscriptions, asynchronous publish calls, and orderly participant shutdown.

## What this example does <a name="what-it-does"></a>

The program runs in one process and uses the local backend. It opens participants for the default domain and `control`, registers both domains, subscribes to all topics in the default domain and to `control/device/status`, then publishes one message to each address. Callback delivery is queued on a separate `asio::io_context`, which the example polls after publishing. The complete flow is extracted from the source:

<!-- snippet:msgbus.publish-subscribe.flow -->
[`examples/msgbus/simple.cpp`](../../../../examples/msgbus/simple.cpp)
<!-- /snippet -->

The entry point runs the coroutine on an `asio::io_context` and waits for completion. Since the local backend is used, this example needs no D-Bus service, multicast network, external process, or command-line arguments.

## Build and run <a name="build-and-run"></a>

From the repository root, configure a clean build directory with Msgbus and examples enabled, then build the example target:

```sh
cmake -S . -B build-msgbus -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_MSGBUS=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-msgbus --config Release --target riwo.example.msgbus.simple --parallel
```

Run the executable from the repository root. On Windows with a multi-configuration generator, use the `Release` directory in the executable path. Add the Riwo output directory to `PATH` when using shared libraries.

```powershell
$env:PATH = ".\build-msgbus\output\bin\Release;.\build-msgbus\output\bin;$env:PATH"
.\build-msgbus\output\examples\msgbus\Release\simple.exe
```

For a single-configuration Windows build, omit `Release` from the output path. On Linux and macOS, run:

```sh
./build-msgbus/output/examples/msgbus/simple
```

The program takes no arguments and exits with status 0. Its output contains one line for each published message:

```text
default/device/status = ready
control/device/status = enabled
```

## Follow the control flow <a name="control-flow"></a>

`run()` creates a default participant and a participant named `control`, then opens both with `riwo::use_awaitable`. `set_domain()` makes them available to the local routing layer. A subscription without an address listens to every topic in the default domain, while the second subscription selects `control/device/status` explicitly. The program publishes `ready` and `enabled` to the matching addresses. Local delivery is queued before `publish()` completes, so `callbacks.poll()` dispatches both callbacks. Finally, the example removes the domain registrations with `unset_domain()` and awaits closure of both participants.

The runnable source is [`examples/msgbus/simple.cpp`](../../../../examples/msgbus/simple.cpp). The [Msgbus module overview](../modules/msgbus-index.md) describes backends and domain routing, while the [publish and subscribe tutorial](publish-subscribe.md) walks through this workflow step by step.
