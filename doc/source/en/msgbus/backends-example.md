The Msgbus `backends` example forwards binary temperature readings to a gateway and publishes alarm transitions to a local control domain.

## What this example does <a name="what-it-does"></a>

The default `local` mode routes telemetry in one process. The optional `udp` mode uses IPv4 multicast group `239.255.71.83`, selects an available local UDP port at startup, and uses a second telemetry participant as the receiver. Its multicast loopback setting lets the sensor and receiver exchange packets on the same host. UDP mode opens sockets and sends multicast datagrams. The gateway checks each one-byte reading, raises an alarm at 30 C, and clears it when readings fall below the threshold. The source is split across `examples/msgbus/backends.cpp` and `examples/msgbus/backends/`.

<!-- snippet:msgbus.backends.transport -->
[`examples/msgbus/backends.cpp`](../../../../examples/msgbus/backends.cpp)
<!-- /snippet -->

The target is `riwo.example.msgbus.backends`, links `riwo.msgbus`, and accepts `[local|udp]`, defaulting to `local`. UDP sends multicast traffic on the host's selected interface. It requires working IPv4 multicast support and multicast loopback, and a firewall or network policy may block it.

## Build and run <a name="build-and-run"></a>

Configure Msgbus and examples, then build the target:

```sh
cmake -S . -B build-msgbus -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_MSGBUS=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-msgbus --config Release --target riwo.example.msgbus.backends --parallel
./build-msgbus/output/examples/msgbus/backends local
```

To try the multicast path, run `./build-msgbus/output/examples/msgbus/backends udp`. The program opens UDP sockets, sends multicast datagrams to the local group, and exits with status 0 after the panel observes both alarm transitions. Expected lines include `[panel] control/alarm/state = raised` and then `cleared`.

On Windows, run `build-msgbus/output/examples/msgbus/backends.exe local` for a single-configuration build or `build-msgbus/output/examples/msgbus/Release/backends.exe local` for Visual Studio. For shared builds, add `build-msgbus/output/bin` or its `Release` subdirectory to `PATH`. Choose `udp` only on a host where local multicast is permitted.

## Follow the control flow <a name="control-flow"></a>

`main()` validates the transport argument and starts the coroutine workflow. `configure_udp()` binds an ephemeral UDP port and sets multicast hops to zero. `run()` opens the telemetry and control participants, installs the gateway and panel subscriptions, then runs the periodic sensor and panel wait concurrently. The gateway decodes the byte payload, tracks threshold crossings, and publishes only alarm state changes. All subscriptions and participants are closed before `verify()` checks that every expected sample arrived.

The [Msgbus module overview](../modules/msgbus-index.md) describes local and UDP backends. The [example catalog](../examples/catalog.md) lists all Msgbus targets.
