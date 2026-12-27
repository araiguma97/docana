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

const char kModernText[] = "Pythonで東京のエンジニアがDockerを使い田中さんと会議した!!";

TEST(NounExtractorTest, ExcludesProperAndUnknownByDefault) {
    NounExtractor ne;
    const std::vector<std::string> expected{"エンジニア", "会議"};
    EXPECT_EQ(expected, ne.extractNoun(kModernText));
}

TEST(NounExtractorTest, IncludesProperNouns) {
    NounExtractorOptions options;
    options.include_proper_nouns = true;
    NounExtractor ne(options);
    const std::vector<std::string> expected{"東京", "エンジニア", "田中", "会議"};
    EXPECT_EQ(expected, ne.extractNoun(kModernText));
}

// 未知語は含めるが、記号だけの語（!!）は含めない
TEST(NounExtractorTest, IncludesUnknownWordsWithoutSymbols) {
    NounExtractorOptions options;
    options.include_unknown_words = true;
    NounExtractor ne(options);
    const std::vector<std::string> expected{"Python", "エンジニア", "Docker", "会議"};
    EXPECT_EQ(expected, ne.extractNoun(kModernText));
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
