# MetaUnits

**MetaUnits is a C11 library for working with physical quantities and units of measurement. Define your project's unit system in JSON, and it becomes part of the C, C++, C#, and Python APIs at build time.**

MetaUnits is built around **compile-time configuration**.

- **During configuration**, CMake validates the JSON, resolves references between quantities and units, and generates static C tables and consistent enumerations for all supported languages.
- **During compilation**, the definitions are built into the library. C, C++, and C# compilers flag references to removed enum members. Python resolves members at runtime.
- **At runtime**, the C core performs conversions and provides access to metadata and lists of compatible units. The application no longer needs the source JSON files.

The core includes a header-only C++20 wrapper and bindings for C# and Python. All three interfaces use the same C implementation of the conversion logic.

Building requires **CMake 3.21 or later**. Each library instance receives an explicit list of configuration files. You can use [examples/configurations/standard.json](examples/configurations/standard.json) as a starting point.

## Quick start

From the repository root, build the [C and C++ examples](examples/cmake) or run the [.NET 10 example](examples/dotnet/direct). Each uses the standard and HVAC configuration files to convert 1 kPa to approximately 101.972 mmH₂O.

```sh
cmake -S examples/cmake -B build/examples
cmake --build build/examples --config Release
```

```sh
dotnet run --project examples/dotnet/direct/DirectApp.csproj
```

