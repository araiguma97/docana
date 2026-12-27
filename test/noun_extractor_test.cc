#include <cstdlib>
#include <stdexcept>
#include <string>
#include <vector>

#include "gtest/gtest.h"

#include "docana/noun_extractor.h"

namespace {

TEST(NounExtractorTest, ExtractsCommonNouns) {
    NounExtractor ne;
    const std::vector<std::string> expected{"天気"};
    EXPECT_EQ(expected, ne.extractNoun("良い天気です"));
}

// 固有名詞と未知語も含めるが、記号だけの語（!!）は含めない
TEST(NounExtractorTest, IncludesProperNounsAndUnknownWords) {
    NounExtractor ne;
    const std::vector<std::string> expected{"Python", "東京", "エンジニア", "Docker", "田中", "会議"};
    EXPECT_EQ(expected, ne.extractNoun("Pythonで東京のエンジニアがDockerを使い田中さんと会議した!!"));
}

// MeCabを初期化できないとき、異常終了せず例外を投げる
TEST(NounExtractorTest, ThrowsWhenMecabIsUnavailable) {
    const char* old = std::getenv("MECABRC");
    const std::string saved = old ? old : "";
    setenv("MECABRC", "/nonexistent/mecabrc", 1);

    EXPECT_THROW({
        NounExtractor ne;
    }, std::runtime_error);

    if (old) {
        setenv("MECABRC", saved.c_str(), 1);
    } else {
        unsetenv("MECABRC");
    }
}

}  // namespace
