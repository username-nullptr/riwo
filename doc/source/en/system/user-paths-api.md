Query the current user and expand paths that begin with a home-directory marker.

## Header and CMake {#header-and-cmake}

Include the public header and link the System component.

```cmake
find_package(Riwo CONFIG REQUIRED COMPONENTS system)
target_link_libraries(app PRIVATE Riwo::system)
```

## Declarations {#declarations}

Each entry shows the declaration from the installed header and explains its role.

### `riwo::system::current_user_name` {#riwo-system-user-riwo-system-current-user-name}

{{signature:riwo.system.user.riwo.system.current_user_name}}

Returns the account name of the process user. The result contains an operating-system error if the account cannot be identified.

### `riwo::system::home_directory` {#riwo-system-user-riwo-system-home-directory}

{{signature:riwo.system.user.riwo.system.home_directory}}

Returns the current user’s home directory. The result contains an operating-system error if the directory cannot be determined.

### `riwo::system::expand_user_path` {#riwo-system-user-riwo-system-expand-user-path}

{{signature:riwo.system.user.riwo.system.expand_user_path}}

Replaces a leading `~`, `~/`, or `~\` with the current user’s home directory. Other tilde forms are returned unchanged.

## Behavior {#behavior}

expand_user_path() expands a leading tilde, optionally followed by a slash or backslash. It does not expand another user’s name. Check the expected result before using the path.

## Errors and lifetime {#errors}

Account lookup and path expansion can fail, so check each returned expected before using its value. Returned strings and paths own their contents.

## Related documentation {#related}

- {{page:system.example.files}}
- {{page:module.system}}
