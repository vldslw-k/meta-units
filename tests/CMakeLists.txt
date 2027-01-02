if(MSVC)
  add_compile_options(/utf-8)
endif()

set(data "${CMAKE_CURRENT_SOURCE_DIR}/data")
set(standard "${PROJECT_SOURCE_DIR}/examples/configurations/standard.json")

metaunits_add_library(mu_standard CONFIGURATION "${standard}")
metaunits_add_library(mu_shared SHARED CONFIGURATION "${standard}")
metaunits_add_library(mu_example CONFIGURATION data/example_base.json)
metaunits_add_library(mu_extended CONFIGURATION "${data}/example_base.json" "${data}/example_mmh2o.json")
metaunits_add_library(mu_reversed CONFIGURATION "${data}/example_mmh2o.json" "${data}/example_base.json")
metaunits_add_library(mu_pressure CONFIGURATION "${data}/pressure_only.json")
metaunits_add_library(mu_escaping CONFIGURATION "${data}/escaping.json")
metaunits_add_library(mu_user CONFIGURATION "${standard}" "${data}/legacy_extra.json")
metaunits_add_library(mu_transforms CONFIGURATION "${data}/transforms.json")
metaunits_add_library(mu_transform_standard CONFIGURATION "${standard}" "${data}/transform_extra.json")

metaunits_add_library(mu_identifiers CONFIGURATION "${data}/identifiers.json")
metaunits_add_library(mu_single CONFIGURATION "${data}/single.json")

