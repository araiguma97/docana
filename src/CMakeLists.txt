cmake_minimum_required(VERSION 3.10)

add_library(docana STATIC
    aozora_text_cleaner.cc
    bm25_vectorizer.cc
    bow_vectorizer.cc
    cosine_similarity_calculator.cc
    dictionary_generator.cc
    document_analyzer.cc
    noun_extractor.cc
    text_file_utility.cc
    tfidf_vectorizer.cc
    vector_utility.cc
    vectorizer.cc
)

# dictionary_generator.cc は std::filesystem を使うため C++17 が必要（ヘッダーは C++14 でも使える）
set_target_properties(docana PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON)

target_include_directories(docana PUBLIC
    ${PROJECT_SOURCE_DIR}/include
)
target_include_directories(docana PRIVATE
    ${MECAB_INCLUDE_DIR}
)
target_link_libraries(docana PRIVATE ${MECAB_LIBRARY})

INSTALL(
    TARGETS docana
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)

INSTALL(
    DIRECTORY ${PROJECT_SOURCE_DIR}/include/docana
    DESTINATION include
)

