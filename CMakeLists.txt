cmake_minimum_required(VERSION 3.16)

project(stats_cli LANGUAGES CXX)

add_library(stats_lib STATIC src/stats.cpp)

target_include_directories(stats_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_compile_features(stats_lib PUBLIC cxx_std_17)

target_compile_options(stats_lib PRIVATE -Wall -Wextra -Wpedantic)

add_executable(stats_app src/main.cpp)

target_compile_options(stats_app PRIVATE -Wall -Wextra -Wpedantic)

target_link_libraries(stats_app PRIVATE stats_lib)
