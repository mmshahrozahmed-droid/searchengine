// SearchEngine.h
#ifndef SEARCH_ENGINE_H
#define SEARCH_ENGINE_H

#include "Trie.h"
#include <filesystem>
namespace fs = std::filesystem;

class SearchEngine {
private:
    Trie trie;
    vector<string> docsIndexed;
    vector<string> tokenize(const string &line);

public:
    void indexDirectory(const string &dirPath);
    void indexFile(const string &filePath);
    vector<pair<string, int>> search(const string &query, size_t maxResults = 10);
    vector<pair<string, string>> getSnippets(const string &query, int linesPerDoc = 2);
};

#endif
