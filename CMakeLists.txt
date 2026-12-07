# Copyright (c) 2026 Lewis James Seals Jr. and Laila Star Seals.
# Lewis Seals Publishing L3C | ljrseals-dev
# SPDX-License-Identifier: MIT
cmake_minimum_required(VERSION 3.20)
project(FiveNinesMining VERSION 0.1.0 LANGUAGES CXX)

add_library(five_nines_mining INTERFACE)
target_include_directories(five_nines_mining INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(five_nines_mining INTERFACE cxx_std_20)

option(FIVE_NINES_BUILD_TESTS "Build the mining smoke tests" ON)
if(FIVE_NINES_BUILD_TESTS)
    enable_testing()
    add_executable(five_nines_mining_smoke tests/mining_smoke.cpp)
    target_link_libraries(five_nines_mining_smoke PRIVATE five_nines_mining)
    if(MSVC)
        target_compile_options(five_nines_mining_smoke PRIVATE /W4 /WX)
    else()
        target_compile_options(five_nines_mining_smoke PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endif()
    add_test(NAME mining_smoke COMMAND five_nines_mining_smoke)
endif()
