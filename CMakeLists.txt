# SPDX-License-Identifier: GPL-3.0-or-later
# Xenoblade Chronicles: Definitive Edition on Meridian. scripts/link.sh runs this after the game's own code was translated and compiled (build/lib).
cmake_minimum_required(VERSION 3.25)
project(xc1_port C CXX)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()
set(MERIDIAN_DIR "${CMAKE_CURRENT_SOURCE_DIR}/meridian" CACHE PATH "The Meridian repository")
set(GAME_LIBRARIES "${CMAKE_CURRENT_SOURCE_DIR}/build/lib" CACHE PATH "The folder of nxmod_*.a that scripts/compile.sh made")
set(GAME_EXEFS "${CMAKE_CURRENT_SOURCE_DIR}/dump/exefs" CACHE PATH "Where the program looks for the game's modules without --exefs")
add_subdirectory("${MERIDIAN_DIR}" meridian)
nxrt_add_game(xc1_boot NO_MAIN LIBRARIES "${GAME_LIBRARIES}"
  SOURCES src/xc1_boot.cpp src/xc1ns2/xc1ns2_game.cpp src/x1_opus301.cpp src/x1_audio301.cpp)
target_include_directories(xc1_boot PRIVATE src)
target_compile_definitions(xc1_boot PRIVATE XC1_DEFAULT_EXEFS="${GAME_EXEFS}" UNICODE _UNICODE XC1_MODULES_7)
target_compile_options(xc1_boot PRIVATE -w)
target_link_libraries(xc1_boot PRIVATE nxrt_monolith)
