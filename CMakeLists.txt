cmake_minimum_required(VERSION 3.21)
project(MetaUnits VERSION 0.1.0 LANGUAGES C)

option(METAUNITS_BUILD_TESTS "Build MetaUnits tests" ${PROJECT_IS_TOP_LEVEL})

include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/MetaUnitsGenerate.cmake")

metaunits_generate(TARGET metaunits)
add_library(MetaUnits::C ALIAS metaunits)
add_library(MetaUnits::Cpp ALIAS metaunits_cpp)
if(NOT PROJECT_IS_TOP_LEVEL)
  set_target_properties(metaunits PROPERTIES EXCLUDE_FROM_ALL TRUE)
endif()

if(METAUNITS_BUILD_TESTS)
  enable_language(CXX)
  enable_testing()
  add_subdirectory(tests)
endif()
