#include "docana/noun_extractor.h"

#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include <mecab.h>

#include "docana/text_file_utility.h"

NounExtractor::NounExtractor() : tagger_(MeCab::createTagger("")) {
    if (!tagger_) {
        throw std::runtime_error(std::string("Failed to initialize MeCab: ") + MeCab::getTaggerError());
    }
}

NounExtractor::~NounExtractor() = default;

std::vector<std::string> NounExtractor::extractNoun(const std::string& str) {
    std::vector<std::string> nouns;

    const MeCab::Node* node = tagger_->parseToNode(str.c_str());
    if (node == nullptr) {
        throw std::runtime_error(std::string("Failed to parse text: ") + tagger_->what());
    }
    for (; node; node = node->next) {
        std::vector<std::string> feature_values = TextFileUtility::split(node->feature, ',');
        if (! isStopWord(feature_values)) {
            nouns.push_back(feature_values[6]);
        }
    }

    return nouns;
}    

bool NounExtractor::isStopWord(const std::vector<std::string>& feature_values) {
    if (feature_values.size() < 7) {
        return true;
    }
    if (feature_values[0] != "名詞") {
        return true;
    }
    if ((feature_values[1] != "一般")
     && (feature_values[1] != "サ変接続")) {
        return true;
    }
    if (feature_values[6] == "*") {
        return true;
    }

    return false;
} 

