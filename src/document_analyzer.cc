#include "docana/document_analyzer.h"

#include <string>
#include <vector>
#include <algorithm>
#include <iostream>

#include "docana/document_element.h"
#include "docana/cosine_similarity_calculator.h"
#include "docana/vector_utility.h"

namespace {

double calculateVectorSimilarity(const std::vector<DocumentElement>& vec1, const std::vector<DocumentElement>& vec2) {
    auto vec_pair = VectorUtility::commonalize(vec1, vec2);

    CosineSimilarityCalculator csc;
    return csc.calculate(
        VectorUtility::toScores(vec_pair.first), VectorUtility::toScores(vec_pair.second));
}

}  // namespace

std::vector<std::string> DocumentAnalyzer::extractTerm(const std::string& doc_text, const size_t size) {
    return VectorUtility::toTerms(extractTermWithScore(doc_text, size), size);
}

std::vector<DocumentElement> DocumentAnalyzer::extractTermWithScore(const std::string& doc_text, const size_t size) {
    if (doc_text.empty()) {
        std::cerr << "[ERROR] Document text is empty." << std::endl;
        return {};
    }

    std::vector<DocumentElement> vec = vectorizer_->vectorize(doc_text);
    std::sort(vec.begin(), vec.end(), [](const DocumentElement& lhs, const DocumentElement& rhs) {
        return lhs.score > rhs.score;
    });

    if (vec.size() > size) {
        vec.erase(vec.begin() + size, vec.end());
    }

    return vec;
}

double DocumentAnalyzer::calculateSimilarity(const std::string& doc_text1, const std::string& doc_text2) {
    return calculateVectorSimilarity(vectorizer_->vectorize(doc_text1), vectorizer_->vectorize(doc_text2));
}

void DocumentAnalyzer::addDocument(const std::string& doc_id, const std::string& doc_text) {
    doc_vecs_[doc_id] = vectorizer_->vectorize(doc_text);
}

std::vector<SimilarDocument> DocumentAnalyzer::findSimilarDocuments(const std::string& doc_text, const size_t size) {
    const std::vector<DocumentElement> vec = vectorizer_->vectorize(doc_text);

    std::vector<SimilarDocument> similar_docs;
    similar_docs.reserve(doc_vecs_.size());
    for (const auto& doc_vec : doc_vecs_) {
        similar_docs.emplace_back(doc_vec.first, calculateVectorSimilarity(vec, doc_vec.second));
    }

    // 類似度が同じ文書は、名前順のままにする
    std::stable_sort(similar_docs.begin(), similar_docs.end(), [](const SimilarDocument& lhs, const SimilarDocument& rhs) {
        return lhs.similarity > rhs.similarity;
    });
    if (similar_docs.size() > size) {
        similar_docs.erase(similar_docs.begin() + size, similar_docs.end());
    }

    return similar_docs;
}
