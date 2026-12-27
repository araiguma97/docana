#include <cstdio>
#include <fstream>
#include <string>

#include "gtest/gtest.h"

#include "docana/text_file_utility.h"

namespace {

// 改行を捨てると前後の行の単語がつながるため、そのまま読み込む
TEST(TextFileUtilityTest, ReadKeepsNewlines) {
    const std::string path = ::testing::TempDir() + "docana_read_keeps_newlines.txt";
    std::ofstream(path) << "machine\nlearning\n";

    EXPECT_EQ("machine\nlearning\n", TextFileUtility::read(path));
    std::remove(path.c_str());
}

TEST(TextFileUtilityTest, ReadMissingFileReturnsEmpty) {
    EXPECT_EQ("", TextFileUtility::read("nonexistent.txt"));
}

}  // namespace
