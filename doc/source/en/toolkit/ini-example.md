The `ini` example loads a settings file, updates three values, writes the file synchronously, and reads back the server endpoint.

## What this example does {#what-it-does}

The program accepts an optional file path, defaulting to `riwo-example.ini` beside the executable. It loads an existing file when present, writes the host, port, and logging feature, then saves and prints the resulting endpoint:

{{snippet:toolkit.ini.load-sync}}

The target is `riwo.example.toolkit.ini`, source `examples/toolkit/ini.cpp`, and dependency `riwo.toolkit`. The executable may be invoked as `ini [file]`. The INI object's relative path resolves from the executable's directory. This example has a filesystem side effect. `sync()` creates or replaces the selected INI file, including overwriting existing content with the updated document. Pass a disposable path when trying it.

## Build and run {#build-and-run}

Configure Toolkit and examples, build the target, and pass a disposable path. The path is resolved beside the executable, under the build output directory:

```sh
cmake -S . -B build-toolkit -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF -DRIWO_BUILD_TOOLKIT=ON -DRIWO_BUILD_EXAMPLES=ON
cmake --build build-toolkit --config Release --target riwo.example.toolkit.ini --parallel
./build-toolkit/output/examples/toolkit/ini demo.ini
```

If `demo.ini` beside the executable does not exist, the program starts from an empty INI document and creates it. If the file already exists, it loads the values and replaces the three keys it writes. Successful output is similar to `Saved "demo.ini"` and `Server: 127.0.0.1:8080`, with path formatting dependent on the standard library. Load or save errors are printed to stderr and return status 1.

On Windows, run `build-toolkit/output/examples/toolkit/ini.exe demo.ini` for a single-configuration build or `build-toolkit/output/examples/toolkit/Release/ini.exe demo.ini` for Visual Studio. For shared builds, add `build-toolkit/output/bin` or its `Release` subdirectory to `PATH`.

## Follow the control flow {#control-flow}

`main()` chooses the first argument or the default path, constructs `riwo::toolkit::ini`, and calls `load_or(error)`. The no-argument overload uses the object's file name. It writes `server/host`, `server/port`, and `features/logging`, then calls `sync(error)` to persist the document before reading the host and port back. Either I/O failure prints the error and exits early. The default executor performs this example's operations synchronously.

The [Toolkit module overview]({{page:module.toolkit}}) introduces Toolkit's utility APIs. The [argument parsing tutorial]({{page:toolkit.parse-arguments}}) shows another Toolkit example.
