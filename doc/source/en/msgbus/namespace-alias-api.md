## Declarations {#declarations}

The Msgbus headers expose `riwo::concepts` through a namespace alias. This keeps the constraint names available in the Msgbus namespace without defining a second set of concepts.

## Header and CMake {#header-and-cmake}

Include `<riwo/msgbus/global.h>` for this alias. Link the `msgbus` component from an installed Riwo package.

```cmake
find_package(Riwo REQUIRED COMPONENTS msgbus)
target_link_libraries(my_app PRIVATE Riwo::msgbus)
```

### `riwo::msgbus::core_concepts` {#core-concepts-namespace-alias}

{{signature:riwo.msgbus.core-concepts}}

Use this alias when referring to shared Riwo concepts from Msgbus declarations, for example `riwo::msgbus::core_concepts::exec`. It names the same namespace as `riwo::concepts`, so concept identity and constraints are unchanged.

## Behavior {#behavior}

This is a compile-time name alias. It does not create a namespace object, change concept lookup, or affect runtime behavior.

## Errors {#errors}

The alias itself cannot fail at runtime. A constraint that names an unavailable or unsatisfied concept is diagnosed by the C++ compiler when the constrained declaration is used.

## Related APIs {#related}

- [`riwo::msgbus::concepts::callback_for`]({{api:riwo.msgbus.concepts.callback-for}}) describes the callback constraint exposed by Msgbus.
