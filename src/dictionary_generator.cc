#include "docana/dictionary_generator.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <system_error>
#include <vector>
#include <map>
#include <utility>

#include "docana/aozora_text_cleaner.h"
#include "docana/text_file_utility.h"
#include "docana/noun_extractor.h"
#include "docana/vector_utility.h"

namespace {

// テキストの形式に応じた前処理をする
std::string cleanText(const std::string& text, TextFormat text_format) {
    switch (text_format) {
    case TextFormat::Plain:
        return text;
    case TextFormat::Aozora:
        return AozoraTextCleaner::clean(text);
    default:
        throw std::invalid_argument("Unknown TextFormat");
    }
}

}  // namespace

DictionaryGenerator::DictionaryGenerator(std::string dict_path)
    : dict_path_(std::move(dict_path)) {}

bool DictionaryGenerator::generate(const std::string& corpus_dir, TextFormat text_format) {
    namespace fs = std::filesystem;

    std::cout << "Searching corpus directory..." << std::endl;
    std::vector<std::string> corpus_paths;
    std::error_code ec;
    fs::recursive_directory_iterator it(corpus_dir, ec);
    while (!ec && it != fs::recursive_directory_iterator()) {
        std::error_code file_ec;
        if (it->path().extension() == ".txt" && it->is_regular_file(file_ec)) {
            corpus_paths.push_back(it->path().string());
        }
        it.increment(ec);
    }
    if (ec) {
        std::cerr << "[ERROR] Cannot read corpus directory (=\"" << corpus_dir << "\"): " << ec.message() << std::endl;
        return false;
    }
    if (corpus_paths.empty()) {
        std::cerr << "[ERROR] No text files (.txt) in corpus directory (=\"" << corpus_dir << "\")." << std::endl;
        return false;
    }
    // 走査順は環境によって異なるため、処理順を揃える
    std::sort(corpus_paths.begin(), corpus_paths.end());

    // コーパスを1ファイルずつ読み込み・変換
    std::cout << "Converting corpus to dictionary..." << std::endl;
    std::map<std::string, long long> dict;
    int corpus_num = 0;
    long long sum_dl = 0;
    NounExtractor ne;
    for (const auto& corpus_path : corpus_paths) {
        std::string corpus_text = cleanText(TextFileUtility::read(corpus_path), text_format);
        if (corpus_text.find_first_not_of("\r\n") == std::string::npos) {
            std::cerr << "[WARNING] Corpus file (=\"" << corpus_path << "\") is NULL." << std::endl;
            continue;
        }
        std::vector<std::string> raw_corpus_nouns = ne.extractNoun(corpus_text);
        sum_dl += raw_corpus_nouns.size();
        std::vector<std::string> corpus_nouns = VectorUtility::unique(raw_corpus_nouns);
        for (const auto& corpus_noun : corpus_nouns) {
            dict[corpus_noun]++;
        }
        corpus_num++;
    }
    dict["$corpus_num"] = corpus_num;
    dict["$sum_dl"]     = sum_dl;

    // 辞書書き出し
    std::cout << "Write dictionary..." << std::endl;
    std::ofstream ofs(dict_path_);
    if (!ofs) {
        std::cerr << "[ERROR] Cannot open dictionary file for writing." << std::endl;
        return false;
    }
    for (const auto& item : dict) {
        ofs << item.first << "," << item.second << "\n";
    }

    return true;
}

bool DictionaryGenerator::read(std::map<std::string, long long>* dict) {
    if (dict == nullptr) {
        std::cerr << "[ERROR] Dictionary map is NULL." << std::endl;    
        return false;
    }

    std::vector<std::vector<std::string>> dict_values_list = TextFileUtility::readCsv(dict_path_);
    if (dict_values_list.empty()) {
        std::cerr << "[ERROR] Dictionary file not found." << std::endl;    
        return false;
    }

    for (const auto& dict_values : dict_values_list) {
        if (dict_values.size() < 2) {
            continue;
        }
        try {
            // 変換に失敗した行の空エントリを作らないよう、先に変換する
            const long long value = std::stoll(dict_values[1]);
            (*dict)[dict_values[0]] = value;
        } catch (const std::invalid_argument&) {
            std::cerr << "[WARNING] Invalid value in dictionary: " << dict_values[1] << std::endl;
            continue;
        } catch (const std::out_of_range&) {
            std::cerr << "[WARNING] Out-of-range value in dictionary: " << dict_values[1] << std::endl;
            continue;
        }
    }

    return true;
}

