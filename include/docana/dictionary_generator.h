/**
 * @file dictionary_generator.h
 */
#pragma once

#include <string>
#include <map>

/**
 * コーパスから辞書を生成・読み込みするクラス。
 */
class DictionaryGenerator {
public:
    /**
     * @param dict_path 辞書ファイルのパス
     */
    explicit DictionaryGenerator(std::string dict_path = "./dict.csv");

    /**
     * ディレクトリ内のテキストファイル（.txt）から辞書を生成し、ファイルに書き出す。
     * サブディレクトリの中も対象にする。
     * @param corpus_dir         コーパスのディレクトリのパス
     * @param clean_aozora_text  true の場合、AozoraTextCleaner で本文だけにしてから解析する
     * @return true(成功)/false(失敗)
     * @throw std::runtime_error MeCabの初期化または解析に失敗した場合
     */
    bool generate(const std::string& corpus_dir, bool clean_aozora_text = false);

    /**
     * 辞書ファイルを読み込む
     * @param [out] dict 辞書
     * @return true(成功)/false(失敗)
     */
    bool read(std::map<std::string, long long>* dict);

private:
    std::string dict_path_;
};

