// Trie.cpp
#include "Trie.h"

int charIndex(char c) {
    if (c >= 'a' && c <= 'z') return c - 'a';
    if (c >= '0' && c <= '9') return 26 + (c - '0');
    return -1;
}

string cleanWord(const string &s) {
    string out;
    for (char c : s) {
        if (isalnum((unsigned char)c)) out.push_back(tolower((unsigned char)c));
    }
    return out;
}

Trie::Trie() {
    root = new TrieNode();
}

void Trie::insert(const string &word, const string &doc) {
    if (word.empty()) return;
    TrieNode* cur = root;
    for (char ch : word) {
        int idx = charIndex(ch);
        if (idx < 0) continue;
        if (!cur->children[idx]) cur->children[idx] = new TrieNode();
        cur = cur->children[idx];
    }
    cur->isEnd = true;
    cur->freq[doc]++;
}

TrieNode* Trie::findNode(const string &word) {
    TrieNode* cur = root;
    for (char ch : word) {
        int idx = charIndex(ch);
        if (idx < 0 || !cur->children[idx]) return nullptr;
        cur = cur->children[idx];
    }
    return cur;
}

unordered_map<string, int> Trie::getFreqMap(const string &word) {
    TrieNode* node = findNode(word);
    if (!node || !node->isEnd) return {};
    return node->freq;
}