The .NET build also needs CMake and a native C compiler. See [project integration](#project-integration) to use your own catalog.

## Conversions

Each unit defines a conversion to and from a reference value in SI units. To convert between units, MetaUnits applies the source unit's forward transformation followed by the target unit's inverse transformation. A new unit therefore needs only one relationship to SI to work with all compatible units.

For example, when converting velocity from kilometers per hour to centimeters per second, the intermediate value is in meters per second.

**72 km/h → 20 m/s → 2,000 cm/s**

In the formulas below, `x` is the value in the unit being defined, `y` is the SI value, `a` is the `scale` factor, and `b` is the `offset`. The `transform` field selects the transformation type.

| `transform` | To SI | From SI | Use case |
|---|---|---|---|
| `Linear` | `a*x` | `y/a` | Scales differ but share a zero point |
| `Affine` | `a*x + b` | `(y - b)/a` | Scales have different zero points |
| `Atan` | `atan(a*x)` | `tan(y)/a` | An angle is expressed as a ratio of rise to horizontal distance |
| `Exp10` | `10^(a*x + b)` | `(log10(y) - b)/a` | Values use a base-10 logarithmic scale |

### Linear: Scaling

This transformation suits most engineering units. The `scale` factor specifies how many SI units correspond to one unit being defined.

| Unit | SI unit | `scale` | Example |
|---|---|---:|---|
| Kilopascal | Pa | `1000` | 2.5 kPa = 2,500 Pa |
| Liter per second | m³/s | `0.001` | 250 L/s = 0.25 m³/s |
| Kilometer per hour | m/s | `0.2777777777777778` | 72 km/h = 20 m/s |

The default values are sufficient for the SI unit itself. For example, both `transform` and `scale` can be omitted for pascals.

### Affine: Offset Scales

Degrees Celsius and kelvins have the same interval size, but their zero points differ. To convert a temperature in °C to kelvins, add 273.15.

It is especially important to distinguish between **temperature** and **temperature difference**. They have the same dimension but different conversion rules.

| Quantity | `transform` | `scale` | `offset` | Example |
|---|---|---:|---:|---|
| Temperature in °C | `Affine` | `1` | `273.15` | 20 °C = 293.15 K |
| Temperature difference in °C | `Linear` | `1` | Omitted | Δt = 20 °C corresponds to 20 K |

If air warms from 10 to 30 °C, its temperature increases by 20 K. The scale offset cancels out when subtracting temperatures. It is useful to define separate `Temperature` and `TemperatureDifference` quantities in the configuration.

### Atan: Slope as an Angle

A slope expressed as a percentage is the ratio of rise to horizontal distance multiplied by 100. This ratio is the tangent of the angle, so the arctangent converts it to radians.

- For a slope in percent, use `scale = 0.01`. A 100% slope corresponds to π/4 radians, or 45°.
- For a slope in per mille, use `scale = 0.001`. A slope of 10 ‰ corresponds to approximately 0.01 radians, or 0.573°.
- For an angle in degrees, use `Linear` with `scale = 0.017453292519943295` (π/180).

The principal branch is (−π/2, π/2). The inverse returns signed infinity when the angle reduced modulo π is within one double-precision step (`DBL_EPSILON` radians) of ±π/2. The sign follows the reduced angle. Outside this tolerance the inverse uses the tangent directly. Very steep slopes can lose precision or round to a pole during conversion.

### Exp10: Logarithmic Scales

A power level in decibels depends on the chosen reference power. The reference is 1 W for dBW and 1 mW for dBm. An increase of 10 dB corresponds to a tenfold increase in power.

| Scale | `scale` | `offset` | Conversion to watts |
|---|---:|---:|---|
| dBW | `0.1` | `0` | 0 dBW = 1 W |
| dBm | `0.1` | `-3` | 0 dBm = 0.001 W, 30 dBm = 1 W |

In `Exp10`, the offset is part of the exponent. For dBm, the value `-3` accounts for the conversion from milliwatts to watts by a factor of 10⁻³.

In the inverse transformation, `log10(0)` produces negative infinity, and a negative argument produces `NaN`. Infinities, `NaN`, and overflow are handled by the standard math functions.

## Configuration Files

The `quantities` array defines physical quantities and their dimensions. In the `units` array, each unit refers to a quantity by its `quantity` name. The `enum` field specifies the identifier used in code, while `symbol` specifies the notation used in interfaces and reports.

The following example is a complete, standalone configuration.

```json
{
  "quantities": [
    {"enum": "Velocity", "dimension": {"m": 1, "s": -1}},
    {"enum": "Pressure", "dimension": {"kg": 1, "m": -1, "s": -2}}
  ],
  "units": [
    {"enum": "m_per_s", "quantity": "Velocity", "symbol": "m/s"},
    {"enum": "km_per_h", "quantity": "Velocity", "symbol": "km/h", "scale": 0.2777777777777778},
    {"enum": "cm_per_s", "quantity": "Velocity", "symbol": "cm/s", "scale": 0.01},
    {"enum": "Pa", "quantity": "Pressure", "symbol": "Pa"},
    {"enum": "mmH2O", "quantity": "Pressure", "symbol": "mmH₂O", "scale": 9.80665}
  ]
}
```

Files are combined in the order listed at build time. A unit can refer to a quantity in another file, even if that file is listed later. All files are specified explicitly, without a manifest or nested includes.

### Editor validation

In VS Code, associate the [JSON Schema](schema/metaunits.schema.json) with your configuration files in `.vscode/settings.json`. Adjust both paths to your workspace.

```json
{
  "json.schemas": [
    { "fileMatch": ["/config/*.json"], "url": "./external/meta-units/schema/metaunits.schema.json" }
  ]
}
```

Keep `$schema` out of the configuration itself. CMake checks cross-file references, duplicate identifiers and numeric limits during configuration. Strings cannot contain embedded NUL characters.

### Configuration Rules

- `enum` is an ASCII identifier. Names must be unique within quantities and within units. Avoid keywords of your target languages and names reserved by Python Enum (such as `mro`, `_name_`, and double-underscore names).
- `dimension` specifies integer exponents for the SI base units `m`, `kg`, `s`, `A`, `K`, `mol`, and `cd`, within the `int8` range. An empty object `{}` denotes a dimensionless quantity.
- The defaults are `transform = Linear`, `scale = 1`, and `offset = 0`. Transformation names are case-sensitive. The transformation type is not inferred from the unit name or the presence of `offset`.
- `scale` and `offset` must be finite `double` values. `scale` can be negative, but not zero.
- For `Linear` and `Atan`, the `offset` field is forbidden, even if it is zero.
- Unknown fields in the root object, a quantity, or a unit cause a configuration error.


## Project Integration

### C and C++ (CMake)

```cmake
project(MyApplication LANGUAGES C CXX)
add_subdirectory(external/meta-units)

metaunits_add_library(MyUnits
    CONFIGURATION
        config/common.json
        config/hvac.json
)

target_link_libraries(MyApplication PRIVATE MyUnits)
```

`metaunits_add_library(<name> [STATIC|SHARED] CONFIGURATION <file>...)`

- The default is `STATIC`. One target supports both C and C++.
- Relative paths are resolved from the source directory in which the function is called.
- The calling project must enable C. A C project does not need a C++ compiler. The target propagates the C++20 requirement if `CXX` is enabled when the function is called.
- With `add_subdirectory()`, MetaUnits only declares the function: it does not create targets, installation rules, or tests.
- Generated files are placed in `${CMAKE_CURRENT_BINARY_DIR}/metaunits_generated/<name>/`. After changing JSON, running `cmake --build` is sufficient.
- Link only one instance into a program: C function names are shared across instances.
- For `SHARED` on Windows, the DLL must be placed next to the executable, for example by setting `CMAKE_RUNTIME_OUTPUT_DIRECTORY`.

C and C++20 example: [examples/cmake](examples/cmake/CMakeLists.txt).

```sh
cmake -S examples/cmake -B build/examples
cmake --build build/examples
```

```cpp
#include <metaunits/metaunits.hpp>
using namespace metaunits;

double p = UnitConverter::convert(UnitType::kPa, UnitType::Pa, 1.0);    // 1000
const Unit& celsius = get(UnitType::C);                                  // invalid ID: std::out_of_range
for (const Unit& u : getCompatibleUnits(QuantityType::Pressure)) { /* u.symbol, u.scale */ }
```

```c
#include <metaunits/metaunits.h>

double p = mu_convert(MU_UNIT_kPa, MU_UNIT_Pa, 1.0);
mu_unit_span group = mu_get_compatible_units(MU_QUANTITY_Pressure);
```

Strings are UTF-8. To compare non-ASCII characters with string literals in MSVC, compile your code with `/utf-8`.


### C#

You need .NET, `cmake` 3.21 or later in `PATH`, and a C compiler. Import the wrapper through [MetaUnits.targets](MetaUnits.targets), not as a separate project: MetaUnits types are compiled into the importing project.

#### Direct Import

For a single-project application ([examples/dotnet/direct](examples/dotnet/direct/DirectApp.csproj)):

```xml
<Project Sdk="Microsoft.NET.Sdk">
  <PropertyGroup>
    <OutputType>Exe</OutputType>
    <TargetFramework>net10.0</TargetFramework>
  </PropertyGroup>

  <ItemGroup>
    <MetaUnitsConfiguration Include="config/common.json" />
    <MetaUnitsConfiguration Include="config/hvac.json" />
  </ItemGroup>

  <Import Project="../external/meta-units/MetaUnits.targets" />
</Project>
```

#### Shared Project for Multiple Consumers

If multiple projects need the types, import the targets once in a shared `MyUnits.csproj` and add a regular project reference from each consumer. Importing the targets into every project would create distinct, incompatible `UnitType` types.

```xml
<ItemGroup>
  <ProjectReference Include="../MyUnits/MyUnits.csproj" />
</ItemGroup>
```

Example `App → Physics / Reports → MyUnits`: [examples/dotnet/shared](examples/dotnet/shared/App/App.csproj).

```sh
dotnet run --project examples/dotnet/shared/App
dotnet publish examples/dotnet/shared/App
```

**Deploy the managed assembly and native library together.** Before the first native call, the C# bindings check the fingerprint returned by `mu_configuration_id()` against the generated value. A mismatch raises a `TypeInitializationException` with an inner `InvalidOperationException`. Rebuild both components if the catalog or ABI changes. Older native binaries without the new entry point must also be rebuilt.

The fingerprint includes the ordered generated records and an ABI version tag. Use it to detect mixed builds, and keep using string identifiers for persistent data.

`dotnet build` automatically configures, builds, and installs the native `metaunits_native` library and generates `MetaUnits.Enums.g.cs`. Both `build` and `publish` copy the library to their output directories. IDE background builds only generate the enumerations. Intermediate files are stored in the project's `$(IntermediateOutputPath)metaunits/` directory; IDE background builds use `metaunits-design/` next to it, so they can run alongside a regular build.

- Relative `MetaUnitsConfiguration` paths are resolved from the project directory.
- The repository can be located inside the project directory: its `.cs` files are excluded from the default glob patterns, and only `bindings/csharp/` is compiled.
- The native library is built for the platform and architecture of the default CMake generator. Cross-publishing for a different RID is not supported.

```csharp
using MetaUnits;

double pressure = Units.Convert(UnitType.kPa, UnitType.Pa, 1.0);
Unit unit = Units.GetUnit(UnitType.C);
Unit[] compatible = Units.GetCompatibleUnits(QuantityType.Temperature);
```

The wrapper uses P/Invoke and does not duplicate the conversion logic. `GetUnit` and `GetQuantity` throw `ArgumentOutOfRangeException` for unknown IDs; `Convert` returns `NaN` for incompatible units, and `GetCompatibleUnits` returns an empty array for an unknown quantity. Strings and arrays are copied into managed memory. C# tests run through CTest and require .NET SDK 10.

### Python

Build a self-contained `metaunits` package for Python 3.9+ from the repository root.
The wrapper uses the standard library's `ctypes`. Use a C compiler targeting the same
architecture as your Python interpreter.

```sh
cmake -S . -B build/python -DCMAKE_BUILD_TYPE=Release "-DMETAUNITS_CONFIGURATION=examples/configurations/standard.json;examples/configurations/hvac.json"
cmake --build build/python --config Release
cmake --install build/python --config Release --component metaunits_python --prefix dist
```

Run Python from `dist`, add `dist` to `PYTHONPATH`, or copy the entire `dist/metaunits`
directory next to your script.

```python
import metaunits as mu
from metaunits import UnitType as U, QuantityType as Q

pressure = mu.convert(U.kPa, U.mmH2O, 1.0)
print(pressure, mu.get_unit(U.mmH2O).symbol)  # 101.97162129779284 mmH₂O

for unit in mu.get_compatible_units(Q.Pressure):
    print(unit.identifier, unit.symbol)

saved = mu.get_unit(U.kPa).identifier
assert mu.find_unit(saved).type is U.kPa
assert mu.find_quantity("Pressure").type is Q.Pressure
```

`get_units()` and `get_quantities()` return tuples of immutable records in catalog order.
Lookup is case-sensitive and returns `None` for unknown identifiers. Use enum members
for conversions and metadata access. Passing a raw integer or the wrong enum raises
`TypeError`. Incompatible conversions return `NaN`.

After editing JSON, repeat the build and install steps and restart Python. Import checks
the generated configuration ID against the bundled native library before accessing
the catalog. A mismatch raises `ImportError`. No JSON files are needed at runtime.

## Compatibility and Serialization

- Units are compatible only when they belong to the same quantity. Matching dimensions are not enough: `C` and `delta_C` are incompatible.
- An invalid numeric ID produces `NULL`, an empty span, `0`, or `NaN`; an incompatible conversion produces `NaN`.
- In the standard catalog, `angle_coef` uses `Atan`; the type is defined by the data, not the name.
- Numeric identifiers are local to a configuration: changing its contents or order shifts them, and all consumers must be rebuilt. **Use string identifiers** (`"kPa"`) in stored data, not numbers or symbols.

The string identifier exactly matches the case-sensitive `enum` value in JSON. For example, the C enum value `MU_UNIT_kg_per_m3` is stored as `"kg_per_m3"`.

```c
/* Save */
const char* saved = mu_get_unit(MU_UNIT_kPa)->identifier;   /* "kPa" */
/* Restore: NULL if the unit does not exist */
const mu_unit* unit = mu_find_unit(saved);
```

```cpp
std::string_view saved = metaunits::identifier(metaunits::UnitType::kPa);
std::optional<metaunits::UnitType> unit = metaunits::findUnit("kPa");
```

```csharp
string saved = Units.GetUnit(UnitType.kPa).Identifier;
if (Units.TryFindUnit(saved, out Unit unit))
    Console.WriteLine(unit.Type);
```

For quantities, `mu_find_quantity`, `findQuantity`, and `TryFindQuantity` work the same way; unit and quantity names are independent. Lookup uses binary search, is case-sensitive, does not trim whitespace, and does not match symbols.

- Renaming an `enum` requires migrating stored data.
- Reusing an old name for a different unit changes the meaning of existing stored data.


## Tests

```sh
cmake -S . -B build -DMETAUNITS_BUILD_TESTS=ON
cmake --build build
ctest --test-dir build
```

`METAUNITS_BUILD_TESTS` is disabled by default. In VS Code, enable it in `cmake.configureSettings` and use the CMake Tools extension to build and run tests.
```json
{
  // settings.json

  "cmake.configureSettings": {
      "METAUNITS_BUILD_TESTS": true
  }
}
```

For multi-configuration generators, add `--config` when building and `-C` when running `ctest`. Python integration tests run when Python 3.9+ is available. .NET tests run when `dotnet` is found. Ported tests from the legacy project require GoogleTest (`find_package(GTest)`, without downloading it); the remaining checks work without it.

## Standalone Build

You can build the shared library and C# enumerations without a CMake consumer. Configuration fails if neither `METAUNITS_CONFIGURATION` nor tests are enabled.

```sh
cmake -S . -B build/native "-DMETAUNITS_CONFIGURATION=examples/configurations/standard.json;examples/configurations/hvac.json"
cmake --build build/native --config Release
cmake --install build/native --config Release --prefix dist
```

Relative paths are resolved from the repository root. The `dist` directory contains the library in `native/` and `generated/csharp/MetaUnits.Enums.g.cs`.

**All consumers that exchange numeric identifiers (C, C++, C#, Python, separate processes, and storage systems) must use the same set of files in the same order.**
