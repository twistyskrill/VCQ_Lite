cmake_minimum_required(VERSION 3.10)

project(VCSLite VERSION 0.1.0 LANGUAGES CXX)

add_executable(target_exec)

target_sources(target_exec
    PRIVATE
        src/main.cpp
    src/CLI.cpp
        src/Repository.cpp
    src/Commit.cpp
    src/Snapshot.cpp
    src/StorageManager.cpp
    src/FileStatus.cpp
)

target_include_directories(target_exec
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(target_exec PRIVATE cxx_std_17)
