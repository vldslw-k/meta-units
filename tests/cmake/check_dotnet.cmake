cmake_minimum_required(VERSION 3.21)
include("${CMAKE_CURRENT_LIST_DIR}/common.cmake")

# vcvars exports Platform, which MSBuild would add to every output path.
unset(ENV{Platform})

# Build servers would keep the output pipes of execute_process open.
set(build "${DOTNET}" build --disable-build-servers)

function(write_project file import items)
  file(WRITE "${file}" "<Project Sdk=\"Microsoft.NET.Sdk\">
  <PropertyGroup>
    <OutputType>Exe</OutputType>
    <TargetFramework>net10.0</TargetFramework>
    <ImplicitUsings>enable</ImplicitUsings>
    <TreatWarningsAsErrors>true</TreatWarningsAsErrors>
  </PropertyGroup>
  <ItemGroup>${items}</ItemGroup>
  <Import Project=\"${import}\" />
</Project>
")
endfunction()

function(require_native directory)
  file(GLOB native "${directory}/*metaunits_native*")
  if(NOT native)
    message(FATAL_ERROR "No native library in ${directory}")
  endif()
endfunction()

file(REMOVE_RECURSE "${WORK_DIR}")

if(CASE STREQUAL "examples")
  # A copy of the repository has no leftovers of earlier builds.
  copy_repository("${WORK_DIR}/repo")
  set(examples "${WORK_DIR}/repo/examples/dotnet")

  # An IDE design-time build produces the enums without compiling the native library.
  run(log ${build} "${examples}/shared/MyUnits/MyUnits.csproj"
    -t:Compile -p:DesignTimeBuild=true -p:SkipCompilerExecution=true -p:ProvideCommandLineArgs=true)
  set(intermediate "${examples}/shared/MyUnits/obj/Debug/net10.0")
  set(dist "${intermediate}/metaunits-design/dist")
  file(GLOB native "${dist}/native/*")
  if(NOT EXISTS "${dist}/generated/csharp/MetaUnits.Enums.g.cs" OR native OR EXISTS "${intermediate}/metaunits")
    message(FATAL_ERROR "Unexpected design-time output in ${dist}: ${native}")
  endif()

  foreach(config Debug Release)
    run(log ${build} "${examples}/shared/App/App.csproj" -c ${config})
    set(out "${examples}/shared/App/bin/${config}/net10.0")
    require_native("${out}")
    run(output "${DOTNET}" "${out}/App.dll")
    require("${output}" "1000\\.000 mmH")
  endforeach()

  set(publish "${WORK_DIR}/published app")
  run(log "${DOTNET}" publish --disable-build-servers "${examples}/shared/App/App.csproj" -c Release -o "${publish}")
  require_native("${publish}")
  run(output "${CMAKE_COMMAND}" -E chdir "${publish}" "${DOTNET}" App.dll)
  require("${output}" "1000\\.000 mmH")

  run(log ${build} "${examples}/direct/DirectApp.csproj" -c Release)
  run(output "${DOTNET}" "${examples}/direct/bin/Release/net10.0/DirectApp.dll")
  require("${output}" "101[.,]972 mmH2O")

elseif(CASE STREQUAL "rebuild")
  # The repository lies inside the directory of the SDK project.
  set(app "${WORK_DIR}/my app")
  set(repo "${app}/external/meta-units")
  copy_repository("${repo}")
  foreach(directory tests examples bindings/csharp/bin bindings/csharp/obj)
    file(WRITE "${repo}/${directory}/Junk.cs" "#error captured by the consumer\n")
  endforeach()

  file(READ "${SOURCE_DIR}/tests/data/example_base.json" json)
  file(WRITE "${app}/config dir/base.json" "${json}")
  file(READ "${SOURCE_DIR}/tests/data/example_mmh2o.json" json)
  file(WRITE "${app}/config dir/extra.json" "${json}")

  file(WRITE "${app}/Program.cs" [=[
using System.Globalization;
using MetaUnits;

if (args.Length > 0 && args[0] == "expect-mismatch")
{
    try
    {
        Units.Convert(UnitType.kPa, UnitType.Pa, 1);
    }
    catch (TypeInitializationException e) when (
        e.InnerException is InvalidOperationException cause && cause.Message.Contains("MetaUnits catalog or ABI mismatch"))
    {
        return;
    }
    throw new Exception("Mismatched native catalog was accepted");
}

foreach (Unit unit in Units.GetUnits())
{
  UnitType first = Units.GetCompatibleUnits(unit.Quantity)[0].Type;
    Console.WriteLine(string.Create(CultureInfo.InvariantCulture,
    $"{(uint)unit.Type} {unit.Type} {unit.Symbol} {Units.IsCompatible(unit.Type, first)} {Units.Convert(unit.Type, first, 1.0)}"));
}

// Strings saved by an earlier build of the application.
string[] saved = { "C", "MPa" };
for (int index = 0; index < saved.Length; ++index)
{
  Console.WriteLine(Units.TryFindUnit(saved[index], out Unit found)
    ? $"saved{index} {(uint)found.Type}"
    : $"saved{index} none");
}
]=])

  set(import "external/meta-units/MetaUnits.targets")
  set(base_item "<MetaUnitsConfiguration Include=\"config dir\\base.json\" />")
  set(extra_item "<MetaUnitsConfiguration Include=\"config dir/extra.json\" />")
  set(dll "${app}/bin/Debug/net10.0/App.dll")

  write_project("${app}/App.csproj" "${import}" "${base_item}${extra_item}")
  run(log ${build} "${app}/App.csproj")
  run(output "${DOTNET}" "${dll}")
  require("${output}" "1 kPa kPa True 1000[\r\n]")
  require("${output}" "2 mmH2O [^\n]+ True 9\\.80665[\r\n]")
  require("${output}" "saved0 3[\r\n]")
  require("${output}" "saved1 none")

  # Keep the old native binary for a mismatched deployment after the next rebuild.
  file(GLOB native "${app}/bin/Debug/net10.0/*metaunits_native*")
  file(COPY "${native}" DESTINATION "${WORK_DIR}/old")

  string(JSON count LENGTH "${json}" units)
  string(JSON json SET "${json}" units ${count}
    "{\"enum\": \"MPa\", \"quantity\": \"Pressure\", \"symbol\": \"M-Pa\", \"scale\": 1000000}")
  file(WRITE "${app}/config dir/extra.json" "${json}")
  run(log ${build} "${app}/App.csproj")
  run(output "${DOTNET}" "${dll}")
  require("${output}" "3 MPa M-Pa True 1000000[\r\n]")
  require("${output}" "4 C [^\n]+ True 1[\r\n]")
  require("${output}" "saved0 4[\r\n]")
  require("${output}" "saved1 3[\r\n]")

  # Run an isolated copy so the next incremental build retains its normal timestamps.
  set(mixed "${WORK_DIR}/mixed")
  file(COPY "${app}/bin/Debug/net10.0/" DESTINATION "${mixed}")
  get_filename_component(binary "${native}" NAME)
  file(COPY_FILE "${WORK_DIR}/old/${binary}" "${mixed}/${binary}")
  run(output "${DOTNET}" "${mixed}/App.dll" expect-mismatch)

  write_project("${app}/App.csproj" "${import}" "${base_item}")
  run(log ${build} "${app}/App.csproj")
  run(output "${DOTNET}" "${dll}")
  if(output MATCHES "MPa|mmH2O")
    message(FATAL_ERROR "Stale units:\n${output}")
  endif()
  require("${output}" "2 C [^\n]+ True 1[\r\n]")
  require("${output}" "saved0 2[\r\n]")
  require("${output}" "saved1 none")

elseif(CASE STREQUAL "errors")
  set(project "${WORK_DIR}/App.csproj")
  set(import "${SOURCE_DIR}/MetaUnits.targets")
  set(item "<MetaUnitsConfiguration Include=\"${SOURCE_DIR}/tests/data/example_base.json\" />")
  file(WRITE "${WORK_DIR}/Program.cs" "System.Console.WriteLine();\n")

  write_project("${project}" "${import}" "")
  run_failure("add at least one" ${build} "${project}")

  write_project("${project}" "${import}" "<MetaUnitsConfiguration Include=\"missing.json\" />")
  run_failure("missing\\.json: file: does not exist" ${build} "${project}")

  write_project("${project}" "${import}" "${item}${item}")
  run_failure("example_base\\.json;duplicate quantity enum" ${build} "${project}")
else()
  message(FATAL_ERROR "Unknown case ${CASE}")
endif()
