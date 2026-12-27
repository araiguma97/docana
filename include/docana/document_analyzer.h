/**
 * @file document_analyzer.h
 */
#pragma once

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "document_element.h"
#include "similar_document.h"
#include "vectorizer.h"

/**
 * 文書を解析する処理についてのFacadeクラス。
 */
class DocumentAnalyzer {
public:
    explicit DocumentAnalyzer(std::unique_ptr<Vectorizer> vectorizer): vectorizer_(std::move(vectorizer)) {};

    /**
     * 文書の特徴語を抽出する
     * @param doc_text 文書のテキスト
     * @param size     抽出する特徴語の数
     * @return 特徴語一覧
     */
    std::vector<std::string> extractTerm(const std::string& doc_text, const size_t size);

    /**
     * 文書の特徴語を、スコア付きで抽出する
     * @param doc_text 文書のテキスト
     * @param size     抽出する特徴語の数
     * @return スコアの高い順の特徴語一覧。スコアの尺度はベクトル化の方式によって異なる
     */
    std::vector<DocumentElement> extractTermWithScore(const std::string& doc_text, const size_t size);

    /**
     * 2つの文書間の類似度を計算する
     * @param doc_text1 文書1のテキスト
     * @param doc_text2 文書2のテキスト
     * @return コサイン類似度
     */
    double calculateSimilarity(const std::string& doc_text1, const std::string& doc_text2);

    /**
     * 類似文書検索の対象となる文書を登録する。
     * 登録時に一度だけベクトル化するため、同じ文書群を何度検索しても解析し直さない。
     * @param doc_id   文書を区別する名前（ファイルのパスなど）。登録済みの名前なら上書きする
     * @param doc_text 文書のテキスト
     */
    void addDocument(const std::string& doc_id, const std::string& doc_text);

    /**
     * 登録した文書から、似ている文書を探す
     * @param doc_text 検索元の文書のテキスト
     * @param size     結果の最大数
     * @return 似ている順の文書一覧。類似度が同じなら名前順。検索元と同じ文書も、登録してあれば含まれる
     */
    std::vector<SimilarDocument> findSimilarDocuments(const std::string& doc_text, const size_t size);

private:
    std::unique_ptr<Vectorizer> vectorizer_;
    std::map<std::string, std::vector<DocumentElement>> doc_vecs_;
};
