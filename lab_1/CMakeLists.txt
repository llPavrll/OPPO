cmake_minimum_required(VERSION 3.10)
project(lab1 CXX)

cmake_minimum_required(VERSION 3.20)
project(untitled)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Вся логика программы кроме main.cpp
add_library(estate_lib STATIC
        src/real_estate.cpp
        src/real_estate_parser.cpp
        src/date_filter.cpp
        src/sort_estates.cpp
        src/estate_file_reader.cpp
        src/menu.cpp)
target_include_directories(estate_lib PUBLIC src)

# Сама программа
add_executable(lab1 src/main.cpp)
target_link_libraries(lab1 estate_lib)

# Тесты
cmake_policy(SET CMP0135 NEW)
include(FetchContent)
FetchContent_Declare(googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(lab1_tests
        tests/real_estate_test.cpp
        tests/parser_test.cpp
        tests/filter_sort_test.cpp
        tests/file_reader_test.cpp
)
target_link_libraries(lab1_tests estate_lib GTest::gtest_main)
add_test(NAME lab1_tests COMMAND lab1_tests)