file(GLOB_RECURSE LPM_SOURCES CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
add_executable(printer-manager ${LPM_SOURCES})
target_include_directories(printer-manager PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(printer-manager PRIVATE PkgConfig::GTK4 PkgConfig::CUPS)
target_compile_options(printer-manager PRIVATE -Wall -Wextra -Wpedantic)
