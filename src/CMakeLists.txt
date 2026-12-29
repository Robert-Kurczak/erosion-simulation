cmake_minimum_required(VERSION 3.22)
project(erosion-simulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

set(CMAKE_CXX_FLAGS "-Wall -Wextra")
set(CMAKE_CXX_FLAGS_DEBUG "-g")
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")

file(GLOB_RECURSE SOURCE_FILES
    ${CMAKE_SOURCE_DIR}/*.cpp
)

set(MODULES_DIRECTORY
  ${CMAKE_SOURCE_DIR}/modules
)

include(FetchContent)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
  raylib_headers
  GIT_REPOSITORY https://github.com/raysan5/raylib.git
  GIT_TAG 2b48faf0e3e8aeea97e0e4c5df8b47b586baf49f
)
FetchContent_Declare(
  fastnoiselite
  GIT_REPOSITORY https://github.com/Auburn/FastNoiseLite.git
  GIT_TAG 785f37a9ad76e283586a379675085f2063ae03f7
)
FetchContent_MakeAvailable(raylib_headers fastnoiselite)

add_executable(${PROJECT_NAME} ${SOURCE_FILES})

include(CheckIPOSupported)
    check_ipo_supported(RESULT LTO_SUPPORTED)
    if (LTO_SUPPORTED)
        set_property(TARGET ${PROJECT_NAME} PROPERTY INTERPROCEDURAL_OPTIMIZATION TRUE)
    endif ()

target_link_libraries(${PROJECT_NAME} PRIVATE raylib)
target_include_directories(${PROJECT_NAME} PRIVATE
  ${MODULES_DIRECTORY}
  ${fastnoiselite_SOURCE_DIR}/Cpp
)