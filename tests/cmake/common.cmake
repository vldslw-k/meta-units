cmake_minimum_required(VERSION 3.21)
include_guard()

# A single-config build without CMAKE_BUILD_TYPE passes an empty value.
if("${CONFIG}" STREQUAL "")
  set(CONFIG Debug)
endif()

function(run out)
  execute_process(COMMAND ${ARGN} RESULT_VARIABLE result OUTPUT_VARIABLE output ERROR_VARIABLE errors)
  if(NOT result EQUAL 0)
    message(FATAL_ERROR "Command failed: ${ARGN}\n${output}\n${errors}")
  endif()
  set(${out} "${output}" PARENT_SCOPE)
endfunction()

function(require text pattern)
  if(NOT text MATCHES "${pattern}")
    message(FATAL_ERROR "Expected '${pattern}' in:\n${text}")
  endif()
endfunction()

# The command must fail and report all the patterns (ARGN is the command after "--").
function(run_failure patterns)
  execute_process(COMMAND ${ARGN} RESULT_VARIABLE result OUTPUT_VARIABLE output ERROR_VARIABLE errors)
  if(result EQUAL 0)
    message(FATAL_ERROR "Command unexpectedly succeeded: ${ARGN}\n${output}")
  endif()
  # CMake wraps long error messages.
  string(REGEX REPLACE "[ \r\n]+" " " text "${output} ${errors}")
  foreach(pattern IN LISTS patterns)
    require("${text}" "${pattern}")
  endforeach()
endfunction()

# Configure command using the toolchain of the outer build.
function(configure_command out source build)
  set(command "${CMAKE_COMMAND}" -S "${source}" -B "${build}" -G "${GENERATOR}"
    "-DCMAKE_MAKE_PROGRAM=${MAKE_PROGRAM}" "-DCMAKE_BUILD_TYPE=${CONFIG}"
    "-DCMAKE_C_COMPILER=${C_COMPILER}" "-DCMAKE_CXX_COMPILER=${CXX_COMPILER}" --no-warn-unused-cli)
  if(GENERATOR_PLATFORM)
    list(APPEND command -A "${GENERATOR_PLATFORM}")
  endif()
  if(GENERATOR_TOOLSET)
    list(APPEND command -T "${GENERATOR_TOOLSET}")
  endif()
  set(${out} "${command}" PARENT_SCOPE)
endfunction()

# Executables of single- and multi-config generators.
function(run_app out build name)
  set(app "${build}/bin/${name}${EXE_SUFFIX}")
  if(NOT EXISTS "${app}")
    set(app "${build}/bin/${CONFIG}/${name}${EXE_SUFFIX}")
  endif()
  run(output "${app}")
  set(${out} "${output}" PARENT_SCOPE)
endfunction()

# Copies the parts of the repository which consumers use, without build artifacts.
function(copy_repository destination)
  file(COPY "${SOURCE_DIR}/CMakeLists.txt" "${SOURCE_DIR}/MetaUnits.targets" "${SOURCE_DIR}/cmake"
    "${SOURCE_DIR}/include" "${SOURCE_DIR}/src" "${SOURCE_DIR}/bindings" "${SOURCE_DIR}/examples"
    DESTINATION "${destination}"
    PATTERN bin EXCLUDE PATTERN obj EXCLUDE)
endfunction()
