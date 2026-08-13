cmake_minimum_required(VERSION 3.15)

project(AYGraph_Tests)

set(TEST_TARGET AYGraph_Tests)

add_executable(${TEST_TARGET}
    main.cpp
    Test_AudioGraph.cpp
    Test_AudioGraphIO.cpp
)

target_link_libraries(${TEST_TARGET} PRIVATE
    AYTest
    AYGraph
    AYAudio
    AYEntity
    AYIO
)

target_include_directories(${TEST_TARGET} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)

target_compile_definitions(${TEST_TARGET} PRIVATE
    NOMINMAX
    WIN32_LEAN_AND_MEAN
)

target_compile_options(${TEST_TARGET} PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>: /W4>
    $<$<CXX_COMPILER_ID:GNU,Clang>: -Wall -Wextra -Wpedantic>
)

add_test(NAME ${TEST_TARGET} COMMAND ${TEST_TARGET})
