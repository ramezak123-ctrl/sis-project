cmake_minimum_required(VERSION 3.16)
project(sis LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_compile_options(-Wall -Wextra -Wpedantic)
add_library(student src/student.cpp)
target_include_directories(student PUBLIC include)
include(CTest)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED IMPORTED_TARGET libpqxx>=7.10)
add_library(database src/database.cpp)
target_link_libraries(database PUBLIC student PkgConfig::PQXX)

add_executable(sis src/main.cpp)
target_link_libraries(sis PRIVATE database)

# Ubuntu libpqxx 7.10 can destroy shared type_name strings twice at exit.
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_link_options(database INTERFACE "LINKER:--version-script=${CMAKE_CURRENT_SOURCE_DIR}/pqxx.map")
endif()
if(BUILD_TESTING)
    add_test(NAME disconnected COMMAND bash -c
        "PGHOST=/dev/null '$<TARGET_FILE:sis>' </dev/null; test $? -eq 1")
endif()
