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

// MeCabを初期化できないとき、異常終了せず例外を投げる
TEST(NounExtractorTest, ThrowsWhenMecabIsUnavailable) {
    const char* old = std::getenv("MECABRC");
    const std::string saved = old ? old : "";
    setenv("MECABRC", "/nonexistent/mecabrc", 1);

    EXPECT_THROW({
        NounExtractor ne;
        ne.extractNoun("猫");
    }, std::runtime_error);

    if (old) {
        setenv("MECABRC", saved.c_str(), 1);
    } else {
        unsetenv("MECABRC");
    }
}

}  // namespace
