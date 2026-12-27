# docana

## 特徴

* 文書のベクトル化（Bag of Words, tf-idf, Okapi BM25）
* 文書の特徴語抽出
* 文書間の類似度計算（コサイン類似度）
* 類似文書検索
* 青空文庫のテキストの前処理（ルビ・注記などの除去）

## 必要なもの

* g++
* CMake
* [MeCab](https://taku910.github.io/mecab/)
* [GoogleTest](https://github.com/google/googletest)（テストのビルドに必要）

Ubuntuの場合:

```sh
sudo apt-get install g++ cmake mecab libmecab-dev mecab-ipadic-utf8 libgtest-dev
```

## インストール

```sh
git clone https://github.com/araiguma97/docana.git
cd docana
cmake -S . -B build
cmake --build build
sudo cmake --install build
```

## 使い方

### 文書の特徴語抽出と類似度計算

1. 次のコードをコンパイルする

    ```cpp
    // example.cc
    #include <iostream>
    #include <map>
    #include <string>
    #include <utility>

    #include <docana/dictionary_generator.h>
    #include <docana/document_analyzer.h>
    #include <docana/noun_extractor.h>
    #include <docana/text_file_utility.h>
    #include <docana/vectorizer_factory.h>

    int main() {
        // 辞書（./dict.csv）を読み込む
        std::map<std::string, long long> dict;
        DictionaryGenerator dg;
        if (!dg.read(&dict)) {
            return 1;
        }

        // noun_extractorは、DocumentAnalyzerより長く生存させること
        NounExtractor noun_extractor;
        DocumentAnalyzer da(VectorizerFactory::create(VectorizerType::Bm25, dict, noun_extractor));

        std::string text1 = TextFileUtility::read("doc/hashire_merosu.txt");
        std::string text2 = TextFileUtility::read("doc/rashomon.txt");

        // 特徴語を10語抽出する
        for (const auto& term : da.extractTerm(text1, 10)) {
            std::cout << term << " ";
        }
        std::cout << std::endl;

        // コサイン類似度を計算する
        std::cout << da.calculateSimilarity(text1, text2) << std::endl;
    }
    ```

    ```sh
    g++ -std=c++14 example.cc -I/usr/local/include -L/usr/local/lib -ldocana -lmecab -o example
    ```

1. `samples` ディレクトリ（`dict.csv` と `doc/` がある場所）で実行する

    ```sh
    cd samples
    ../example
    ```

    ```text
    メロス セリヌンティウス 此 太宰 ディオニス 昭和 シラクス 筑摩書房 フィロストラトス ゼウス
    0.08578
    ```

特徴語のスコアも必要な場合は、`extractTermWithScore` を使う。スコアの尺度はベクトル化の方式によって異なるため、方式の違うスコア同士は比べられない。

```cpp
for (const auto& element : da.extractTermWithScore(text1, 10)) {
    std::cout << element.term << " " << element.score << std::endl;
}
```

### 類似文書検索

検索対象の文書を `addDocument` で登録しておき、`findSimilarDocuments` で似ている順に取り出す。文書の解析は登録時の一度だけなので、同じ文書群を繰り返し検索できる。

```cpp
da.addDocument("羅生門", TextFileUtility::read("doc/rashomon.txt"));
da.addDocument("檸檬", TextFileUtility::read("doc/lemon.txt"));

// 似ている順に、最大10件を取り出す
for (const auto& doc : da.findSimilarDocuments(text1, 10)) {
    std::cout << doc.doc_id << " " << doc.similarity << std::endl;
}
```

ファイルから検索する例は [samples/sample.cc](samples/sample.cc) を参照。`samples` ディレクトリで `../build/samples/docana_sample` を実行すると試せる。

### 青空文庫のテキストの前処理

青空文庫のテキストには、ルビ（`《》`）や注記（`［＃］`）、底本情報などが含まれる。そのまま解析すると、「叫《さけ》びました」が「叫」と「びました」に分かれるなど、本文にない語が抽出される。`AozoraTextCleaner` を通すと、本文だけを解析できる。

```cpp
#include <docana/aozora_text_cleaner.h>

std::string text = AozoraTextCleaner::clean(TextFileUtility::read("doc/hashire_merosu.txt"));
```

テキストの文字コードはUTF-8にしておくこと（青空文庫で配布されているファイルはShift_JIS）。冒頭の題名と著者名も取り除かれる。改行は、前後の行の単語がつながらないように残される。

### 辞書生成

1. コーパスとして用いるテキストファイル（`.txt`、UTF-8）をひとつのディレクトリに入れておく（サブディレクトリに分けてもよい）
1. 次のコードをコンパイルする（`corpus` はコーパスのディレクトリのパス）

    ```cpp
    // dict_generation.cc
    #include <docana/dictionary_generator.h>

    int main() {
        DictionaryGenerator dg("dict.csv");
        return dg.generate("corpus") ? 0 : 1;
    }
    ```

    ```sh
    g++ -std=c++14 dict_generation.cc -I/usr/local/include -L/usr/local/lib -ldocana -lmecab -o dict_generation
    ```

1. 実行すると、辞書ファイル（`dict.csv`）が生成される

青空文庫のテキストをコーパスにする場合は、2番目の引数に `TextFormat::Aozora` を渡すと、`AozoraTextCleaner` で本文だけにしてから解析する。

```cpp
dg.generate("corpus", TextFormat::Aozora);
```

### 抽出される語

一般名詞とサ変名詞に加えて、固有名詞（地名・人名など）と、MeCabの辞書にない語（新しい英単語など）も抽出される。

辞書（`dict.csv`）にない語は「珍しい語」とみなされてスコアが高くなる。固有名詞や未知語を含まない古い辞書を使っている場合は、生成し直すこと。

## テスト

```sh
ctest --test-dir build --output-on-failure
```
