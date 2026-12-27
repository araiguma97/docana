# docana

## 特徴

* 文書のベクトル化（Bag of Words, tf-idf, Okapi BM25）
* 文書の特徴語抽出
* 文書間の類似度計算（コサイン類似度）
* 類似文書検索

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
        std::map<std::string, int> dict;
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
    牧人 信実 王城 濁流 邪智 暴君 磔 刑場 花婿 身代り
    0.0417838
    ```

類似文書検索の例は [samples/sample.cc](samples/sample.cc) を参照。`samples` ディレクトリで `../build/samples/docana_sample` を実行すると試せる。

### 辞書生成

1. コーパスとして用いるテキストファイルをひとつのディレクトリに入れておく
1. 次のコマンドで、コーパスリストファイル `corpus_paths.txt` を作成する

    ```sh
    find <corpus_dir_name> -name "*.txt" > corpus_paths.txt
    ```

1. 次のコードをコンパイルする

    ```cpp
    // dict_generation.cc
    #include <docana/dictionary_generator.h>

    int main() {
        DictionaryGenerator dg;
        return dg.generate() ? 0 : 1;
    }
    ```

    ```sh
    g++ -std=c++14 dict_generation.cc -I/usr/local/include -L/usr/local/lib -ldocana -lmecab -o dict_generation
    ```

1. `corpus_paths.txt` があるディレクトリで実行すると、辞書ファイル（`dict.csv`）が生成される

### 固有名詞や未知語を含める

既定では、固有名詞（地名・人名など）と、MeCabの辞書にない語（新しい英単語など）は抽出されない。含める場合は `NounExtractorOptions` を指定する。

```cpp
NounExtractorOptions options;
options.include_proper_nouns  = true;
options.include_unknown_words = true;

DictionaryGenerator dg("./dict.csv", "./corpus_paths.txt", options);  // 辞書生成
NounExtractor noun_extractor(options);                                // 文書の解析
```

辞書にない語は「珍しい語」とみなされてスコアが高くなるため、辞書も同じ設定で生成し直すこと。

## テスト

```sh
ctest --test-dir build --output-on-failure
```
