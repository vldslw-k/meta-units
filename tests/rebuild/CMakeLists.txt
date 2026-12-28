cmake_minimum_required(VERSION 3.21)
# C only: the core must not require a C++ compiler.
project(MetaUnitsRebuild LANGUAGES C)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

add_subdirectory("${METAUNITS_SOURCE_DIR}" metaunits)

# A subproject must only provide the function.
get_property(targets DIRECTORY "${METAUNITS_SOURCE_DIR}" PROPERTY BUILDSYSTEM_TARGETS)
get_property(directories DIRECTORY "${METAUNITS_SOURCE_DIR}" PROPERTY SUBDIRECTORIES)
if(targets OR directories OR TARGET MetaUnits::C)
  message(FATAL_ERROR "MetaUnits created targets on its own: ${targets} ${directories}")
endif()

metaunits_add_library(AppUnits CONFIGURATION ${CONFIGURATION})
get_target_property(type AppUnits TYPE)
if(NOT type STREQUAL "STATIC_LIBRARY")
  message(FATAL_ERROR "The default library type is ${type}")
endif()

add_executable(app app.c)
target_link_libraries(app PRIVATE AppUnits)
