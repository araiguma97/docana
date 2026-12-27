/**
 * @file aozora_text_cleaner.h
 */
#pragma once

#include <string>

/**
 * 青空文庫のテキストから、本文以外の部分を取り除くクラス。
 * ルビや注記が残っていると、「叫《さけ》びました」の「叫」と「びました」のように、
 * 単語が途中で切れて抽出されてしまう。
 */
class AozoraTextCleaner {
public:
    /**
     * 青空文庫のテキストを本文だけにする。次のものを取り除く。
     * - 冒頭の題名・著者名と「テキスト中に現れる記号について」の説明（説明がなければ冒頭は残す）
     * - 末尾の底本情報（「底本：」以降）
     * - ルビ（《》）と、ルビの開始位置を示す記号（｜）
     * - 入力者注（［＃］）と、その直前の「※」
     * 改行は単語の区切りになるため残す。ただし、CRLFはLFに揃え、本文の前後の改行は取り除く。
     * @param text 青空文庫のテキスト（UTF-8）
     * @return 本文
     */
    static std::string clean(const std::string& text);

private:
    static std::string normalizeNewlines(const std::string& text);
    static std::string extractBody(const std::string& text);
    static std::string removeMarkup(const std::string& body);
    static std::string trimNewlines(const std::string& text);
};
