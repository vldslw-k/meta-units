cmake_minimum_required(VERSION 3.21)
include("${CMAKE_CURRENT_LIST_DIR}/common.cmake")

file(REMOVE_RECURSE "${WORK_DIR}")
set(build "${WORK_DIR}/build")
set(dist "${WORK_DIR}/dist")
set(data "${SOURCE_DIR}/tests/data")
configure_command(configure "${SOURCE_DIR}" "${build}")
run(log ${configure} "-DMETAUNITS_CONFIGURATION=${data}/example_base.json\;${data}/example_mmh2o.json")
run(log "${CMAKE_COMMAND}" --build "${build}" --config "${CONFIG}")
run(log "${CMAKE_COMMAND}" --install "${build}" --config "${CONFIG}"
  --prefix "${dist}" --component metaunits_python)

set(test "${PYTHON}" -I -B "${SOURCE_DIR}/tests/python/test_bindings.py" "${dist}")
run(log ${test})
# Simulate deploying fresh enums alongside an older native library.
run(log ${configure} "-DMETAUNITS_CONFIGURATION=${data}/pressure_only.json")
file(COPY_FILE "${build}/metaunits_generated/metaunits_native/python/_enums.py"
  "${dist}/metaunits/_enums.py")
run_failure("ImportError: MetaUnits catalog or ABI mismatch" ${test})
