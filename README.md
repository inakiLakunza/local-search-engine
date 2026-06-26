# Local Search Engine in C++17

A command-line local search engine written in modern C++17.

The program indexes `.txt` files from a folder and allows the user to search them using keywords. It returns ranked results showing which documents match the query best.

This project is designed to practice practical C++ data structures, file parsing, STL algorithms, class design, and clean project organization.

---

## Goals

Build a small but realistic search engine with:

* document loading from a directory
* text tokenization
* stop-word removal
* inverted index construction
* keyword search
* multi-word query search
* ranked search results
* command-line interaction
* basic tests

The focus is not advanced information retrieval theory. The focus is clean C++17 code using the STL correctly.

---

## Example Usage

Given this folder:

```text
data/
  cpp.txt
  python.txt
  machine_learning.txt
```

Run:

```bash
./local_search data
```

Example interaction:

```text
Indexed 3 documents.

search> cpp memory ownership

Results:
1. cpp.txt                  score: 7.25
   matches: cpp, memory, ownership

2. machine_learning.txt     score: 1.30
   matches: memory

search> quit
```

---

## Project Structure

```text
local_search/
├── include/
│   └── search/
│       ├── document.hpp
│       ├── tokenizer.hpp
│       ├── inverted_index.hpp
│       ├── search_engine.hpp
│       └── query_parser.hpp
│
├── src/
│   ├── document.cpp
│   ├── tokenizer.cpp
│   ├── inverted_index.cpp
│   ├── search_engine.cpp
│   └── query_parser.cpp
│
├── examples/
│   └── basic_example.cpp
│
├── tests/
│   ├── test_tokenizer.cpp
│   ├── test_inverted_index.cpp
│   └── test_search_engine.cpp
│
├── data/
│   ├── cpp.txt
│   ├── python.txt
│   └── machine_learning.txt
│
├── main.cpp
├── CMakeLists.txt
└── README.md
```

---

## Main Concepts

### Document

Represents one loaded text file.

Suggested fields:

```cpp
class Document {
public:
    Document(int id, std::string path, std::string content);

    int id() const;
    const std::string& path() const;
    const std::string& content() const;

private:
    int id_;
    std::string path_;
    std::string content_;
};
```

Each document has:

* a unique integer ID
* a file path
* full text content

The search engine should store documents by ID.

---

### Tokenizer

Converts raw text into normalized tokens.

Example:

```text
"C++ is great, and C++ is fast!"
```

May become:

```text
["c", "is", "great", "and", "c", "is", "fast"]
```

Then after stop-word removal:

```text
["c", "great", "c", "fast"]
```

Suggested responsibilities:

* lowercase text
* remove punctuation
* split by whitespace
* remove empty tokens
* optionally remove stop words

Suggested API:

```cpp
class Tokenizer {
public:
    std::vector<std::string> tokenize(const std::string& text) const;

private:
    bool isStopWord(const std::string& token) const;
};
```

Suggested stop words:

```text
the
a
an
and
or
of
to
in
is
are
was
were
for
with
on
```

---

### Inverted Index

The inverted index is the core data structure.

Instead of storing:

```text
document -> words
```

It stores:

```text
word -> documents containing that word
```

Example:

```text
cpp.txt:
  "cpp memory ownership"

python.txt:
  "python memory garbage collector"
```

Inverted index:

```text
cpp       -> cpp.txt
memory    -> cpp.txt, python.txt
ownership -> cpp.txt
python    -> python.txt
garbage   -> python.txt
collector -> python.txt
```

Suggested internal structure:

```cpp
std::unordered_map<std::string, std::unordered_map<int, int>> index_;
```

Meaning:

```text
token -> document_id -> frequency
```

Example:

```text
"memory" -> { 0: 1, 1: 1 }
"cpp"    -> { 0: 3 }
```

This lets you answer:

* which documents contain this word?
* how many times does this word appear in each document?

Suggested API:

```cpp
class InvertedIndex {
public:
    void addDocument(const Document& document, const std::vector<std::string>& tokens);

    std::unordered_map<int, int> findToken(const std::string& token) const;

    bool containsToken(const std::string& token) const;

private:
    std::unordered_map<std::string, std::unordered_map<int, int>> index_;
};
```

---

### Search Result

Represents one result returned by a search.

Suggested structure:

