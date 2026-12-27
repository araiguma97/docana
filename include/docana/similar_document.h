/**
 * @file similar_document.h
 */
#pragma once

#include <string>
#include <utility>

/**
 * 類似文書検索の結果の構造体。
 */
struct SimilarDocument {
    std::string doc_id;
    double similarity;

    SimilarDocument(std::string doc_id, double similarity)
        : doc_id(std::move(doc_id)), similarity(similarity) {}
};
