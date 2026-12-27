#include <string>
#include <vector>

#include "gtest/gtest.h"

#include "docana/aozora_text_cleaner.h"
#include "docana/noun_extractor.h"
#include "docana/text_file_utility.h"

namespace {

const std::string kHeader =
    "題名\n著者\n\n"
    "-------------------------------------------------------\n"
    "【テキスト中に現れる記号について】\n\n"
    "《》：ルビ\n（例）云《い》われたり\n\n"
    "［＃］：入力者注\n（例）［＃地から１字上げ］\n"
    "-------------------------------------------------------\n";

TEST(AozoraTextCleanerTest, RemovesRuby) {
    EXPECT_EQ("疲労困憊して叫びました", AozoraTextCleaner::clean("疲労｜困憊《こんぱい》して叫《さけ》びました"));
}

TEST(AozoraTextCleanerTest, RemovesNotes) {
    EXPECT_EQ("一、午后の授業", AozoraTextCleaner::clean("［＃３字下げ］一、午后《ごご》の授業［＃「一、午后の授業」は中見出し］"));
}

// 外字の注記は、直前の「※」も取り除く。注記でない「※」は残す
TEST(AozoraTextCleanerTest, RemovesGaijiMarkWithNote) {
    EXPECT_EQ("前後※印", AozoraTextCleaner::clean("前※［＃「てへん＋劣」、第3水準1-84-77］後※印"));
}

TEST(AozoraTextCleanerTest, RemovesNestedNote) {
    EXPECT_EQ("前後", AozoraTextCleaner::clean("前※［＃「金＋※［＃「插」、第4水準2-13-28］のつくり」、161-下-29］後"));
}

TEST(AozoraTextCleanerTest, RemovesHeaderAndColophon) {
    EXPECT_EQ("本文です。", AozoraTextCleaner::clean(kHeader + "\n本文です。\n\n底本：「全集」出版社\n入力：入力者\n"));
}

// 本文の途中にある「底本：」では切らない
TEST(AozoraTextCleanerTest, KeepsColophonWordInsideLine) {
    EXPECT_EQ("これは底本：の話。\n続き。", AozoraTextCleaner::clean("これは底本：の話。\n続き。\n底本：「全集」\n"));
}

// 閉じていない記号があっても、後ろの行を巻き込まない
TEST(AozoraTextCleanerTest, KeepsUnclosedMarkup) {
    EXPECT_EQ("前《後\n次の行", AozoraTextCleaner::clean("前《後\n次《つぎ》の行\n"));
    EXPECT_EQ("前［＃後\n次の行", AozoraTextCleaner::clean("前［＃後\n次［＃傍点］の行\n"));
}

TEST(AozoraTextCleanerTest, KeepsPlainText) {
    EXPECT_EQ("", AozoraTextCleaner::clean(""));
    EXPECT_EQ("普通の［文章］です。--", AozoraTextCleaner::clean("普通の［文章］です。--\n"));
}

// 前後の行の単語がつながらないよう、本文の途中の改行は残す
TEST(AozoraTextCleanerTest, KeepsNewlinesBetweenLines) {
    EXPECT_EQ("machine\nlearning\n\n次の段落", AozoraTextCleaner::clean("\r\nmachine\r\nlearning\r\n\r\n次の段落\r\n"));

    NounExtractor ne;
    const std::vector<std::string> expected{"machine", "learning"};
    EXPECT_EQ(expected, ne.extractNoun(AozoraTextCleaner::clean("machine\r\nlearning\r\n")));
}

// CRLFのファイルでも、冒頭と底本情報を取り除ける
TEST(AozoraTextCleanerTest, CleansTextWithCrlf) {
    std::string text = kHeader + "\n本文です。\n\n底本：「全集」出版社\n";
    for (size_t pos = 0; (pos = text.find('\n', pos)) != std::string::npos; pos += 2) {
        text.replace(pos, 1, "\r\n");
    }
    EXPECT_EQ("本文です。", AozoraTextCleaner::clean(text));
}

// TextFileUtility::read() で読み込んだ実際の作品でも、本文だけになる
TEST(AozoraTextCleanerTest, CleansFileReadByTextFileUtility) {
    const std::string text = AozoraTextCleaner::clean(TextFileUtility::read("corpus/hashire_merosu.txt"));

    EXPECT_EQ(0u, text.find("　メロスは激怒した。必ず、かの邪智暴虐の王を"));
    for (const std::string mark : {"《", "》", "｜", "［＃", "底本", "青空文庫", "太宰治"}) {
        EXPECT_EQ(std::string::npos, text.find(mark)) << mark;
    }
}

// ルビで切れていた単語が、断片として抽出されなくなる
TEST(AozoraTextCleanerTest, PreventsFragmentsFromBeingExtracted) {
    NounExtractor ne;
    const std::string text = "みんなは叫《さけ》びました";
    EXPECT_FALSE(ne.extractNoun(text).empty());
    EXPECT_TRUE(ne.extractNoun(AozoraTextCleaner::clean(text)).empty());
}

}  // namespace