```cpp
struct SearchResult {
    int document_id;
    std::string path;
    double score;
    std::vector<std::string> matched_tokens;
};
```

Results should be sorted from highest score to lowest score.

---

### Search Engine

Coordinates everything.

Responsibilities:

* load documents from a directory
* tokenize documents
* build the index
* accept a query
* tokenize the query
* find matching documents
* calculate scores
* return sorted results

Suggested API:

```cpp
class SearchEngine {
public:
    void indexDirectory(const std::string& directory_path);

    std::vector<SearchResult> search(const std::string& query, std::size_t max_results = 10) const;

private:
    std::vector<Document> documents_;
    Tokenizer tokenizer_;
    InvertedIndex index_;
};
```

---

## Ranking

Start with a simple score.

For each query token:

```text
score += frequency of token in document
```

Example:

Query:

```text
cpp memory
```

Document A:

```text
cpp cpp memory
```

Score:

```text
cpp appears 2 times
memory appears 1 time
score = 3
```

Later, improve ranking using a lightweight TF-IDF-style formula:

```text
score += term_frequency * inverse_document_frequency
```

Where:

```text
term_frequency = number of times token appears in document

inverse_document_frequency = log(total_documents / documents_containing_token)
```

You do not need to implement TF-IDF immediately. Start with frequency-based ranking first.

---

## Required Features

### Version 1

Implement the minimal working version:

* load all `.txt` files from a directory
* create `Document` objects
* tokenize document contents
* build an inverted index
* search by one word
* print matching documents

Example:

```bash
./local_search data
```

```text
search> cpp

Results:
1. cpp.txt score: 3
```

---

### Version 2

Add multi-word search:

```text
search> cpp memory ownership
```

A document should match if it contains at least one query token.

Results should be sorted by score descending.

---

### Version 3

Add matched token reporting:

```text
Results:
1. cpp.txt score: 5
   matches: cpp, memory
```

---

### Version 4

Add stop-word removal.

This query:

```text
the cpp and memory
```

Should behave like:

```text
cpp memory
```

---

### Version 5

Add phrase search.

Example:

```text
search> "smart pointer"
```

This should only match documents containing the exact phrase:

```text
smart pointer
```

This requires storing enough information to check word order.

Possible design:

```cpp
std::unordered_map<std::string, std::unordered_map<int, std::vector<int>>> positional_index_;
```

Meaning:

```text
token -> document_id -> positions where token appears
```

Example:

```text
"smart"   -> document 0 -> [4, 20]
"pointer" -> document 0 -> [5, 21]
```

Then `"smart pointer"` matches because `pointer` appears immediately after `smart`.

---

### Version 6

Add result snippets.

For each result, show a short section of the document around the first match.

Example:

```text
1. cpp.txt score: 6.2
   ... ownership is usually handled with smart pointers and RAII ...
```

---

### Version 7

Add index saving/loading.

Instead of rebuilding the index every time, save it to disk.

Suggested files:

```text
.index/documents.txt
.index/tokens.txt
```

This is optional but useful practice for serialization.

---

## Suggested Classes

### `Document`

Stores document metadata and content.

### `Tokenizer`

Normalizes text and converts it into tokens.

### `InvertedIndex`

Stores token-to-document mappings.

### `QueryParser`

Parses raw user input.

Possible query type:

```cpp
enum class QueryType {
    Keywords,
    Phrase,
    Empty
};
```

Possible parsed query:

```cpp
struct ParsedQuery {
    QueryType type;
    std::vector<std::string> tokens;
    std::string original_text;
};
```

### `SearchEngine`

High-level interface used by `main.cpp`.

---

## Important Edge Cases

Handle these cases explicitly:

* directory does not exist
* directory exists but contains no `.txt` files
* file cannot be opened
* empty file
* empty query
* query with only stop words
* token not found in any document
* duplicate words in query
* uppercase/lowercase differences
* punctuation in text
* punctuation in query
* multiple spaces
* very common words
* requesting more results than available

---

## Example Data

Create `data/cpp.txt`:

```text
C++ is a systems programming language.
Modern C++ uses RAII, ownership, move semantics, and smart pointers.
Memory management is explicit but can be safe when using standard library tools.
```

Create `data/python.txt`:

```text
Python is a high level programming language.
It has automatic memory management and a large standard library.
Python code is often concise and readable.
```

Create `data/machine_learning.txt`:

