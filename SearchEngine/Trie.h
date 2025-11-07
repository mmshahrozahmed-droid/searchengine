// Trie.h
#ifndef TRIE_H
#define TRIE_H

#include <bits/stdc++.h>
using namespace std;

struct TrieNode {
    bool isEnd;
    array<TrieNode*, 37> children; // 26 letters + 10 digits + 1 buffer
    unordered_map<string, int> freq;

    TrieNode() {
        isEnd = false;
        children.fill(nullptr);
    }
};

int charIndex(char c);
string cleanWord(const string &s);

class Trie {
private:
    TrieNode* root;

public:
    Trie();
    void insert(const string &word, const string &doc);
    TrieNode* findNode(const string &word);
    unordered_map<string, int> getFreqMap(const string &word);
};

#endif
