/**
 * @file noun_extractor.h
 */
#pragma once

#include <memory>
#include <string>
#include <vector>

namespace MeCab {
class Tagger;
}

/**
 * 名詞を抽出するクラス。
 * 固有名詞（地名・人名など）と、MeCabの辞書にない語（新しい英単語など）も対象とする。
 * MeCabのTaggerを使い回すため、1つのインスタンスを複数スレッドから同時に使わないこと。
 */
class NounExtractor {
public:
    /**
     * @throw std::runtime_error MeCabの初期化に失敗した場合
     */
    NounExtractor();
    ~NounExtractor();

    NounExtractor(const NounExtractor&) = delete;
    NounExtractor& operator=(const NounExtractor&) = delete;

    /**
     * テキストから名詞を抽出する
     * @param str テキスト
     * @return 名詞一覧
     * @throw std::runtime_error 解析に失敗した場合
     */
    std::vector<std::string> extractNoun(const std::string& str);

private:
    std::unique_ptr<MeCab::Tagger> tagger_;

    bool isTargetNoun(const std::vector<std::string>& feature_values) const;
};

