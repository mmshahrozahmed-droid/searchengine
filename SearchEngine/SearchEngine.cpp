// SearchEngine.cpp
#include "SearchEngine.h"
#include <fstream>
#include <sstream>
#include <iostream>

using namespace std;

vector<string> SearchEngine::tokenize(const string &line) {
    string clean;
    for (char c : line) {
        if (isalnum((unsigned char)c)) clean += tolower((unsigned char)c);
        else clean += ' ';
    }
    stringstream ss(clean);
    vector<string> tokens;
    string word;
    while (ss >> word) tokens.push_back(word);
    return tokens;
}

void SearchEngine::indexDirectory(const string &dirPath) {
    if (!fs::exists(dirPath) || !fs::is_directory(dirPath)) {
        cerr << "Invalid directory: " << dirPath << "\n";
        return;
    }

    for (auto &entry : fs::directory_iterator(dirPath)) {
        if (entry.is_regular_file() && entry.path().extension() == ".txt") {
            indexFile(entry.path().string());
        }
    }
    cout << "Indexed " << docsIndexed.size() << " document(s).\n";
}

void SearchEngine::indexFile(const string &filePath) {
    ifstream fin(filePath);
    if (!fin.is_open()) {
        cerr << "Failed to open " << filePath << "\n";
        return;
    }

    docsIndexed.push_back(filePath);
    string line;
    while (getline(fin, line)) {
        vector<string> words = tokenize(line);
        for (auto &w : words)
            trie.insert(w, filePath);
    }
    fin.close();
}

vector<pair<string, int>> SearchEngine::search(const string &query, size_t maxResults) {
    vector<string> words = tokenize(query);
    unordered_map<string, int> scores;

    for (auto &w : words) {
        auto freqMap = trie.getFreqMap(w);
        for (auto &p : freqMap)
            scores[p.first] += p.second;
    }

    vector<pair<string, int>> results(scores.begin(), scores.end());
    sort(results.begin(), results.end(), [](auto &a, auto &b) {
        if (a.second != b.second) return a.second > b.second;
        return a.first < b.first;
    });

    if (results.size() > maxResults)
        results.resize(maxResults);
    return results;
}

vector<pair<string, string>> SearchEngine::getSnippets(const string &query, int linesPerDoc) {
    vector<string> words = tokenize(query);
    vector<pair<string, string>> snippets;

    for (const string &doc : docsIndexed) {
        ifstream fin(doc);
        if (!fin.is_open()) continue;

        string line;
        int count = 0;
        string snippet;
        while (getline(fin, line) && count < linesPerDoc) {
            string lower = line;
            transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
            for (auto &w : words) {
                if (lower.find(w) != string::npos) {
                    snippet += line + "\n";
                    count++;
                    break;
                }
            }
        }
        if (!snippet.empty())
            snippets.push_back({doc, snippet});
    }

    return snippets;
}
