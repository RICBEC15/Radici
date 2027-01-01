cmake_minimum_required(VERSION 3.20)
project(RadiciSim VERSION 0.1.0 LANGUAGES CXX)

# Engine-independent simulation core for Radici. Unreal wraps this later as Source/RadiciSim.

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()

add_library(radici_sim STATIC
  src/genome.cpp
  src/culture.cpp
  src/simulation.cpp
  src/save.cpp
  src/missions.cpp
  src/mission_data.cpp
  src/mission_bot.cpp
  ../character/src/json.cpp   # the one JSON reader of the project
)
target_include_directories(radici_sim PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_include_directories(radici_sim PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../character/include)

if(MSVC)
  target_compile_options(radici_sim PRIVATE /W4 /permissive-)
  # Determinism: no fast-math style float contraction (the sim uses fixed-point, this is belt and braces).
  target_compile_options(radici_sim PRIVATE /fp:precise)
else()
  target_compile_options(radici_sim PRIVATE -Wall -Wextra -Wpedantic -Wshadow -ffp-contract=off)
endif()

find_package(Threads REQUIRED)
add_executable(radici_headless tools/headless.cpp)
target_link_libraries(radici_headless PRIVATE radici_sim Threads::Threads)
add_executable(radici_missions tools/missions.cpp)
target_link_libraries(radici_missions PRIVATE radici_sim)

include(CTest)
if(BUILD_TESTING)
  add_executable(radici_sim_tests tests/tests.cpp)
  target_link_libraries(radici_sim_tests PRIVATE radici_sim)
  add_test(NAME radici_sim_tests COMMAND radici_sim_tests)
  add_executable(radici_mission_tests tests/mission_tests.cpp)
  target_link_libraries(radici_mission_tests PRIVATE radici_sim)
  add_test(NAME radici_mission_tests COMMAND radici_mission_tests ${CMAKE_CURRENT_SOURCE_DIR}/../data/missions/era1)
endif()
