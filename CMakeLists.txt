cmake_minimum_required(VERSION 3.15)
project(AYGraph VERSION 1.0.0 LANGUAGES CXX)

# C++ standard follows the root CMakeLists (currently C++23; may move to C++26).
# Do not pin a standard here.

add_library(${PROJECT_NAME} INTERFACE)
add_library(AYGraph ALIAS ${PROJECT_NAME})

target_include_directories(${PROJECT_NAME} INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Dependencies
find_package(AYFoundation CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

target_link_libraries(${PROJECT_NAME} INTERFACE
    AYFoundation::AYFoundation
    nlohmann_json::nlohmann_json
)

# Installation
include(GNUInstallDirs)
install(TARGETS ${PROJECT_NAME} EXPORT AYGraphTargets)
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(FILES AYGraph.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})