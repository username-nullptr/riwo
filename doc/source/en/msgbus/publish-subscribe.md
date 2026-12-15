This tutorial builds and runs the Msgbus `simple` example. You will open two local participants, subscribe to topics in two domains, publish messages, and observe the callbacks.

## Before you start {#before-you-start}

Use a supported C++20 toolchain and CMake 3.23 or newer. Start in the Riwo repository root. The `simple` example uses the local backend, so it does not require a D-Bus service, a multicast-capable network, or a second process. Msgbus is opt-in. The module overview is {{page:module.msgbus}}.

## Follow the example workflow {#example-workflow}

Each publication uses an [address]({{api:riwo.msgbus.address}}) to select the domain and topic. The subscriber receives a [message]({{api:riwo.msgbus.message}}) whose `text()` view it prints. This excerpt comes from `run()` in `examples/msgbus/simple.cpp`. It shows participants opening before their domains are registered, subscriptions being established before publication, and participants closing after domain registrations are removed.

{{snippet:msgbus.publish-subscribe.flow}}

## Steps {#steps}

1. Configure a clean build directory with Msgbus and examples enabled:

```sh
cmake -S . -B build-msgbus -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_EXAMPLES=ON -DRIWO_BUILD_MSGBUS=ON
```

2. Build the example target declared by `examples/CMakeLists.txt`:

```sh
cmake --build build-msgbus --config Release --target riwo.example.msgbus.simple --parallel
```

3. Run the executable from the repository root. On Windows use the `.exe` path shown here. On Linux and macOS omit `.exe`:

```sh
.\build-msgbus\output\examples\msgbus\simple.exe
```

```sh
./build-msgbus/output/examples/msgbus/simple
```

With a multi-configuration generator such as Visual Studio, insert `Release` between `msgbus` and `simple.exe` in the Windows path.

4. In `examples/msgbus/simple.cpp`, follow the order of operations. The program opens the default and `control` participants, registers both domains, subscribes to all topics in the default domain and to `control/device/status`, then publishes one message to each address. The subscriber callbacks use a separate `io_context`; the local backend queues delivery, and `callbacks.poll()` runs the queued callbacks. The program removes the domain registrations and closes both participants before returning.

## Verify {#verify}

The program exits with status 0 and prints one line for each publication. The callback order may vary:

```text
default/device/status = ready
control/device/status = enabled
```

If you need a peer in another process, use the backend examples described in {{page:module.msgbus}}. The local workflow here deliberately remains in one process.

## Troubleshooting {#troubleshooting}

If CMake cannot find `riwo.example.msgbus.simple`, check that both `RIWO_BUILD_MSGBUS` and `RIWO_BUILD_EXAMPLES` were enabled when configuring this build directory. If a previous configuration cached different options, configure a new directory such as `build-msgbus`.

This example does not need D-Bus. D-Bus is an optional integration for supported Unix systems and may be selected separately with `RIWO_MSGBUS_DBUS_SUPPORT`. A shared-library build on Windows may require the Riwo output `bin` directory on `PATH` before starting the executable.
