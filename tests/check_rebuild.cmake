cmake_minimum_required(VERSION 3.21)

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

set(build "${WORK_DIR}/build")
set(definitions "${WORK_DIR}/units.json")
set(generated "${build}/metaunits_generated/AppUnits")
set(app "${build}/bin/app${EXE_SUFFIX}")

file(REMOVE_RECURSE "${WORK_DIR}")
file(MAKE_DIRECTORY "${WORK_DIR}")
file(READ "${SOURCE_DIR}/tests/data/example_base.json" json)
file(WRITE "${definitions}" "${json}")

set(configure "${CMAKE_COMMAND}" -S "${SOURCE_DIR}/tests/rebuild" -B "${build}" -G "${GENERATOR}"
  "-DCMAKE_C_COMPILER=${C_COMPILER}" "-DCMAKE_MAKE_PROGRAM=${MAKE_PROGRAM}"
  "-DCMAKE_BUILD_TYPE=${CONFIG}" "-DMETAUNITS_SOURCE_DIR=${SOURCE_DIR}" "-DDEFINITIONS=${definitions}")
if(GENERATOR_PLATFORM)
  list(APPEND configure -A "${GENERATOR_PLATFORM}")
endif()
if(GENERATOR_TOOLSET)
  list(APPEND configure -T "${GENERATOR_TOOLSET}")
endif()
set(compile "${CMAKE_COMMAND}" --build "${build}" --config "${CONFIG}")

run(log ${configure})
run(log ${compile})
run(output "${app}")
require("${output}" "1 kPa 1000[\r\n]")
require("${output}" "5 % 1[\r\n]")

string(JSON count LENGTH "${json}" units)
string(JSON json SET "${json}" units ${count}
  "{\"enum\": \"MPa\", \"quantity\": \"Pressure\", \"symbol\": \"MPa\", \"scale\": 1000000}")
file(WRITE "${definitions}" "${json}")

# Only the build step: reconfiguration must be triggered by the changed input.
run(log ${compile})
run(output "${app}")
require("${output}" "2 MPa 1000000[\r\n]")
require("${output}" "6 % 1[\r\n]")

file(READ "${generated}/include/metaunits/types.h" c_enum)
require("${c_enum}" "MU_UNIT_MPa = 2,")
require("${c_enum}" "MU_UNIT_C = 3,")
file(READ "${generated}/include/metaunits/types.hpp" cpp_enum)
require("${cpp_enum}" " MPa = 2,")
require("${cpp_enum}" " C = 3,")
file(READ "${generated}/csharp/MetaUnits.Enums.g.cs" cs_enum)
require("${cs_enum}" " MPa = 2,")
require("${cs_enum}" " C = 3,")

run(log ${compile})
if(log MATCHES "metaunits\\.c")
  message(FATAL_ERROR "The table was recompiled without changes:\n${log}")
endif()
