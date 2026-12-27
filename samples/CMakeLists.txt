add_executable(docana_sample sample.cc)
# sample.cc は std::filesystem を使うため C++17 が必要
set_target_properties(docana_sample PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON)
target_include_directories(docana_sample PRIVATE ${MECAB_INCLUDE_DIR})
target_link_libraries(docana_sample docana)
