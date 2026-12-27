#include "docana/aozora_text_cleaner.h"

#include <string>

namespace {

const std::string kLegendTitle  = "【テキスト中に現れる記号について】";
const std::string kSeparator    = "----------";
const std::string kColophon     = "底本：";
const std::string kRubyBegin    = "《";
const std::string kRubyEnd      = "》";
const std::string kRubyStart    = "｜";
const std::string kNoteBegin    = "［＃";
const std::string kBracketBegin = "［";
const std::string kBracketEnd   = "］";
const std::string kGaiji        = "※";

bool startsWithAt(const std::string& str, const size_t pos, const std::string& token) {
    return str.compare(pos, token.size(), token) == 0;
}

/**
 * ルビの終わりの次の位置を返す。同じ行で閉じていなければnposを返す。
 */
size_t findRubyEnd(const std::string& str, const size_t begin) {
    const size_t end = str.find(kRubyEnd, begin);
    if (end == std::string::npos || str.find('\n', begin) < end) {
        return std::string::npos;
    }
    return end + kRubyEnd.size();
}

/**
 * 注記の終わりの次の位置を返す。同じ行で閉じていなければnposを返す。
 * 注記の中に別の注記が入ることがあるため、括弧の対応を数える。
 */
size_t findNoteEnd(const std::string& str, const size_t begin) {
    int depth = 0;
    for (size_t i = begin; i < str.size() && str[i] != '\n';) {
        if (startsWithAt(str, i, kBracketBegin)) {
            depth++;
            i += kBracketBegin.size();
        } else if (startsWithAt(str, i, kBracketEnd)) {
            depth--;
            i += kBracketEnd.size();
            if (depth == 0) {
                return i;
            }
        } else {
            i++;
        }
    }
    return std::string::npos;
}

}  // namespace

std::string AozoraTextCleaner::clean(const std::string& text) {
    return trimNewlines(removeMarkup(extractBody(normalizeNewlines(text))));
}

std::string AozoraTextCleaner::normalizeNewlines(const std::string& text) {
    std::string normalized;
    normalized.reserve(text.size());
    for (size_t i = 0; i < text.size(); i++) {
        if (text[i] == '\r' && i + 1 < text.size() && text[i + 1] == '\n') {
            continue;
        }
        normalized += text[i];
    }
    return normalized;
}

std::string AozoraTextCleaner::extractBody(const std::string& text) {
    // 記号の説明は区切り線で囲まれているため、説明の後の区切り線までを冒頭とみなす
    size_t begin = 0;
    const size_t legend = text.find(kLegendTitle);
    if (legend != std::string::npos) {
        const size_t separator = text.find(kSeparator, legend);
        if (separator != std::string::npos) {
            begin = text.find_first_not_of('-', separator);
            if (begin == std::string::npos) {
                return "";
            }
        }
    }

    // 本文中の「底本：」で切らないよう、行頭のものだけを探す
    size_t end = text.find(kColophon, begin);
    while (end != std::string::npos && end != 0 && text[end - 1] != '\n') {
        end = text.find(kColophon, end + kColophon.size());
    }
    return text.substr(begin, end == std::string::npos ? std::string::npos : end - begin);
}

std::string AozoraTextCleaner::removeMarkup(const std::string& body) {
    std::string cleaned;
    cleaned.reserve(body.size());

    for (size_t i = 0; i < body.size();) {
        size_t next = std::string::npos;
        if (startsWithAt(body, i, kRubyBegin)) {
            next = findRubyEnd(body, i);
        } else if (startsWithAt(body, i, kNoteBegin)) {
            next = findNoteEnd(body, i);
        } else if (startsWithAt(body, i, kGaiji + kNoteBegin)) {
            next = findNoteEnd(body, i + kGaiji.size());
        } else if (startsWithAt(body, i, kRubyStart)) {
            next = i + kRubyStart.size();
        }

        if (next == std::string::npos) {
            cleaned += body[i];
            i++;
        } else {
            i = next;
        }
    }

    return cleaned;
}

std::string AozoraTextCleaner::trimNewlines(const std::string& text) {
    const size_t begin = text.find_first_not_of('\n');
    if (begin == std::string::npos) {
        return "";
    }
    return text.substr(begin, text.find_last_not_of('\n') - begin + 1);
}
