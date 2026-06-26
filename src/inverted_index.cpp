#include "inverted_index.hpp"

void InvertedIndex::addDocument(
    const Document& document,
    const std::vector<std::string>& tokens
) {
    // if it does not exist it will be initialized empty, 
    // and then filled by document id in the key and 0 in 
    // the value, and then ++ done
    for (const std::string& token : tokens) {
        ++index_[token][document.id()];
    }
}

std::unordered_map<int, int> InvertedIndex::findToken(
    const std::string& token
) const {
    auto it = index_.find(token);

    if (it == index_.end()) {
        return {};
    }

    return it->second;
}

bool InvertedIndex::containsToken(const std::string& token) const {
    return index_.find(token) != index_.end();
}