The `topic_state` example models an authoritative fan controller and two panels that edit a versioned configuration. Its default mode runs a deterministic, in-process workflow.

## What this example does <a name="what-it-does"></a>

The local mode starts a fan authority at 30%, lets two replicas draft different values from the same revision, commits the first draft, observes the resulting conflict on the second replica, rebases the retained draft, and commits it. A replica joining afterward refreshes the latest value. The roles and argument dispatch are shown in the entry point:

<!-- snippet:msgbus.topic-state.roles -->
[`examples/msgbus/topic_state.cpp`](../../../../examples/msgbus/topic_state.cpp)
<!-- /snippet -->

The target is `riwo.example.msgbus.topic_state`, built from `examples/msgbus/topic_state.cpp` and the `examples/msgbus/topic_state/` sources. It links `riwo.msgbus`. The executable defaults to the local backend. The alternate `[device|panel <id>]` roles use UDP and wait for terminal input. `device` waits for Enter. `panel <id>` accepts `set <0-100>`, `commit`, `rebase`, `resolve`, and `quit` commands.

## Build and run <a name="build-and-run"></a>

Configure Msgbus and examples, then build and run the default deterministic workflow:

```sh
cmake -S . -B build-msgbus -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_MSGBUS=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-msgbus --config Release --target riwo.example.msgbus.topic_state --parallel
./build-msgbus/output/examples/msgbus/topic_state
```

The local run exits with status 0 and prints revisions, the retained 60% draft after conflict, and the late panel's current value. It operates with an in-process backend.

On Windows, run `build-msgbus/output/examples/msgbus/topic_state.exe` for a single-configuration build or `build-msgbus/output/examples/msgbus/Release/topic_state.exe` for Visual Studio. For shared builds, add `build-msgbus/output/bin` or its `Release` subdirectory to `PATH`.

The interactive roles require two processes on hosts that can exchange IPv4 multicast. They use multicast group `239.255.71.83`, UDP port `57183`, and multicast loopback. Run the device first, then connect a panel with a unique replica ID:

```sh
./build-msgbus/output/examples/msgbus/topic_state device
./build-msgbus/output/examples/msgbus/topic_state panel panel-a
```

Stop the device by pressing Enter, and leave a panel with `quit`. Both processes use the backend's default multicast settings.

## Follow the control flow <a name="control-flow"></a>

`main()` validates the role and starts one I/O runner. All roles use the same `topic-state-example` domain. It selects UDP only outside local mode, opens the participant, dispatches to the scripted demo or interactive role, and closes the bus. In local mode, `run_local_demo()` creates the authority and two replicas, checks application acknowledgements with a five-second timeout, and asserts the expected conflict and rebase outcomes. In device mode, `open_fan()` validates one-byte speeds from 0 through 100 and reports the applied setting immediately. In panel mode, the replica refreshes its snapshot and maps each terminal command to a draft, commit, rebase, or resolution operation.

The [Msgbus module overview](../modules/msgbus-index.md) describes the transport layer. The [publish/subscribe tutorial](publish-subscribe.md) introduces participants and topics.
