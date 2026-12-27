cmake_minimum_required(VERSION 3.10)

find_package(GTest REQUIRED)
include(GoogleTest)

add_executable(unit_test
    aozora_text_cleaner_test.cc
    cosine_similarity_calculator_test.cc
    vector_utility_test.cc
    dictionary_generator_test.cc
    document_analyzer_test.cc
    noun_extractor_test.cc
    text_file_utility_test.cc
    bow_vectorizer_test.cc
    tfidf_vectorizer_test.cc
    bm25_vectorizer_test.cc
)
# dictionary_generator_test.cc は std::filesystem を使うため C++17 が必要
set_target_properties(unit_test PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON)
target_link_libraries(unit_test docana GTest::GTest GTest::Main)
include_directories(${PROJECT_SOURCE_DIR}/include ${GTEST_INCLUDE_DIRS})

gtest_add_tests(TARGET unit_test WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})

