#include "SearchEngine.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <utility>

SearchEngine::SearchEngine()
    : stopWords({"a",   "an",  "the", "and", "or",  "of",  "to",  "in",
                 "is",  "are", "was", "were", "for", "on",  "with", "as",
                 "by",  "at",  "from", "it",  "this", "that", "be", "has",
                 "have", "had", "not", "but", "its", "into", "than", "then",
                 "so",  "such", "if",  "when", "which", "who", "will",
                 "would", "can", "could", "should", "may", "might", "do",
                 "does", "did", "i",   "you", "he",  "she", "we",  "they"}),
      nextId(1) {}

// Splits text into lowercase alphanumeric words: "C++ is fast!" ->
// {"c", "is", "fast"} (stop words are filtered later, at index time).
std::vector<std::string> SearchEngine::tokenise(const std::string& text) {
    std::vector<std::string> words;
    std::string current;
    for (char ch : text) {
        unsigned char c = static_cast<unsigned char>(ch);
        if (std::isalnum(c)) {
            current += static_cast<char>(std::tolower(c));
        } else if (!current.empty()) {
            words.push_back(current);
            current.clear();
        }
    }
    if (!current.empty()) words.push_back(current);
    return words;
}

int SearchEngine::addDocument(const std::string& title,
                              const std::string& body) {
    Document document{nextId++, title, body};
    documents.push_back(document);

    // Title words are indexed twice: a match in the title is a strong
    // relevance signal, so it earns double term frequency.
    std::vector<std::string> words = tokenise(title);
    std::vector<std::string> titleWords = words;
    words.insert(words.end(), titleWords.begin(), titleWords.end());
    std::vector<std::string> bodyWords = tokenise(body);
    words.insert(words.end(), bodyWords.begin(), bodyWords.end());

    for (const std::string& word : words) {
        if (stopWords.count(word) > 0) continue;
        index[word][document.id]++;  // term frequency within this document
    }
    return document.id;
}

std::string SearchEngine::makeSnippet(
    const Document& document,
    const std::vector<std::string>& queryWords) const {
    std::string lowerBody = document.body;
    std::transform(lowerBody.begin(), lowerBody.end(), lowerBody.begin(),
                   [](unsigned char c) {
                       return static_cast<char>(std::tolower(c));
                   });

    std::size_t best = std::string::npos;
    for (const std::string& word : queryWords) {
        std::size_t pos = lowerBody.find(word);
        if (pos != std::string::npos &&
            (best == std::string::npos || pos < best)) {
            best = pos;
        }
    }
    if (best == std::string::npos) {
        return document.body.substr(0, 90) +
               (document.body.size() > 90 ? "..." : "");
    }
    std::size_t start = best > 30 ? best - 30 : 0;
    std::string snippet = document.body.substr(start, 90);
    if (start > 0) snippet = "..." + snippet;
    if (start + 90 < document.body.size()) snippet += "...";
    return snippet;
}

std::vector<SearchEngine::Result> SearchEngine::search(
    const std::string& query, std::size_t maxResults) const {
    std::vector<std::string> queryWords;
    for (const std::string& word : tokenise(query)) {
        if (stopWords.count(word) == 0 &&
            std::find(queryWords.begin(), queryWords.end(), word) ==
                queryWords.end()) {
            queryWords.push_back(word);
        }
    }
    if (queryWords.empty() || documents.empty()) return {};

    // TF-IDF scoring:
    //   TF  = how often the word appears in this document
    //   IDF = log(total documents / documents containing the word)
    // Rare, frequent-in-this-document words score highest; words that
    // appear in every document contribute almost nothing.
    std::unordered_map<int, double> scores;
    double totalDocuments = static_cast<double>(documents.size());

    for (const std::string& word : queryWords) {
        auto it = index.find(word);
        if (it == index.end()) continue;
        double documentsWithWord = static_cast<double>(it->second.size());
        double idf = std::log(1.0 + totalDocuments / documentsWithWord);
        for (const auto& [documentId, frequency] : it->second) {
            double tf = 1.0 + std::log(static_cast<double>(frequency));
            scores[documentId] += tf * idf;
        }
    }

    std::vector<Result> results;
    for (const auto& [documentId, score] : scores) {
        const Document& document =
            documents[static_cast<std::size_t>(documentId - 1)];
        results.push_back({documentId, document.title, score,
                           makeSnippet(document, queryWords)});
    }
    std::sort(results.begin(), results.end(),
              [](const Result& a, const Result& b) {
                  if (a.score != b.score) return a.score > b.score;
                  return a.documentId < b.documentId;
              });
    if (results.size() > maxResults) results.resize(maxResults);
    return results;
}

std::size_t SearchEngine::documentCount() const { return documents.size(); }
std::size_t SearchEngine::uniqueWordCount() const { return index.size(); }
const std::vector<SearchEngine::Document>& SearchEngine::allDocuments() const {
    return documents;
}

void SearchEngine::loadSampleDocuments() {
    documents.clear();
    index.clear();
    nextId = 1;

    addDocument("Introduction to Data Structures",
                "Data structures organise data so algorithms can access it "
                "efficiently. Arrays, linked lists, stacks, queues, trees "
                "and hash tables are the fundamental building blocks. "
                "Choosing the right data structure is often more important "
                "than optimising the algorithm itself.");
    addDocument("Sorting Algorithms Compared",
                "Bubble sort and insertion sort are simple but slow on "
                "large inputs. Merge sort guarantees O(n log n) time and "
                "is stable, while quick sort is usually faster in "
                "practice. Every comparison based sorting algorithm needs "
                "at least O(n log n) comparisons in the worst case.");
    addDocument("How Search Engines Rank Pages",
                "A search engine builds an inverted index that maps each "
                "word to the documents containing it. Ranking then scores "
                "documents with signals such as term frequency and "
                "inverse document frequency, so rare words that appear "
                "often in a document push it to the top of the results.");
    addDocument("Graphs and Shortest Paths",
                "Graphs model networks such as roads, friendships and "
                "computer connections. Breadth first search finds the "
                "fewest hops, depth first search explores deeply, and "
                "Dijkstra algorithm finds the shortest path in a weighted "
                "graph using a priority queue.");
    addDocument("Object Oriented Programming in C++",
                "Classes bundle data with the functions that operate on "
                "it. Encapsulation hides internal details, inheritance "
                "reuses code through base and derived classes, and "
                "polymorphism lets one interface behave in many ways "
                "through virtual functions.");
    addDocument("Dynamic Programming Patterns",
                "Dynamic programming solves problems by combining answers "
                "to overlapping subproblems. Classic examples include the "
                "knapsack problem, longest common subsequence and "
                "shortest path in a grid. Memoisation and tabulation are "
                "the two standard techniques.");
    addDocument("Hash Tables Explained",
                "A hash table maps keys to buckets using a hash function. "
                "Collisions are handled with chaining or open addressing. "
                "With a good hash function and resizing, insert, lookup "
                "and delete all run in average constant time.");
    addDocument("Career Guide for Software Developers",
                "Employers look for strong problem solving, clean code, "
                "and projects that prove you can build complete software. "
                "A GitHub portfolio with data structures, algorithms and "
                "real applications helps a developer stand out when "
                "applying for jobs and internships.");
}
