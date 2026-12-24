cmake_minimum_required(VERSION 3.21)

include("${CMAKE_CURRENT_LIST_DIR}/../../cmake/MetaUnitsGenerate.cmake")
string(REPLACE "|" ";" definitions "${DEFINITIONS}")
metaunits_write_sources("${OUTPUT_DIR}" FALSE ${definitions})
