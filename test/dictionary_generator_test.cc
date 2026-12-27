#include <cstdio>
#include <filesystem>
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
    ASSERT_TRUE(dg.generate("corpus"));

    std::map<std::string, long long> dict;
    ASSERT_TRUE(dg.read(&dict));
    EXPECT_EQ(10, dict["$corpus_num"]);
    EXPECT_GT(dict["$sum_dl"], 0);
}

// コーパスを一時ディレクトリに用意する
class GenerateDictionaryTest : public DictionaryGeneratorTest {
protected:
    std::filesystem::path corpus_dir_ = dict_path_ + "_corpus";

    void SetUp() override {
        std::filesystem::remove_all(corpus_dir_);
        std::filesystem::create_directories(corpus_dir_ / "sub");
    }

    void TearDown() override {
        std::filesystem::remove_all(corpus_dir_);
        DictionaryGeneratorTest::TearDown();
    }

    void writeCorpus(const std::string& name, const std::string& text) {
        std::ofstream(corpus_dir_ / name) << text;
    }
};

// サブディレクトリの中も読み、.txt 以外は無視する
TEST_F(GenerateDictionaryTest, ReadsOnlyTextFilesRecursively) {
    writeCorpus("a.txt", "猫");
    writeCorpus("sub/b.txt", "猫と犬");
    writeCorpus("c.csv", "鳥");

    DictionaryGenerator dg(dict_path_);
    std::map<std::string, long long> dict;
    ASSERT_TRUE(dg.generate(corpus_dir_.string()));
    ASSERT_TRUE(dg.read(&dict));
    const std::map<std::string, long long> expected{{"$corpus_num", 2}, {"$sum_dl", 3}, {"犬", 1}, {"猫", 2}};
    EXPECT_EQ(expected, dict);
}

// 青空文庫の形式を指定したときだけ、ルビが取り除かれる
TEST_F(GenerateDictionaryTest, CleansAozoraTextOnlyWhenRequested) {
    writeCorpus("a.txt", "猫《ねこ》と犬");

    DictionaryGenerator dg(dict_path_);
    std::map<std::string, long long> raw;
    ASSERT_TRUE(dg.generate(corpus_dir_.string()));
    ASSERT_TRUE(dg.read(&raw));
    EXPECT_EQ(1u, raw.count("ねこ"));

    std::map<std::string, long long> cleaned;
    ASSERT_TRUE(dg.generate(corpus_dir_.string(), TextFormat::Aozora));
    ASSERT_TRUE(dg.read(&cleaned));
    const std::map<std::string, long long> expected{{"$corpus_num", 1}, {"$sum_dl", 2}, {"犬", 1}, {"猫", 1}};
    EXPECT_EQ(expected, cleaned);
}

// 失敗したときは、既存の辞書を上書きしない
TEST_F(GenerateDictionaryTest, FailsWithoutTextFiles) {
    std::ofstream(dict_path_) << "鳥,3\n";

    DictionaryGenerator dg(dict_path_);
    EXPECT_FALSE(dg.generate(corpus_dir_.string()));
    EXPECT_FALSE(dg.generate((corpus_dir_ / "nonexistent").string()));

    std::map<std::string, long long> dict;
    ASSERT_TRUE(dg.read(&dict));
    const std::map<std::string, long long> expected{{"鳥", 3}};
    EXPECT_EQ(expected, dict);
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
