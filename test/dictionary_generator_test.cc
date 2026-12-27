#include <cstdio>
#include <fstream>
#include <map>
#include <string>

#include "gtest/gtest.h"

#include "docana/dictionary_generator.h"

namespace {

// リポジトリの test/dict.csv を上書きしないよう、一時ファイルに書き出す
class DictionaryGeneratorTest : public ::testing::Test {
protected:
    std::string dict_path_ = ::testing::TempDir() + "docana_"
        + ::testing::UnitTest::GetInstance()->current_test_info()->name() + ".csv";

    void TearDown() override {
        std::remove(dict_path_.c_str());
    }
};

TEST_F(DictionaryGeneratorTest, GenerateAndRead) {
    DictionaryGenerator dg(dict_path_);
    ASSERT_TRUE(dg.generate());

    std::map<std::string, long long> dict;
    ASSERT_TRUE(dg.read(&dict));
    EXPECT_EQ(10, dict["$corpus_num"]);
    EXPECT_GT(dict["$sum_dl"], 0);
}

TEST_F(DictionaryGeneratorTest, GenerateFailsWithoutCorpusPaths) {
    DictionaryGenerator dg(dict_path_, "nonexistent.txt");
    EXPECT_FALSE(dg.generate());
}

// 不正な値と範囲外の値の行だけを読み飛ばす
TEST_F(DictionaryGeneratorTest, ReadSkipsInvalidValues) {
    std::ofstream(dict_path_) << "猫,abc\n犬,99999999999999999999\n鳥,3\n";

    DictionaryGenerator dg(dict_path_);
    std::map<std::string, long long> dict;
    ASSERT_TRUE(dg.read(&dict));
    const std::map<std::string, long long> expected{{"鳥", 3}};
    EXPECT_EQ(expected, dict);
}

// 総単語数が int の範囲を超えても読み込める
TEST_F(DictionaryGeneratorTest, ReadSumDlBeyondIntRange) {
    std::ofstream(dict_path_) << "$corpus_num,10\n$sum_dl,3000000000\n";

    DictionaryGenerator dg(dict_path_);
    std::map<std::string, long long> dict;
    ASSERT_TRUE(dg.read(&dict));
    EXPECT_EQ(3000000000LL, dict["$sum_dl"]);
}

}  // namespace
