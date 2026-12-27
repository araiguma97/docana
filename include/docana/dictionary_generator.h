/**
 * @file dictionary_generator.h
 */
#pragma once

#include <string>
#include <vector>
#include <map>

#include "noun_extractor.h"

/**
 * コーパスから辞書を生成・読み込みするクラス。
 */
class DictionaryGenerator {
public:
    /**
     * @param dict_path             辞書ファイルのパス
     * @param corpus_paths_filename コーパスリストファイルのパス
     * @param options               名詞抽出のオプション
     */
    explicit DictionaryGenerator(std::string dict_path = "./dict.csv",
                                 std::string corpus_paths_filename = "./corpus_paths.txt",
                                 const NounExtractorOptions& options = NounExtractorOptions());

    /**
     * 辞書を生成し、ファイルに書き出す
     * @return true(成功)/false(失敗)
     * @throw std::runtime_error MeCabの初期化または解析に失敗した場合
     */
    bool generate();

    /**
     * 辞書ファイルを読み込む
     * @param [out] dict 辞書
     * @return true(成功)/false(失敗)
     */
    bool read(std::map<std::string, int>* dict);

private:
    std::string dict_path_;
    std::string corpus_paths_filename_;
    NounExtractorOptions options_;
};

