cmake_minimum_required(VERSION 3.20)

project(xhair LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)

file(GLOB_RECURSE SOURCES
    CONFIGURE_DEPENDS
    "src/*.cpp"
    "external/imgui/*.cpp"
)

add_executable(xhair ${SOURCES})

target_include_directories(xhair PRIVATE
    src
    external/imgui
    external/SDL3/include
    external/nlohmann/include
)
target_link_libraries(xhair PRIVATE
    "${CMAKE_SOURCE_DIR}/external/SDL3/lib/x64/SDL3.lib"
)

add_custom_command(TARGET xhair POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${CMAKE_SOURCE_DIR}/external/SDL3/lib/x64/SDL3.dll"
    $<TARGET_FILE_DIR:xhair>
)