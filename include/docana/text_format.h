/**
 * @file text_format.h
 */
#pragma once

/**
 * テキストの形式。解析の前に、形式に応じた前処理をするために使う。
 */
enum class TextFormat {
    Plain,  ///< 前処理をしない
    Aozora  ///< 青空文庫。AozoraTextCleaner で本文だけにする
};
