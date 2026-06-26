cmake_minimum_required(VERSION 3.16)

project(local_search LANGUAGES CXX)

enable_testing()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(search_core
    src/document.cpp
    src/tokenizer.cpp
    src/inverted_index.cpp
    src/query_parser.cpp
    src/search_engine.cpp
)

target_include_directories(search_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include/search
)

add_executable(local_search main.cpp)
target_link_libraries(local_search PRIVATE search_core)

add_executable(test_tokenizer tests/test_tokenizer.cpp)
target_link_libraries(test_tokenizer PRIVATE search_core)

add_executable(test_inverted_index tests/test_inverted_index.cpp)
target_link_libraries(test_inverted_index PRIVATE search_core)

add_executable(test_search_engine tests/test_search_engine.cpp)
target_link_libraries(test_search_engine PRIVATE search_core)

add_test(NAME test_tokenizer COMMAND test_tokenizer)
add_test(NAME test_inverted_index COMMAND test_inverted_index)
add_test(NAME test_search_engine COMMAND test_search_engine)