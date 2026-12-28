cmake_minimum_required(VERSION 3.21)
project(MetaUnitsExample LANGUAGES C CXX)

# Keeps a SHARED library next to the executables on Windows.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

# A real project would use add_subdirectory(external/meta-units).
add_subdirectory(../.. meta-units)

metaunits_add_library(MyUnits
    CONFIGURATION
        ../configurations/standard.json
        ../configurations/hvac.json
)

add_executable(c_app main.c)
target_link_libraries(c_app PRIVATE MyUnits)

add_executable(cpp_app main.cpp)
target_link_libraries(cpp_app PRIVATE MyUnits)
