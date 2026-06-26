#include "search_engine.hpp"

#include <exception>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

namespace {

std::size_t countTxtFiles(const std::filesystem::path& directory) {
    std::size_t count = 0;

    for (const std::filesystem::directory_entry& entry :
         std::filesystem::directory_iterator(directory)) {
        if (!entry.is_regular_file()) {
            continue;
        }

        if (entry.path().extension() == ".txt") {
            ++count;
        }
    }

    return count;
}

void printMatches(const std::vector<std::string>& matchedTokens) {
    if (matchedTokens.empty()) {
        return;
    }

    std::cout << "   matches: ";

    for (std::size_t i = 0; i < matchedTokens.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }

        std::cout << matchedTokens[i];
    }

    std::cout << "\n";
}

void printResults(const std::vector<SearchResult>& results) {
    if (results.empty()) {
        std::cout << "No results found.\n";
        return;
    }

    std::cout << "Results:\n";

    for (std::size_t i = 0; i < results.size(); ++i) {
        const SearchResult& result = results[i];

        const std::string filename =
            std::filesystem::path(result.path).filename().string();

        std::cout << i + 1 << ". " << filename
                  << " score: " << result.score << "\n";

        printMatches(result.matched_tokens);
        std::cout << "\n";
    }
}

} // namespace

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: local_search <directory>\n";
        return 1;
    }

    const std::string directoryPath = argv[1];

    try {
        SearchEngine engine;
        engine.indexDirectory(directoryPath);

        const std::size_t indexedFiles =
            countTxtFiles(std::filesystem::path(directoryPath));

        std::cout << "Indexed " << indexedFiles << " .txt files.\n";
        std::cout << "Type a search query, or type 'quit' to exit.\n\n";

        std::string query;

        while (true) {
            std::cout << "search> ";

            if (!std::getline(std::cin, query)) {
                break;
            }

            if (query == "quit" || query == "exit") {
                break;
            }

            const std::vector<SearchResult> results = engine.search(query);
            printResults(results);
        }

        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << "\n";
        return 1;
    }
}