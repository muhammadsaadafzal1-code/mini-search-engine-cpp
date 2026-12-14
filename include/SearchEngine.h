#pragma once

#include <cstddef>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

// A miniature search engine built on an inverted index:
//     word  ->  { document id -> times the word appears in that document }
// Indexing a document costs O(words); answering a query only touches
// the documents that contain the query words, never the whole corpus.
// Results are ranked with TF-IDF, the classic information-retrieval
// scoring scheme used by early web search engines.
class SearchEngine {
public:
    struct Document {
        int id;
        std::string title;
        std::string body;
    };
    struct Result {
        int documentId;
        std::string title;
        double score;
        std::string snippet;
    };

private:
    std::vector<Document> documents;
    std::unordered_map<std::string, std::unordered_map<int, int>> index;
    std::unordered_set<std::string> stopWords;
    int nextId;

    static std::vector<std::string> tokenise(const std::string& text);
    std::string makeSnippet(const Document& document,
                            const std::vector<std::string>& queryWords) const;

public:
    SearchEngine();

    int addDocument(const std::string& title, const std::string& body);
    std::vector<Result> search(const std::string& query,
                               std::size_t maxResults = 10) const;

    std::size_t documentCount() const;
    std::size_t uniqueWordCount() const;
    const std::vector<Document>& allDocuments() const;

    void loadSampleDocuments();
};
