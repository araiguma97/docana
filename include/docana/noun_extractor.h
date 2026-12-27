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
 * 名詞抽出のオプション。
 * 辞書の生成時と文書の解析時で、同じ設定を使うこと。
 */
struct NounExtractorOptions {
    bool include_proper_nouns  = false;  ///< 固有名詞（地名・人名など）を含める
    bool include_unknown_words = false;  ///< MeCabの辞書にない語（新しい英単語など）を含める
};

/**
 * 名詞を抽出するクラス。
 * MeCabのTaggerを使い回すため、1つのインスタンスを複数スレッドから同時に使わないこと。
 */
class NounExtractor {
public:
    /**
     * @param options 名詞抽出のオプション
     * @throw std::runtime_error MeCabの初期化に失敗した場合
     */
    explicit NounExtractor(const NounExtractorOptions& options = NounExtractorOptions());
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
    NounExtractorOptions options_;
    std::unique_ptr<MeCab::Tagger> tagger_;

    bool isTargetNoun(const std::vector<std::string>& feature_values) const;
};

