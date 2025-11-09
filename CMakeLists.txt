\
cmake_minimum_required(VERSION 3.5)
project(monitor)

set(CMAKE_CXX_STANDARD 17)
set(SOURCES
  main.cpp
  system.cpp
  linux_parser.cpp
  processor.cpp
  process.cpp
  ncurses_display.cpp
  format.cpp
)

add_executable(monitor ${SOURCES})
target_include_directories(monitor PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
find_package(Curses REQUIRED)
if(CURSES_FOUND)
  target_link_libraries(monitor PRIVATE ${CURSES_LIBRARIES})
else()
  target_link_libraries(monitor PRIVATE ncurses)
endif()
