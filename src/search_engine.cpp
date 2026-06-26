
#include "search_engine.hpp"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include <algorithm>

namespace {

std::string readFile(
    const std::filesystem::path& path,
    std::ios::openmode mode = std::ios::in
) {
    std::ifstream file(path, mode);

    if (!file) {
        throw std::runtime_error(
            "Could not open file: " + path.string()
        );
    };

    std::ostringstream buffer;
    buffer << file.rdbuf();

    return buffer.str();
    
}

}




void SearchEngine::indexDirectory(
    const std::string& directory_path
) {
    // Load .txt files from directory, tokenize and index
    std::filesystem::path directory(directory_path);
    
    if (!std::filesystem::is_directory(directory)) {
        throw std::runtime_error("Path is not a directory: " + directory_path);
    }

    for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator(directory)) {
        if (!entry.is_regular_file()) {
            continue;
        }

        const std::filesystem::path path = entry.path();

        if (path.extension() != ".txt") {
            continue;
        }

        const int documentID = static_cast<int>(documents_.size());
        const std::string content = readFile(path);

        Document document{
            documentID,
            path.string(),
            content,
        };

        std::vector<std::string> tokens = tokenizer_.tokenize(document.content());

        index_.addDocument(document, tokens);

        documents_.push_back(std::move(document));
    }

}

std::vector<SearchResult> SearchEngine::search(
    const std::string& query,
    std::size_t max_results
) const {
    if (max_results == 0) {
        return {};
    }

    std::unordered_map<int, double> scores;
    std::unordered_map<int, std::vector<std::string>> matched_tokens;

    const std::vector<std::string> query_tokens = tokenizer_.tokenize(query);

    for (const std::string& token : query_tokens) {
        const auto& tokenMap = index_.findToken(token);

        if (tokenMap.empty()) {
            continue;
        }

        for (const auto& [docID, freq] : tokenMap) {
            scores[docID] += static_cast<double>(freq);
            matched_tokens[docID].push_back(token);
        }
    }

    std::vector<SearchResult> results;
    results.reserve(scores.size());

    for (const auto& [docID, score] : scores) {
        const Document& document = documents_.at(static_cast<std::size_t>(docID));

        results.push_back(SearchResult{
            docID,
            document.path(),
            score,
            matched_tokens[docID]
        });
    }

    std::sort(
        results.begin(),
        results.end(),
        [](const SearchResult& a, const SearchResult& b) {
            return a.score > b.score;
        }
    );

    if (results.size() > max_results) {
        results.resize(max_results);
    }

    return results;
}