```text
Machine learning systems use data, models, training, and evaluation.
Neural networks learn from examples.
Large models require careful optimization and memory management.
```

---

## Expected Searches

Search:

```text
memory
```

Expected result:

```text
cpp.txt
python.txt
machine_learning.txt
```

Search:

```text
ownership
```

Expected result:

```text
cpp.txt
```

Search:

```text
standard library
```

Expected result:

```text
cpp.txt
python.txt
```

Search:

```text
neural networks
```

Expected result:

```text
machine_learning.txt
```

Search:

```text
nonexistentword
```

Expected result:

```text
No results found.
```

---

## Testing Plan

Write tests for each important component.

### Tokenizer Tests

Test:

```text
"Hello, WORLD!"
```

Expected:

```text
["hello", "world"]
```

Test:

```text
"C++ is fast."
```

Expected depends on your tokenizer design. A simple tokenizer may produce:

```text
["c", "fast"]
```

or:

```text
["cpp", "fast"]
```

Choose one behavior and document it.

### Inverted Index Tests

Given:

```text
doc0 = "cpp cpp memory"
doc1 = "python memory"
```

Expected:

```text
cpp -> doc0 frequency 2
memory -> doc0 frequency 1, doc1 frequency 1
python -> doc1 frequency 1
```

### Search Engine Tests

Given three documents:

```text
cpp memory ownership
python memory
machine learning model
```

Search:

```text
memory
```

Expected:

```text
cpp document
python document
```

Search:

```text
ownership
```

Expected:

```text
cpp document only
```

Search:

```text
model
```

Expected:

```text
machine learning document only
```

---

## Compile Manually

From the project root:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic \
    -Iinclude \
    main.cpp \
    src/document.cpp \
    src/tokenizer.cpp \
    src/inverted_index.cpp \
    src/query_parser.cpp \
    src/search_engine.cpp \
    -o local_search
```

Run:

```bash
./local_search data
```

On Windows/MSYS2, run:

```bash
./local_search.exe data
```

---

## CMake Build

Example `CMakeLists.txt`:

```cmake
cmake_minimum_required(VERSION 3.16)

project(local_search LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(search_core
    src/document.cpp
    src/tokenizer.cpp
    src/inverted_index.cpp
    src/query_parser.cpp
    src/search_engine.cpp
)

target_include_directories(search_core PUBLIC include)

add_executable(local_search main.cpp)
target_link_libraries(local_search PRIVATE search_core)

add_executable(test_tokenizer tests/test_tokenizer.cpp)
target_link_libraries(test_tokenizer PRIVATE search_core)

add_executable(test_inverted_index tests/test_inverted_index.cpp)
target_link_libraries(test_inverted_index PRIVATE search_core)

add_executable(test_search_engine tests/test_search_engine.cpp)
target_link_libraries(test_search_engine PRIVATE search_core)
```

Build:

```bash
cmake -S . -B build -G Ninja
cmake --build build
```

Run:

```bash
./build/local_search data
```

On Windows/MSYS2:

```bash
./build/local_search.exe data
```

---

## Design Rules

Use these constraints:

* C++17 only
* no `using namespace std`
* no raw `new` or `delete`
* prefer value types
* prefer `const std::string&` when passing large strings
* prefer returning values instead of printing inside core logic
* keep printing in `main.cpp`
* keep parsing/indexing/searching separate
* write small functions
* test each class separately

---

## Suggested Implementation Order

1. Create the project structure.
2. Implement `Document`.
3. Implement `Tokenizer`.
4. Test `Tokenizer`.
5. Implement `InvertedIndex`.
6. Test `InvertedIndex`.
7. Implement `SearchEngine::indexDirectory`.
8. Implement one-word search.
9. Implement multi-word search.
10. Sort results by score.
11. Add matched token reporting.
12. Add CLI loop in `main.cpp`.
13. Add stop-word removal.
14. Add phrase search.
15. Add snippets.
16. Add optional index saving/loading.

---

## Difficulty

This project is harder than a basic CRUD/file-processing program because the main challenge is internal data modeling.

You need to decide:

* how to represent documents
* how to represent tokens
* how to map tokens to documents
* how to score results
* how to sort results
* how to avoid mixing CLI code with search logic
* how to test each component independently

The project is still small enough to finish, but large enough to feel like a real C++ program.
