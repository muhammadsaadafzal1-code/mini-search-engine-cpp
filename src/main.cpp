// Mini Search Engine - menu-driven console UI over the SearchEngine
// inverted-index class.

#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

#include "SearchEngine.h"

namespace {

std::string trim(const std::string& text) {
    std::size_t first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    std::size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

std::string readText(const std::string& prompt) {
    std::string value;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, value);
        value = trim(value);
        if (!value.empty()) return value;
        std::cout << "  Input cannot be empty. Please try again.\n";
    }
}

int readInt(const std::string& prompt, int minimum, int maximum) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= minimum && value <= maximum) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cout << "  Please enter a number between " << minimum << " and "
                  << maximum << ".\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

void runSearch(const SearchEngine& engine) {
    std::string query = readText("\nEnter your search query: ");
    auto results = engine.search(query);
    if (results.empty()) {
        std::cout << "\nNo results for \"" << query
                  << "\". Try different keywords.\n";
        return;
    }
    std::cout << "\n" << results.size() << " result(s) for \"" << query
              << "\", ranked by TF-IDF relevance:\n";
    int rank = 1;
    for (const auto& result : results) {
        std::cout << "\n" << rank++ << ". " << result.title << "  [score "
                  << std::fixed << std::setprecision(2) << result.score
                  << "]\n   " << result.snippet << '\n';
    }
}

void printMenu() {
    std::cout << "\n==========================================\n"
              << "         MINI SEARCH ENGINE\n"
              << "==========================================\n"
              << "1. Search\n"
              << "2. Add a document\n"
              << "3. List all documents\n"
              << "4. Index statistics\n"
              << "5. Reload sample documents\n"
              << "0. Exit\n"
              << "------------------------------------------\n";
}

}  // namespace

int main() {
    SearchEngine engine;
    engine.loadSampleDocuments();

    std::cout << "Welcome to the Mini Search Engine.\n"
              << "Indexed " << engine.documentCount() << " sample documents ("
              << engine.uniqueWordCount() << " unique words).\n"
              << "Try searching for: sorting algorithms, shortest path, "
                 "hash table\n";

    int choice;
    do {
        printMenu();
        choice = readInt("Enter your choice: ", 0, 5);

        switch (choice) {
            case 1:
                runSearch(engine);
                break;
            case 2: {
                std::string title = readText("\nDocument title: ");
                std::string body = readText("Document text: ");
                int id = engine.addDocument(title, body);
                std::cout << "Document indexed with ID " << id
                          << ". It is searchable immediately.\n";
                break;
            }
            case 3:
                std::cout << "\nDocuments in the index:\n";
                for (const auto& document : engine.allDocuments()) {
                    std::cout << "  [" << document.id << "] "
                              << document.title << '\n';
                }
                break;
            case 4:
                std::cout << "\n========== Index Statistics ==========\n"
                          << "Documents     : " << engine.documentCount()
                          << "\nUnique words  : " << engine.uniqueWordCount()
                          << "\nRanking       : TF-IDF (title matches "
                             "count double)\n";
                break;
            case 5:
                engine.loadSampleDocuments();
                std::cout << "\nSample documents reloaded.\n";
                break;
            case 0:
                std::cout << "\nHappy searching!\n";
                break;
        }
    } while (choice != 0);

    return 0;
}
