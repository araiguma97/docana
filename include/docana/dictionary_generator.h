/**
 * @file dictionary_generator.h
 */
#pragma once

#include <string>
#include <map>

#include "docana/text_format.h"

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
     * @param corpus_dir  コーパスのディレクトリのパス
     * @param text_format コーパスのテキストの形式。形式に応じた前処理をしてから解析する
     * @return true(成功)/false(失敗)
     * @throw std::invalid_argument 未知の形式を指定した場合
     * @throw std::runtime_error MeCabの初期化または解析に失敗した場合
     */
    bool generate(const std::string& corpus_dir, TextFormat text_format = TextFormat::Plain);

    /**
     * 辞書ファイルを読み込む
     * @param [out] dict 辞書
     * @return true(成功)/false(失敗)
     */
    bool read(std::map<std::string, long long>* dict);

private:
    std::string dict_path_;
};

