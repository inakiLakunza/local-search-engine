#include "tokenizer.hpp"

#include <algorithm>
#include <cctype>
#include <string>
#include <unordered_set>
#include <vector>

namespace {

const std::unordered_set<std::string> STOPWORDS = {
    "the", "a", "an", "and", "or",
    "of", "to", "in", "is", "are",
    "was", "were", "for", "with", "on",
};

bool isTokenCharacter(unsigned char ch) {
    return std::isalnum(ch);
}

char toLowerChar(unsigned char ch) {
    return static_cast<char>(std::tolower(ch));
}

}

bool Tokenizer::isStopWord(const std::string& word) const {
    return STOPWORDS.find(word) != STOPWORDS.end();
}

std::vector<std::string> Tokenizer::tokenize(const std::string& text) const {
    std::vector<std::string> result;
    std::string currentToken;

    auto pushCurrentToken = [&]() {
        if (!currentToken.empty() && !isStopWord(currentToken)) {
            result.push_back(currentToken);
        }

        currentToken.clear();
    };

    for (unsigned char ch : text) {
        if (isTokenCharacter(ch)) {
            currentToken.push_back(toLowerChar(ch));
        } else {
            pushCurrentToken();
        }
    }

    pushCurrentToken();

    return result;
}