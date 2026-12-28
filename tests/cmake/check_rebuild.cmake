cmake_minimum_required(VERSION 3.21)
include("${CMAKE_CURRENT_LIST_DIR}/common.cmake")

set(build "${WORK_DIR}/build")
# The second file refers to a quantity of the first one.
set(base "${WORK_DIR}/config dir/base.json")
set(extra "${WORK_DIR}/config dir/extra.json")
set(generated "${build}/metaunits_generated/AppUnits")

file(REMOVE_RECURSE "${WORK_DIR}")
file(MAKE_DIRECTORY "${WORK_DIR}/config dir")
file(READ "${SOURCE_DIR}/tests/data/example_base.json" json)
file(WRITE "${base}" "${json}")
file(READ "${SOURCE_DIR}/tests/data/example_mmh2o.json" json)
file(WRITE "${extra}" "${json}")

configure_command(configure "${SOURCE_DIR}/tests/rebuild" "${build}")
list(APPEND configure "-DMETAUNITS_SOURCE_DIR=${SOURCE_DIR}")
set(compile "${CMAKE_COMMAND}" --build "${build}" --config "${CONFIG}")

run(log ${configure} "-DCONFIGURATION=${base}\;${extra}")
run(log ${compile})
run_app(output "${build}" app)
require("${output}" "1 kPa 1 1000[\r\n]")
require("${output}" "6 % 1 1[\r\n]")
require("${output}" "find C 3[\r\n]")
require("${output}" "find MPa none")

string(JSON count LENGTH "${json}" units)
string(JSON json SET "${json}" units ${count}
  "{\"enum\": \"MPa\", \"quantity\": \"Pressure\", \"symbol\": \"M-Pa\", \"scale\": 1000000}")
file(WRITE "${extra}" "${json}")

# Only the build step: reconfiguration must be triggered by the changed input.
run(log ${compile})
run_app(output "${build}" app)
require("${output}" "3 M-Pa 1 1000000[\r\n]")
require("${output}" "find C 4[\r\n]")
require("${output}" "find MPa 3[\r\n]")

file(READ "${generated}/include/metaunits/types.h" c_enum)
require("${c_enum}" "MU_UNIT_MPa = 3,")
require("${c_enum}" "MU_UNIT_C = 4,")
file(READ "${generated}/include/metaunits/types.hpp" cpp_enum)
require("${cpp_enum}" " MPa = 3,")
require("${cpp_enum}" " C = 4,")
file(READ "${generated}/csharp/MetaUnits.Enums.g.cs" cs_enum)
require("${cs_enum}" " MPa = 3,")
require("${cs_enum}" " C = 4,")

run(log ${compile})
if(log MATCHES "metaunits\\.c")
  message(FATAL_ERROR "The table was recompiled without changes:\n${log}")
endif()

# Remove a file from the list.
run(log ${configure} "-DCONFIGURATION=${base}")
run(log ${compile})
run_app(output "${build}" app)
if(output MATCHES "M-Pa|mmH")
  message(FATAL_ERROR "Stale units:\n${output}")
endif()
require("${output}" "2 [^ ]+C 1 1[\r\n]")
require("${output}" "find C 2[\r\n]")
require("${output}" "find MPa none")
file(READ "${generated}/csharp/MetaUnits.Enums.g.cs" cs_enum)
if(cs_enum MATCHES "MPa|mmH2O")
  message(FATAL_ERROR "Stale C# enums:\n${cs_enum}")
endif()
