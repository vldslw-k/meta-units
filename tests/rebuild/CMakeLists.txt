cmake_minimum_required(VERSION 3.21)
# C only: the core must not require a C++ compiler.
project(MetaUnitsRebuild LANGUAGES C)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_BINARY_DIR}/bin>")

add_subdirectory("${METAUNITS_SOURCE_DIR}" metaunits)
metaunits_generate(TARGET AppUnits NO_DEFAULT_DEFINITIONS GENERATE_CSHARP DEFINITIONS "${DEFINITIONS}")

add_executable(app app.c)
target_link_libraries(app PRIVATE AppUnits)
