cmake_minimum_required(VERSION 3.16)

project(stats_cli LANGUAGES CXX)

add_library(stats_lib STATIC src/stats.cpp)

target_include_directories(stats_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_compile_features(stats_lib PUBLIC cxx_std_17)

target_compile_options(stats_lib PRIVATE -Wall -Wextra -Wpedantic)

add_executable(stats_app src/main.cpp)

target_compile_options(stats_app PRIVATE -Wall -Wextra -Wpedantic)

target_link_libraries(stats_app PRIVATE stats_lib)

enable_testing()

add_executable(stats_tests tests/test_stats.cpp)
target_link_libraries(stats_tests PRIVATE stats_lib)
target_compile_options(stats_tests PRIVATE -Wall -Wextra -Wpedantic)

add_test(NAME stats_unit_tests COMMAND stats_tests)

option(ENABLE_SANITIZERS "Enable ASan and UBSan" OFF)

if(ENABLE_SANITIZERS)
    target_compile_options(stats_lib PUBLIC -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(stats_lib PUBLIC -fsanitize=address,undefined)
endif()