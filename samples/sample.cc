#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

#include "docana/aozora_text_cleaner.h"
#include "docana/document_analyzer.h"
#include "docana/dictionary_generator.h"
#include "docana/noun_extractor.h"
#include "docana/text_file_utility.h"
#include "docana/vectorizer_factory.h"

class DocanaSample {
public:
    void printTerm(const std::string doc_path);
    void printSimilarDocuments(const std::string doc_path);
    void generateDict();
};

void DocanaSample::printTerm(const std::string doc_path) {
    std::map<std::string, long long> dict;
    DictionaryGenerator dg;
    dg.read(&dict);
    NounExtractor ne;
    auto vectorizer = VectorizerFactory::create(VectorizerType::Bm25, dict, ne);
    DocumentAnalyzer da(std::move(vectorizer));

    std::string doc_text = AozoraTextCleaner::clean(TextFileUtility::read(doc_path));
    std::vector<std::string> terms = da.extractTerm(doc_text, 10);

    for (const auto& term : terms) {
        std::cout << term << " ";
    }
}

void DocanaSample::printSimilarDocuments(const std::string doc_path) {
    std::map<std::string, long long> dict;
    DictionaryGenerator dg;
    dg.read(&dict);
    NounExtractor ne;
    auto vectorizer = VectorizerFactory::create(VectorizerType::Bm25, dict, ne);
    DocumentAnalyzer da(std::move(vectorizer));

    std::string doc_text = AozoraTextCleaner::clean(TextFileUtility::read(doc_path));

    for (const auto& entry : std::filesystem::directory_iterator("doc")) {
        std::string target_path = entry.path().string();
        std::string target_text = AozoraTextCleaner::clean(TextFileUtility::read(target_path));
        da.addDocument(target_path, target_text);
    }

    for (const auto& similar_doc : da.findSimilarDocuments(doc_text, 10)) {
        std::cout << similar_doc.doc_id << std::endl;
    }
}

void DocanaSample::generateDict() {
    DictionaryGenerator dg;
    dg.generate("doc", TextFormat::Aozora);
}

int main() {
    DocanaSample da_sample;
    // da_sample.generateDict(); 
    const std::string doc_path = "doc/gingatetsudono_yoru.txt";
    std::cout << "特徴語: ";
    da_sample.printTerm(doc_path);
    std::cout << std::endl;
    std::cout << "類似文書: " << std::endl;
    da_sample.printSimilarDocuments(doc_path);
}
