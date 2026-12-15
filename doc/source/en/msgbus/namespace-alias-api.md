## Declarations <a name="declarations"></a>

The Msgbus headers expose `riwo::concepts` through a namespace alias. This keeps the constraint names available in the Msgbus namespace without defining a second set of concepts.

## Header and CMake <a name="header-and-cmake"></a>

Include `<riwo/msgbus/global.h>` for this alias. Link the `msgbus` component from an installed Riwo package.

```cmake
find_package(Riwo REQUIRED COMPONENTS msgbus)
target_link_libraries(my_app PRIVATE Riwo::msgbus)
```

### `riwo::msgbus::core_concepts` <a name="core-concepts-namespace-alias"></a>

<!-- signature:riwo.msgbus.core-concepts -->

Use this alias when referring to shared Riwo concepts from Msgbus declarations, for example `riwo::msgbus::core_concepts::exec`. It names the same namespace as `riwo::concepts`, so concept identity and constraints are unchanged.

## Behavior <a name="behavior"></a>

This is a compile-time name alias. It does not create a namespace object, change concept lookup, or affect runtime behavior.

## Errors <a name="errors"></a>

The alias itself cannot fail at runtime. A constraint that names an unavailable or unsatisfied concept is diagnosed by the C++ compiler when the constrained declaration is used.

## Related APIs <a name="related"></a>

- [`riwo::msgbus::concepts::callback_for`](options-callback-errors-api.md#concepts.callback-for) describes the callback constraint exposed by Msgbus.