function(metaunits_add_test name source library)
  add_executable(${name} ${source})
  target_include_directories(${name} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/support")
  target_link_libraries(${name} PRIVATE ${library})
  add_test(NAME ${name} COMMAND ${name})
endfunction()

metaunits_add_test(c_api api/c_api.c mu_standard)
metaunits_add_test(cpp_api api/cpp_api.cpp mu_standard)
metaunits_add_test(c_api_shared api/c_api.c mu_shared)
metaunits_add_test(cpp_api_shared api/cpp_api.cpp mu_shared)
metaunits_add_test(enum_c generation/enum.c mu_example)
metaunits_add_test(enum_cpp generation/enum.cpp mu_example)
metaunits_add_test(extension generation/extension.c mu_extended)
metaunits_add_test(extension_reversed generation/extension.c mu_reversed)
target_compile_definitions(extension_reversed PRIVATE MU_TEST_REVERSED)
metaunits_add_test(pressure_only generation/pressure_only.c mu_pressure)
metaunits_add_test(escaping generation/escaping.c mu_escaping)
metaunits_add_test(identifiers_c generation/identifiers.c mu_identifiers)
metaunits_add_test(identifiers_cpp generation/identifiers.cpp mu_identifiers)
metaunits_add_test(identifiers_single generation/single.c mu_single)
metaunits_add_test(transforms transforms/transforms.c mu_transforms)
metaunits_add_test(transform_standard transforms/transform_standard.c mu_transform_standard)

add_test(NAME enum_csharp COMMAND "${CMAKE_COMMAND}"
  "-DCSHARP=${CMAKE_CURRENT_BINARY_DIR}/metaunits_generated/mu_example/csharp/MetaUnits.Enums.g.cs"
  -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/check_csharp.cmake")

set(toolchain_args
  "-DSOURCE_DIR=${PROJECT_SOURCE_DIR}"
  "-DGENERATOR=${CMAKE_GENERATOR}"
  "-DGENERATOR_PLATFORM=${CMAKE_GENERATOR_PLATFORM}"
  "-DGENERATOR_TOOLSET=${CMAKE_GENERATOR_TOOLSET}"
  "-DMAKE_PROGRAM=${CMAKE_MAKE_PROGRAM}"
  "-DC_COMPILER=${CMAKE_C_COMPILER}"
  "-DCXX_COMPILER=${CMAKE_CXX_COMPILER}"
  "-DCONFIG=$<CONFIG>"
  "-DEXE_SUFFIX=${CMAKE_EXECUTABLE_SUFFIX}")

# Runs a script which builds a separate project from a clean directory.
function(metaunits_add_script_test name script)
  add_test(NAME ${name} COMMAND "${CMAKE_COMMAND}" ${toolchain_args}
    "-DWORK_DIR=${CMAKE_CURRENT_BINARY_DIR}/work/${name}" ${ARGN}
    -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/${script}")
endfunction()

metaunits_add_script_test(rebuild check_rebuild.cmake)
metaunits_add_script_test(consumer_static check_consumer.cmake -DPROJECT=tests/consumer)
metaunits_add_script_test(consumer_shared check_consumer.cmake -DPROJECT=tests/consumer -DLIBRARY_TYPE=SHARED)
metaunits_add_script_test(example_cmake check_consumer.cmake -DPROJECT=examples/cmake)

foreach(case both unknown unknown_first missing_value empty no_name no_c missing_file directory paths top_level_empty)
  metaunits_add_script_test(arguments_${case} check_arguments.cmake -DCASE=${case})
endforeach()

find_program(METAUNITS_DOTNET_EXECUTABLE dotnet)
if(METAUNITS_DOTNET_EXECUTABLE)
  # Separate artifact directories keep the two native builds apart.
  foreach(catalog standard example identifiers)
    add_test(NAME csharp_${catalog} COMMAND "${METAUNITS_DOTNET_EXECUTABLE}" run
      --project "${CMAKE_CURRENT_SOURCE_DIR}/csharp/MetaUnits.Tests.csproj"
      --configuration Release
      "-p:MetaUnitsTestCatalog=${catalog}"
      "-p:ArtifactsPath=${CMAKE_CURRENT_BINARY_DIR}/csharp_${catalog}")
  endforeach()
  foreach(case rebuild errors examples)
    metaunits_add_script_test(dotnet_${case} check_dotnet.cmake
      "-DDOTNET=${METAUNITS_DOTNET_EXECUTABLE}" -DCASE=${case})
  endforeach()
endif()

function(metaunits_add_error_test name expected definitions)
  add_test(NAME config_error_${name} COMMAND "${CMAKE_COMMAND}"
    "-DDEFINITIONS=${definitions}"
    "-DOUTPUT_DIR=${CMAKE_CURRENT_BINARY_DIR}/config_errors/${name}"
    -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/generate.cmake")
  # CMake wraps long error messages at spaces.
  string(REPLACE " " "[ \r\n]+" expected "${expected}")
  set_tests_properties(config_error_${name} PROPERTIES PASS_REGULAR_EXPRESSION "${expected}")
endfunction()

metaunits_add_error_test(duplicate "duplicate unit enum"
  "${data}/example_base.json|${data}/error_duplicate.json")
metaunits_add_error_test(unknown_quantity "unknown quantity 'Missing'" "${data}/error_unknown_quantity.json")
metaunits_add_error_test(unknown_axis "unknown dimension axis 'g'" "${data}/error_unknown_axis.json")
metaunits_add_error_test(fractional_exponent "must be an integer" "${data}/error_fractional.json")
metaunits_add_error_test(nul "embedded NUL" "${data}/error_nul.json")
metaunits_add_error_test(zero_scale "scale must be non-zero" "${data}/error_scale.json")

foreach(case unknown case type linear_offset atan_offset default_offset unknown_unit unknown_quantity unknown_root overflow_scale overflow_offset)
  add_test(NAME transform_error_${case} COMMAND "${CMAKE_COMMAND}"
    "-DCASE=${case}"
    "-DWORK_DIR=${CMAKE_CURRENT_BINARY_DIR}/transform_errors/${case}"
    -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/invalid_transforms.cmake")
endforeach()

find_package(GTest QUIET)
if(GTest_FOUND)
  include(GoogleTest)
  function(metaunits_add_gtest name source library)
    add_executable(${name} ${source})
    target_link_libraries(${name} PRIVATE ${library} GTest::gtest_main)
    gtest_discover_tests(${name} DISCOVERY_MODE PRE_TEST)
  endfunction()

  metaunits_add_gtest(UnitConverterTest legacy/UnitConverterTest.cpp mu_standard)
  metaunits_add_gtest(UnitsCompatibilityTest legacy/UnitsCompatibilityTest.cpp mu_standard)
  metaunits_add_gtest(UserUnitsTest legacy/UserUnitsTest.cpp mu_user)
else()
  message(WARNING "MetaUnits: GoogleTest not found, ported GoogleTest scenarios are skipped")
endif()

find_package(Python3 3.9 QUIET COMPONENTS Interpreter)
if(Python3_Interpreter_FOUND AND NOT CMAKE_CROSSCOMPILING)
  metaunits_add_script_test(python_bindings check_python.cmake "-DPYTHON=${Python3_EXECUTABLE}")
endif()
