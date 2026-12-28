cmake_minimum_required(VERSION 3.21)
project(MetaUnitsConsumer LANGUAGES C CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
add_subdirectory("${METAUNITS_SOURCE_DIR}" metaunits)

metaunits_add_library(MyUnits ${LIBRARY_TYPE}
  CONFIGURATION "${METAUNITS_SOURCE_DIR}/examples/configurations/standard.json")

get_target_property(type MyUnits TYPE)
set(expected STATIC_LIBRARY)
if(LIBRARY_TYPE STREQUAL "SHARED")
  set(expected SHARED_LIBRARY)
endif()
if(NOT type STREQUAL expected)
  message(FATAL_ERROR "Unexpected library type ${type}")
endif()

foreach(source c_api.c cpp_api.cpp)
  get_filename_component(name ${source} NAME_WE)
  add_executable(${name} ../api/${source})
  target_include_directories(${name} PRIVATE ../support)
  target_link_libraries(${name} PRIVATE MyUnits)
endforeach()
