#include "docana/noun_extractor.h"

#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include <mecab.h>

#include "docana/text_file_utility.h"

namespace {

/**
 * UTF-8文字列に文字（英字・かな・漢字など）が含まれるか。
 * MeCabは「!!」のような記号の連続も未知の名詞とするため、その除外に使う。
 */
bool containsLetter(const std::string& str) {
    for (size_t i = 0; i < str.size();) {
        const unsigned char head = str[i];
        const size_t len = head < 0x80 ? 1 : head < 0xE0 ? 2 : head < 0xF0 ? 3 : 4;
        if (i + len > str.size()) {
            return false;
        }
        unsigned long c = len == 1 ? head : head & (0xFF >> (len + 1));
        for (size_t j = 1; j < len; j++) {
            c = (c << 6) | (static_cast<unsigned char>(str[i + j]) & 0x3F);
        }
        i += len;

        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')
         || (c >= 0x00C0 && c <= 0x052F && c != 0x00D7 && c != 0x00F7)  // ラテン拡張・ギリシャ・キリル
         || (c >= 0x3005 && c <= 0x3007)                                // 々〆〇
         || (c >= 0x3041 && c <= 0x3096) || (c >= 0x30A1 && c <= 0x30FA)  // かな
         || (c >= 0x3400 && c <= 0x4DBF) || (c >= 0x4E00 && c <= 0x9FFF)  // 漢字
         || (c >= 0xAC00 && c <= 0xD7A3)                                // ハングル
         || (c >= 0xF900 && c <= 0xFAFF)                                // 互換漢字
         || (c >= 0xFF21 && c <= 0xFF3A) || (c >= 0xFF41 && c <= 0xFF5A)  // 全角英字
         || (c >= 0xFF66 && c <= 0xFF9D)                                // 半角カナ
         || (c >= 0x20000 && c <= 0x3FFFF)) {                           // 漢字（拡張B以降）
            return true;
        }
    }
    return false;
}

}  // namespace

NounExtractor::NounExtractor(const NounExtractorOptions& options)
    : options_(options), tagger_(MeCab::createTagger("")) {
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
        if (!isTargetNoun(feature_values)) {
            continue;
        }
        if (feature_values[6] != "*") {
            nouns.push_back(feature_values[6]);
        } else if (options_.include_unknown_words) {
            // 未知語には原形がないため、表層形を使う
            const std::string surface(node->surface, node->length);
            if (containsLetter(surface)) {
                nouns.push_back(surface);
            }
        }
    }

    return nouns;
}

bool NounExtractor::isTargetNoun(const std::vector<std::string>& feature_values) const {
    if (feature_values.size() < 7 || feature_values[0] != "名詞") {
        return false;
    }
    // 未知語（原形が「*」）は、品詞の推定が不確かなため固有名詞でも対象とする。
    // 実際に含めるかは include_unknown_words で決まる。
    const std::string& subtype = feature_values[1];
    return subtype == "一般"
        || subtype == "サ変接続"
        || (subtype == "固有名詞" && (feature_values[6] == "*" || options_.include_proper_nouns));
}
