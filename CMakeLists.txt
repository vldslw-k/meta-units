cmake_minimum_required(VERSION 3.21)
project(MetaUnits VERSION 0.1.0 LANGUAGES NONE)

include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/MetaUnitsGenerate.cmake")

# As a subproject MetaUnits only provides metaunits_add_library().
if(NOT PROJECT_IS_TOP_LEVEL)
  return()
endif()

set(METAUNITS_CONFIGURATION "" CACHE STRING "Definition files of the metaunits_native library")
option(METAUNITS_BUILD_TESTS "Build MetaUnits tests" OFF)

if(METAUNITS_CONFIGURATION STREQUAL "" AND NOT METAUNITS_BUILD_TESTS)
  message(FATAL_ERROR "MetaUnits: nothing to build. Set -DMETAUNITS_CONFIGURATION=<file.json>[;<file.json>...] "
    "(see examples/configurations/) or -DMETAUNITS_BUILD_TESTS=ON. "
    "In your own CMake project use add_subdirectory() and metaunits_add_library().")
endif()
enable_language(C)

if(NOT METAUNITS_CONFIGURATION STREQUAL "")
  metaunits_add_library(metaunits_native SHARED CONFIGURATION ${METAUNITS_CONFIGURATION})
  install(TARGETS metaunits_native RUNTIME DESTINATION native LIBRARY DESTINATION native)
  install(FILES "${CMAKE_CURRENT_BINARY_DIR}/metaunits_generated/metaunits_native/csharp/MetaUnits.Enums.g.cs"
    DESTINATION generated/csharp COMPONENT metaunits_enums)

  # Keep the Python package relocatable and out of the default .NET install.
  install(FILES bindings/python/__init__.py
    "${CMAKE_CURRENT_BINARY_DIR}/metaunits_generated/metaunits_native/python/_enums.py"
    "$<TARGET_FILE:metaunits_native>"
    DESTINATION metaunits COMPONENT metaunits_python EXCLUDE_FROM_ALL)
endif()

if(METAUNITS_BUILD_TESTS)
  enable_language(CXX)
  enable_testing()
  add_subdirectory(tests)
endif()
