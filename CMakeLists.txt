cmake_minimum_required(VERSION 3.12)
project(AYGraph
    VERSION 0.1.0
    DESCRIPTION "AYGraph — authored orchestration graphs (AudioGraph v0 on AYAudio)"
)

set(MODULE_NAME AYGraph)

set(SRC_FILES
    src/AYAudioGraph.cpp
    src/AYAudioGraphRuntime.cpp
    src/AYAudioGraphIO.cpp
)

set(HEAD_FILES
    AYGraph.h
    include/AYAudioGraphTypes.h
    include/AYAudioGraph.h
    include/AYAudioGraphRuntime.h
    include/AYAudioGraphIO.h
)

add_library(${MODULE_NAME} STATIC ${SRC_FILES} ${HEAD_FILES})

target_include_directories(${MODULE_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(${MODULE_NAME} PUBLIC
    AYCore
    AYAudio
    AYSerializer
    AYIO
    AYEntity
)

target_compile_features(${MODULE_NAME} PRIVATE cxx_std_20)

target_compile_definitions(${MODULE_NAME} PRIVATE
    NOMINMAX
    WIN32_LEAN_AND_MEAN
)

enable_testing()
add_subdirectory(unittest)

message(STATUS "AYGraph v0.1.0 (AudioGraph control cues on AYAudio) — see ${CMAKE_CURRENT_SOURCE_DIR}/design.md")
