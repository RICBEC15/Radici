cmake_minimum_required(VERSION 3.20)
project(RadiciCharacter VERSION 0.1.0 LANGUAGES CXX)

# Engine-independent character core: the slider table, presets with their adult-only limits, and the
# body and hair made from them. Unreal compiles the same sources inside the Radici game module.

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()

add_library(radici_character STATIC
  src/json.cpp
  src/params.cpp
  src/sdf.cpp
  src/mesher.cpp
  src/body.cpp
  src/head.cpp
  src/hair.cpp
  src/intimacy.cpp
)
target_include_directories(radici_character PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Same rules Unreal applies to game code: no exceptions, no RTTI, and a variable that hides another
# one (C4456-C4459) is an error there, so it is one here too.
if(MSVC)
  set(RADICI_CHARACTER_FLAGS /W4 /WX /permissive- /we4456 /we4457 /we4458 /we4459 /GR- /D_HAS_EXCEPTIONS=0)
else()
  set(RADICI_CHARACTER_FLAGS -Wall -Wextra -Wpedantic -Wshadow -Werror -fno-exceptions -fno-rtti)
endif()
target_compile_options(radici_character PRIVATE ${RADICI_CHARACTER_FLAGS})

find_package(Threads REQUIRED)
add_executable(radici_char_mesh tools/char_mesh.cpp)
target_link_libraries(radici_char_mesh PRIVATE radici_character Threads::Threads)
target_compile_options(radici_char_mesh PRIVATE ${RADICI_CHARACTER_FLAGS})

include(CTest)
if(BUILD_TESTING)
  add_executable(radici_character_tests tests/tests.cpp)
  target_link_libraries(radici_character_tests PRIVATE radici_character Threads::Threads)
  target_compile_options(radici_character_tests PRIVATE ${RADICI_CHARACTER_FLAGS})
  add_test(NAME radici_character_tests COMMAND radici_character_tests ${CMAKE_CURRENT_SOURCE_DIR}/../data/character/params.json)
endif()
