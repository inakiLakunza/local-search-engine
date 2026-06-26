
#pragma once

#include "document.hpp"

#include <string>
#include <unordered_map>
#include <vector>


class InvertedIndex {
public:
    void addDocument(const Document& document, const std::vector<std::string>& tokens);

    std::unordered_map<int, int> findToken(const std::string& token) const;

    bool containsToken(const std::string& token) const;

private:
    std::unordered_map<std::string, std::unordered_map<int, int>> index_;
};
