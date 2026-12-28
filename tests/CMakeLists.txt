if(MSVC)
  add_compile_options(/utf-8)
endif()

set(data "${CMAKE_CURRENT_SOURCE_DIR}/data")

metaunits_generate(TARGET mu_example NO_DEFAULT_DEFINITIONS GENERATE_CSHARP
  DEFINITIONS "${data}/example_base.json")
metaunits_generate(TARGET mu_extended NO_DEFAULT_DEFINITIONS
  DEFINITIONS "${data}/example_base.json" "${data}/example_mmh2o.json")
metaunits_generate(TARGET mu_reversed NO_DEFAULT_DEFINITIONS
  DEFINITIONS "${data}/example_mmh2o.json" "${data}/example_base.json")
metaunits_generate(TARGET mu_pressure NO_DEFAULT_DEFINITIONS
  DEFINITIONS "${data}/pressure_only.json")
metaunits_generate(TARGET mu_escaping NO_DEFAULT_DEFINITIONS
  DEFINITIONS "${data}/escaping.json")
metaunits_generate(TARGET mu_user DEFINITIONS "${data}/legacy_extra.json")
metaunits_generate(TARGET mu_transforms NO_DEFAULT_DEFINITIONS
  DEFINITIONS "${data}/transforms.json")
metaunits_generate(TARGET mu_transform_standard DEFINITIONS "${data}/transform_extra.json")

function(metaunits_add_test name source library)
  add_executable(${name} ${source})
  target_include_directories(${name} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/support")
  target_link_libraries(${name} PRIVATE ${library})
  add_test(NAME ${name} COMMAND ${name})
endfunction()

metaunits_add_test(c_api api/c_api.c MetaUnits::C)
metaunits_add_test(cpp_api api/cpp_api.cpp MetaUnits::Cpp)
metaunits_add_test(enum_c generation/enum.c mu_example)
metaunits_add_test(enum_cpp generation/enum.cpp mu_example_cpp)
metaunits_add_test(extension generation/extension.c mu_extended)
metaunits_add_test(extension_reversed generation/extension.c mu_reversed)
target_compile_definitions(extension_reversed PRIVATE MU_TEST_REVERSED)
metaunits_add_test(pressure_only generation/pressure_only.c mu_pressure)
metaunits_add_test(escaping generation/escaping.c mu_escaping)
metaunits_add_test(transforms transforms/transforms.c mu_transforms)
metaunits_add_test(transform_standard transforms/transform_standard.c mu_transform_standard)

add_test(NAME enum_csharp COMMAND "${CMAKE_COMMAND}"
  "-DCSHARP=${CMAKE_CURRENT_BINARY_DIR}/metaunits_generated/mu_example/csharp/MetaUnits.Enums.g.cs"
  -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/check_csharp.cmake")

find_program(METAUNITS_DOTNET_EXECUTABLE dotnet)
if(METAUNITS_DOTNET_EXECUTABLE)
  # Separate artifact directories keep the two native builds apart.
  add_test(NAME csharp_api COMMAND "${METAUNITS_DOTNET_EXECUTABLE}" run
    --project "${CMAKE_CURRENT_SOURCE_DIR}/csharp/MetaUnits.Tests.csproj"
    --configuration Release
    "-p:MetaUnitsDefinitions=${data}/transform_extra.json"
    "-p:ArtifactsPath=${CMAKE_CURRENT_BINARY_DIR}/csharp")
  add_test(NAME csharp_custom_catalog COMMAND "${METAUNITS_DOTNET_EXECUTABLE}" run
    --project "${CMAKE_CURRENT_SOURCE_DIR}/csharp/MetaUnits.Tests.csproj"
    --configuration Release
    "-p:MetaUnitsTestSource=Example.cs"
    "-p:MetaUnitsDefinitions=${data}/example_base.json"
    "-p:MetaUnitsNoDefaultDefinitions=true"
    "-p:ArtifactsPath=${CMAKE_CURRENT_BINARY_DIR}/csharp_example")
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
metaunits_add_error_test(zero_scale "scale must be non-zero" "${data}/error_scale.json")

foreach(case unknown case type linear_offset atan_offset default_offset unknown_unit unknown_quantity unknown_root overflow_scale overflow_offset)
  add_test(NAME transform_error_${case} COMMAND "${CMAKE_COMMAND}"
    "-DCASE=${case}"
    "-DWORK_DIR=${CMAKE_CURRENT_BINARY_DIR}/transform_errors/${case}"
    -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/invalid_transforms.cmake")
endforeach()

add_test(NAME rebuild COMMAND "${CMAKE_COMMAND}"
  "-DSOURCE_DIR=${PROJECT_SOURCE_DIR}"
  "-DWORK_DIR=${CMAKE_CURRENT_BINARY_DIR}/rebuild_work"
  "-DGENERATOR=${CMAKE_GENERATOR}"
  "-DGENERATOR_PLATFORM=${CMAKE_GENERATOR_PLATFORM}"
  "-DGENERATOR_TOOLSET=${CMAKE_GENERATOR_TOOLSET}"
  "-DMAKE_PROGRAM=${CMAKE_MAKE_PROGRAM}"
  "-DC_COMPILER=${CMAKE_C_COMPILER}"
  "-DCONFIG=$<CONFIG>"
  "-DEXE_SUFFIX=${CMAKE_EXECUTABLE_SUFFIX}"
  -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/check_rebuild.cmake")

find_package(GTest QUIET)
if(GTest_FOUND)
  include(GoogleTest)
  function(metaunits_add_gtest name source library)
    add_executable(${name} ${source})
    target_link_libraries(${name} PRIVATE ${library} GTest::gtest_main)
    gtest_discover_tests(${name} DISCOVERY_MODE PRE_TEST)
  endfunction()

  metaunits_add_gtest(UnitConverterTest legacy/UnitConverterTest.cpp MetaUnits::Cpp)
  metaunits_add_gtest(UnitsCompatibilityTest legacy/UnitsCompatibilityTest.cpp MetaUnits::Cpp)
  metaunits_add_gtest(UserUnitsTest legacy/UserUnitsTest.cpp mu_user_cpp)
else()
  message(WARNING "MetaUnits: GoogleTest not found, ported GoogleTest scenarios are skipped")
endif()
