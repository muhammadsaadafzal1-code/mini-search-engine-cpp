# Mini Search Engine — C++ Inverted Index Project

A console search engine that indexes documents with an **inverted
index** and ranks results with **TF-IDF** — the same core ideas behind
real search engines, implemented from scratch in C++17. It ships with
8 sample documents about computer science, and you can add your own
documents and search them instantly.

## Features

- **Inverted index**: every word maps to the documents containing it,
  with per-document term frequencies
- **TF-IDF ranking**: rare words that appear often in a document push
  it up; words appearing in every document count for almost nothing
- **Title boost**: matches in a document's title count double
- **Tokenisation**: case-insensitive, punctuation-aware word splitting
- **Stop-word removal**: "the", "and", "of", ... are never indexed
- **Snippets**: each result shows the text around the first match
- Add documents at runtime — they are searchable immediately
- Index statistics (documents, unique words)

## How it works

```text
Documents                          Inverted index
---------------------------        --------------------------------------
[1] Introduction to Data     ->    "sorting"  -> {doc 2: 5, doc 8: 1}
    Structures                     "graph"    -> {doc 4: 3}
[2] Sorting Algorithms       ->    "hash"     -> {doc 1: 1, doc 7: 4}
    Compared                       "index"    -> {doc 3: 2}
...
```

1. **Indexing** — each document is tokenised into lowercase words,
   stop words are dropped, and the index records how often each word
   occurs in that document.
2. **Querying** — the query is tokenised the same way, and only the
   documents listed under those words are ever looked at. The rest of
   the corpus is untouched, which is why search stays fast as the
   collection grows.
3. **Ranking** — each matching document is scored with TF-IDF:

   ```text
   score = sum over query words of  TF x IDF
   TF    = 1 + log(times the word appears in this document)
   IDF   = log(1 + total documents / documents containing the word)
   ```

| Operation | Complexity |
| --- | --- |
| Index one document | O(words in the document) |
| Search | O(matches for the query words + R log R) to rank R results |
| Memory | O(total distinct word/document pairs) |

## Build and run

```bash
make
./search_engine
```

Or manually:

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude -o search_engine src/main.cpp src/SearchEngine.cpp
./search_engine
```

## Example session

```text
Welcome to the Mini Search Engine.
Indexed 8 sample documents (unique words shown in statistics).

Enter your choice: 1

Enter your search query: sorting algorithms

3 result(s) for "sorting algorithms", ranked by TF-IDF relevance:

1. Sorting Algorithms Compared  [score ...]
   Bubble sort and insertion sort are simple but slow on large inputs...

2. Introduction to Data Structures  [score ...]
   Data structures organise data so algorithms can access it...

3. Career Guide for Software Developers  [score ...]
   ...a GitHub portfolio with data structures, algorithms and...
```

Try also: `shortest path`, `hash table`, `github portfolio`,
`dynamic programming`.

## Project structure

```text
.
├── include/
│   └── SearchEngine.h   # inverted index + TF-IDF interface
├── src/
│   ├── SearchEngine.cpp # tokenisation, indexing, ranking, snippets
│   └── main.cpp         # menu UI + input validation
├── Makefile
└── README.md
```

## Possible extensions

- Phrase search using word positions in the index
- Boolean queries (`sorting AND algorithms`, `graph NOT tree`)
- Stemming (`sorting`, `sorted`, `sorts` -> `sort`)
- Persisting the index to disk and loading documents from files

## Author

Muhammad Saad Afzal — [github.com/muhammadsaadafzal1-code](https://github.com/muhammadsaadafzal1-code)
