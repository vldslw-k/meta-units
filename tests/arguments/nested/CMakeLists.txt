# Relative path with native separators: resolved against this directory.
if(WIN32)
  metaunits_add_library(U CONFIGURATION "my config\\pressure_only.json")
else()
  metaunits_add_library(U CONFIGURATION "my config/pressure_only.json")
endif()
add_executable(app ../../app.c)
target_link_libraries(app PRIVATE U)
