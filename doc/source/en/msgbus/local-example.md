The Msgbus `local` example composes an operator, fan, dashboard, and audit subscriber over one in-process bus and worker pool.

## What this example does {#what-it-does}

The entry point starts an I/O thread and three callback workers, opens the `workshop` participant, starts the four cooperating roles, waits for three command and state rounds, and closes the bus. The operator advances only after it receives the expected state. The implementation spans `examples/msgbus/local.cpp` and `examples/msgbus/local/`.

{{snippet:msgbus.local.workflow}}

The target is `riwo.example.msgbus.local`, links `riwo.msgbus`, and takes no arguments. Its local backend runs the participants and callbacks within the executable.

## Build and run {#build-and-run}

Configure a clean build directory with Msgbus and examples enabled, then build and run the target from the repository root:

```sh
cmake -S . -B build-msgbus -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_MSGBUS=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-msgbus --config Release --target riwo.example.msgbus.local --parallel
./build-msgbus/output/examples/msgbus/local
```

On Windows, run `build-msgbus/output/examples/msgbus/local.exe`. A multi-configuration generator adds `Release` to the executable path. Add the matching `output/bin` directory to `PATH` when using shared libraries.

The program exits with status 0 after all three toggles. Output includes `[operator]`, `[fan]`, `[dashboard]`, and `[audit]` lines. Worker callbacks can interleave, while each command waits for its matching fan state.

## Follow the control flow {#control-flow}

`local.cpp` owns the I/O context, worker pool, participants, and task completion futures. `operator.cpp` publishes a reliable toggle and waits for the corresponding state before advancing. `fan.cpp` handles the toggle and publishes the new state. `dashboard.cpp` subscribes to the state topic, while `audit.cpp` subscribes to all topics. Both observers complete after their expected number of updates, then the entry point closes the participant.

The [Msgbus module overview]({{page:module.msgbus}}) describes backend choices. The [publish/subscribe tutorial]({{page:msgbus.publish-subscribe}}) explains the single-participant workflow.
