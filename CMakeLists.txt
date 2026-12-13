cmake_minimum_required(VERSION 4.0)
project(tickbook LANGUAGES CXX)

# Global, so Catch2 is built with the same standard as tickbook.
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
# No C++ modules; scanning adds GCC-only flags that clang-tidy rejects.
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

# Every tickbook target links this, so warnings are errors in our code but not in dependencies.
add_library(tb_options INTERFACE)
target_compile_options(tb_options INTERFACE
    -Wall -Wextra -Wpedantic -pedantic-errors -Wconversion -Wshadow -Werror)

add_library(tickbook INTERFACE)
target_include_directories(tickbook INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

include(CTest)
if(BUILD_TESTING)
    include(FetchContent)
    FetchContent_Declare(Catch2
        URL https://github.com/catchorg/Catch2/archive/refs/tags/v3.16.1.tar.gz
        URL_HASH SHA256=d16bd1b8b2364918bd472cb216394acb93bde6784890df0d91bccfb3f28d777d
        SYSTEM)
    FetchContent_MakeAvailable(Catch2)
    list(APPEND CMAKE_MODULE_PATH "${catch2_SOURCE_DIR}/extras")
    include(Catch)
    add_subdirectory(tests)
endif()
