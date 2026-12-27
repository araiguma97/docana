#include <map>
#include <string>
#include <vector>

#include "gtest/gtest.h"

#include "docana/document_analyzer.h"
#include "docana/noun_extractor.h"
#include "docana/vectorizer_factory.h"

namespace {

class DocumentAnalyzerTest : public ::testing::TestWithParam<VectorizerType> {
protected:
    // 「天気」はありふれた語、「銀河」は珍しい語
    std::map<std::string, long long> dict_{
        {"$corpus_num", 100}, {"$sum_dl", 1000}, {"天気", 40}, {"銀河", 1}, {"汽車", 5}};
    NounExtractor ne_;
    DocumentAnalyzer da_{VectorizerFactory::create(GetParam(), dict_, ne_)};
};

TEST_P(DocumentAnalyzerTest, SameTextHasSimilarityOne) {
    EXPECT_NEAR(1.0, da_.calculateSimilarity("銀河と汽車", "銀河と汽車"), 1e-9);
}

TEST_P(DocumentAnalyzerTest, NoCommonTermHasSimilarityZero) {
    EXPECT_DOUBLE_EQ(0.0, da_.calculateSimilarity("銀河", "汽車"));
}

TEST_P(DocumentAnalyzerTest, SimilarityIsSymmetric) {
    const std::string a = "銀河と汽車";
    const std::string b = "銀河と天気";
    const double sim = da_.calculateSimilarity(a, b);
    EXPECT_GT(sim, 0.0);
    EXPECT_LT(sim, 1.0);
    EXPECT_DOUBLE_EQ(sim, da_.calculateSimilarity(b, a));
}

TEST_P(DocumentAnalyzerTest, EmptyText) {
    EXPECT_TRUE(da_.extractTerm("", 10).empty());
    EXPECT_DOUBLE_EQ(0.0, da_.calculateSimilarity("", "銀河"));
}

TEST_P(DocumentAnalyzerTest, ExtractTermRespectsSize) {
    EXPECT_EQ(0u, da_.extractTerm("銀河と汽車と天気", 0).size());
    EXPECT_EQ(2u, da_.extractTerm("銀河と汽車と天気", 2).size());
    EXPECT_EQ(3u, da_.extractTerm("銀河と汽車と天気", 10).size());
}

// 語と順番は extractTerm と同じで、スコアはベクトル化した値と一致する
TEST_P(DocumentAnalyzerTest, ExtractTermWithScoreMatchesExtractTerm) {
    const std::string text = "銀河と銀河と汽車と天気";
    const auto elements = da_.extractTermWithScore(text, 10);
    const auto terms = da_.extractTerm(text, 10);
    ASSERT_EQ(3u, elements.size());
    ASSERT_EQ(3u, terms.size());

    std::map<std::string, double> expected_scores;
    for (const auto& element : VectorizerFactory::create(GetParam(), dict_, ne_)->vectorize(text)) {
        expected_scores[element.term] = element.score;
    }
    for (size_t i = 0; i < elements.size(); i++) {
        EXPECT_EQ(terms[i], elements[i].term);
        EXPECT_DOUBLE_EQ(expected_scores[elements[i].term], elements[i].score);
        if (i > 0) {
            EXPECT_GE(elements[i - 1].score, elements[i].score);
        }
    }
}

TEST_P(DocumentAnalyzerTest, ExtractTermWithScoreRespectsSize) {
    EXPECT_TRUE(da_.extractTermWithScore("", 10).empty());
    EXPECT_TRUE(da_.extractTermWithScore("銀河と汽車", 0).empty());

    const auto elements = da_.extractTermWithScore("銀河と銀河と汽車", 1);
    ASSERT_EQ(1u, elements.size());
    EXPECT_EQ("銀河", elements[0].term);
}

TEST_P(DocumentAnalyzerTest, FindSimilarDocumentsSortsBySimilarity) {
    da_.addDocument("無関係", "天気");
    da_.addDocument("一部同じ", "銀河と天気");
    da_.addDocument("同じ", "銀河と汽車");

    const auto docs = da_.findSimilarDocuments("銀河と汽車", 10);
    ASSERT_EQ(3u, docs.size());
    EXPECT_EQ("同じ", docs[0].doc_id);
    EXPECT_EQ("一部同じ", docs[1].doc_id);
    EXPECT_EQ("無関係", docs[2].doc_id);

    // 1組ずつ計算した類似度と一致する
    EXPECT_DOUBLE_EQ(da_.calculateSimilarity("銀河と汽車", "銀河と汽車"), docs[0].similarity);
    EXPECT_DOUBLE_EQ(da_.calculateSimilarity("銀河と汽車", "銀河と天気"), docs[1].similarity);
    EXPECT_DOUBLE_EQ(0.0, docs[2].similarity);
}

TEST_P(DocumentAnalyzerTest, FindSimilarDocumentsRespectsSize) {
    EXPECT_TRUE(da_.findSimilarDocuments("銀河", 10).empty());

    da_.addDocument("a", "銀河");
    da_.addDocument("b", "汽車");
    EXPECT_TRUE(da_.findSimilarDocuments("銀河", 0).empty());

    const auto docs = da_.findSimilarDocuments("汽車", 1);
    ASSERT_EQ(1u, docs.size());
    EXPECT_EQ("b", docs[0].doc_id);
}

TEST_P(DocumentAnalyzerTest, FindSimilarDocumentsOrdersTiesById) {
    da_.addDocument("b", "銀河");
    da_.addDocument("a", "銀河");

    const auto docs = da_.findSimilarDocuments("銀河", 10);
    ASSERT_EQ(2u, docs.size());
    EXPECT_EQ("a", docs[0].doc_id);
    EXPECT_EQ("b", docs[1].doc_id);
}

TEST_P(DocumentAnalyzerTest, AddDocumentOverwritesSameId) {
    da_.addDocument("a", "汽車");
    da_.addDocument("a", "銀河");

    const auto docs = da_.findSimilarDocuments("銀河", 10);
    ASSERT_EQ(1u, docs.size());
    EXPECT_NEAR(1.0, docs[0].similarity, 1e-9);
}

INSTANTIATE_TEST_SUITE_P(AllVectorizers, DocumentAnalyzerTest,
    ::testing::Values(VectorizerType::Bow, VectorizerType::TfIdf, VectorizerType::Bm25));

// 出現数が同じなら、珍しい語が上位になる
TEST(DocumentAnalyzerRankingTest, RareTermRanksFirst) {
    const std::map<std::string, long long> dict{
        {"$corpus_num", 100}, {"$sum_dl", 1000}, {"天気", 40}, {"銀河", 1}, {"汽車", 5}};
    NounExtractor ne;
    const std::vector<std::string> expected{"銀河", "汽車", "天気"};
    for (auto type : {VectorizerType::TfIdf, VectorizerType::Bm25}) {
        DocumentAnalyzer da(VectorizerFactory::create(type, dict, ne));
        EXPECT_EQ(expected, da.extractTerm("天気と汽車と銀河", 3));
    }
}

}  // namespace
