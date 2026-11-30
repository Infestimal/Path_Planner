cmake_minimum_required(VERSION 3.24)

project(Path_Planner LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(raylib)

add_executable(Path_Planner
    src/main.cpp
)

target_include_directories(Path_Planner PRIVATE include)

target_link_libraries(Path_Planner PRIVATE raylib)

add_custom_command(
    TARGET Path_Planner POST_BUILD

    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:Path_Planner>/assets"
)