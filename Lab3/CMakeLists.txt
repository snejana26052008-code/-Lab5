cmake_minimum_required(VERSION 3.10)
project(LAB3 VERSION 0.1.0 LANGUAGES CXX)

enable_testing()
find_package(GTest REQUIRED)

# Додаємо поточну директорію та src для include
include_directories(${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/src)

# Основна програма
add_executable(main src/main.cpp)

# Бібліотека для тестів (без main)
add_library(MainLib src/main.cpp)
target_compile_definitions(MainLib PRIVATE UNIT_TEST)

# Тести
add_executable(unit_tests test/test_main.cpp)
target_link_libraries(unit_tests PRIVATE 
    MainLib 
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(unit_tests)
