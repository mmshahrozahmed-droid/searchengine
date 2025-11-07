// main.cpp
#include "SearchEngine.h"
#include <iostream>
using namespace std;

int main() {
    SearchEngine engine;
    string path = "data"; // directory with text files
    engine.indexDirectory(path);

    cout << "\nEnter your search query (type ':q' to quit)\n";
    while (true) {
        cout << "\nQuery> ";
        string query;
        getline(cin, query);
        if (query == ":q" || query == "quit" || query == "exit") break;

        auto results = engine.search(query);
        if (results.empty()) {
            cout << "No results found.\n";
            continue;
        }

        cout << "\nTop results:\n";
        for (size_t i = 0; i < results.size(); ++i)
            cout << i + 1 << ". " << results[i].first << " (" << results[i].second << " matches)\n";

        cout << "\nShow snippets? (y/n): ";
        string choice;
        getline(cin, choice);
        if (!choice.empty() && (choice[0] == 'y' || choice[0] == 'Y')) {
            auto snippets = engine.getSnippets(query);
            for (auto &s : snippets) {
                cout << "\n----- " << s.first << " -----\n" << s.second << "\n";
            }
        }
    }

    cout << "\nExiting Search Engine.\n";
    return 0;
}
