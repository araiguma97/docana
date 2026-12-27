/**
 * @file bow_vectorizer.h
 */
#pragma once

#include <string>

#include "vectorizer.h"

/**
 * Bag of Words (BoW) で文書をベクトル化するクラス。
 */
class BowVectorizer : public Vectorizer {
public:
    BowVectorizer(const std::map<std::string, long long>& dict, NounExtractor& noun_extractor)
        : Vectorizer(dict, noun_extractor) {}
protected:
    double calculate(const std::string& term, const size_t term_cnt, const size_t total_term_num) override;
};
