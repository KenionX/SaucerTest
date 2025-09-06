cmake_minimum_required(VERSION 3.31)
project(Test)
set(CMAKE_CXX_STANDARD 23)

if (NOT DEFINED CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_SOURCE_DIR}/bin/debug")
endif ()

if (NOT DEFINED CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_SOURCE_DIR}/bin/release")
endif ()

file(GLOB_RECURSE ALL_HEADERS "src/*.h")
file(GLOB_RECURSE ALL_SOURCES "src/*.cpp")

add_executable(Test ${ALL_HEADERS} ${ALL_SOURCES})

include(FetchContent)
FetchContent_Declare(
        saucer
        GIT_REPOSITORY https://github.com/saucer/saucer.git
)

FetchContent_MakeAvailable(saucer)

target_link_libraries(Test PRIVATE saucer::saucer)

add_definitions("-DUNICODE")
target_compile_options(Test PRIVATE /MP)
target_compile_options(Test PRIVATE /ZI)
target_compile_features(Test PUBLIC cxx_std_23)