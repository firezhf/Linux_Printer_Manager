add_executable(lpm_unit_smoke unit/smoke_test.cpp)
target_include_directories(lpm_unit_smoke PRIVATE ${PROJECT_SOURCE_DIR}/src)
add_test(NAME lpm_unit_smoke COMMAND lpm_unit_smoke)
