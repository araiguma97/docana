#include "docana/text_file_utility.h"

#include <fstream>
#include <iterator>
#include <string>
#include <vector>

std::string TextFileUtility::read(const std::string& file_path) {
    std::ifstream file(file_path, std::ios::in);
    if (! file) {
        return "";
    }

    // 前後の行の単語がつながらないよう、改行も含めて読み込む
    return std::string(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
}

std::vector<std::string> TextFileUtility::readLineByLine(const std::string& file_path) {
    std::ifstream file(file_path, std::ios::in);
    if (! file) {
        return std::vector<std::string>();
    }

    std::vector<std::string> lines;
    std::string line;
    while (std::getline(file, line)) {
        lines.push_back(line);
    }
    return lines;
}

std::vector<std::vector<std::string>> TextFileUtility::readCsv(const std::string& file_path) {
    std::ifstream file(file_path, std::ios::in);
    if (! file) {
        return std::vector<std::vector<std::string>>();
    }

    std::vector<std::vector<std::string>> values_list;
    std::string line;
    while (std::getline(file, line)) {
        std::vector<std::string> values = split(line, ',');
        values_list.push_back(values);
    }
    return values_list;
}


std::vector<std::string> TextFileUtility::split(const std::string& str, const char delim) {
    std::vector<std::string> values;
    std::string::size_type offset = 0;
    while (1) {
        std::string::size_type pos = str.find(delim, offset);
        if (pos == std::string::npos) {
           values.push_back(str.substr(offset));
           break;
        }
        values.push_back(str.substr(offset, pos - offset));
        offset = pos + 1;
    }
    return values;
}
