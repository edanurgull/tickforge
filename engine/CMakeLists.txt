cmake_minimum_required(VERSION 3.20)
project(TickForgeEngine CXX)


set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


add_library(tickforge_core src/add.cpp)
target_include_directories(tickforge_core PUBLIC include)


add_executable(test_add tests/test_add.cpp)
target_link_libraries(test_add PRIVATE tickforge_core)


enable_testing()
add_test(NAME AddTest COMMAND test_add)


add_executable(test_order tests/test_order.cpp)
target_link_libraries(test_order PRIVATE tickforge_core)
add_test(NAME test_order COMMAND test_order)


add_executable(test_order_book tests/test_order_book.cpp)
target_link_libraries(test_order_book  PRIVATE tickforge_core)
add_test(NAME OrderBookTest COMMAND test_order_book )