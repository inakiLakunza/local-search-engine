
#pragma once

#include "document.hpp"
#include "tokenizer.hpp"
#include "inverted_index.hpp"


struct SearchResult {
    int document_id;
    std::string path;
    double score;
    std::vector<std::string> matched_tokens;
};


class SearchEngine {
public:
    void indexDirectory(const std::string& directory_path);

    std::vector<SearchResult> search(const std::string& query, std::size_t max_results = 10) const;

private:
    std::vector<Document> documents_;
    Tokenizer tokenizer_;
    InvertedIndex index_;
};