/*
========================================================
TRIE (PREFIX TREE) – FULL FEATURE IMPLEMENTATION (C++)
========================================================

FEATURES INCLUDED:
1) Insert a word
2) Search a word
3) Delete a word safely
4) Word frequency counter
5) Prefix count (how many words start with a prefix)
6) Longest prefix match

--------------------------------------------------------
HOW TO INITIALISE & USE:
--------------------------------------------------------

Trie trie;                      // create trie object
trie.insert("apple");           // insert word
trie.insert("apple");           // insert again (frequency = 2)
trie.insert("app");

trie.search("apple");           // true
trie.getWordFrequency("apple"); // 2
trie.countWordsWithPrefix("app"); // 3
trie.longestPrefixMatch("applesauce"); // "apple"

trie.deleteWord("apple");       // removes one occurrence

========================================================
*/

#include <bits/stdc++.h>
using namespace std;

class Trie {
private:
    struct TrieNode {
        TrieNode* children[26];  // pointers to next characters
        bool isEnd;              // marks end of word
        int wordCount;           // frequency of complete word
        int prefixCount;         // number of words using this prefix

        TrieNode() {
            for (int i = 0; i < 26; i++)
                children[i] = nullptr;
            isEnd = false;
            wordCount = 0;
            prefixCount = 0;
        }
    };

    TrieNode* root;

    // Recursive helper for deleting a word
    bool deleteHelper(TrieNode* node, const string& word, int depth) {
        if (!node) return false;

        // reached end of word
        if (depth == word.size()) {
            if (!node->isEnd) return false;

            node->wordCount--;
            if (node->wordCount == 0)
                node->isEnd = false;

            return node->prefixCount == 0;
        }

        int idx = word[depth] - 'a';

        if (deleteHelper(node->children[idx], word, depth + 1)) {
            delete node->children[idx];
            node->children[idx] = nullptr;
        }

        node->prefixCount--;

        return node->prefixCount == 0 && !node->isEnd;
    }

public:
    // Constructor: initializes empty Trie
    Trie() {
        root = new TrieNode();
    }

    // INSERT a word into Trie
    void insert(const string& word) {
        TrieNode* node = root;

        for (char ch : word) {
            int idx = ch - 'a';

            if (!node->children[idx])
                node->children[idx] = new TrieNode();

            node = node->children[idx];
            node->prefixCount++;     // increment prefix usage
        }
        node->isEnd = true;
        node->wordCount++;          // increment word frequency
    }

    // SEARCH a full word
    bool search(const string& word) {
        TrieNode* node = root;

        for (char ch : word) {
            int idx = ch - 'a';
            if (!node->children[idx])
                return false;
            node = node->children[idx];
        }
        return node->isEnd;
    }

    // GET frequency of a word
    int getWordFrequency(const string& word) {
        TrieNode* node = root;

        for (char ch : word) {
            int idx = ch - 'a';
            if (!node->children[idx])
                return 0;
            node = node->children[idx];
        }
        return node->wordCount;
    }

    // COUNT words with given prefix
    int countWordsWithPrefix(const string& prefix) {
        TrieNode* node = root;

        for (char ch : prefix) {
            int idx = ch - 'a';
            if (!node->children[idx])
                return 0;
            node = node->children[idx];
        }
        return node->prefixCount;
    }

    // DELETE a word safely
    void deleteWord(const string& word) {
        deleteHelper(root, word, 0);
    }

    // LONGEST PREFIX MATCH
    string longestPrefixMatch(const string& word) {
        TrieNode* node = root;
        string current = "", result = "";

        for (char ch : word) {
            int idx = ch - 'a';
            if (!node->children[idx])
                break;

            node = node->children[idx];
            current += ch;

            if (node->isEnd)
                result = current;
        }
        return result;
    }
};

int main() {
    Trie trie;   // initialize Trie

    // INSERT
    trie.insert("apple");
    trie.insert("apple");
    trie.insert("app");
    trie.insert("apex");

    // SEARCH
    cout << trie.search("apple") << "\n";   // 1 (true)
    cout << trie.search("appl") << "\n";    // 0 (false)

    // WORD FREQUENCY
    cout << trie.getWordFrequency("apple") << "\n"; // 2
    cout << trie.getWordFrequency("app") << "\n";   // 1

    // PREFIX COUNT
    cout << trie.countWordsWithPrefix("ap") << "\n";   // 4
    cout << trie.countWordsWithPrefix("app") << "\n";  // 3

    // LONGEST PREFIX MATCH
    cout << trie.longestPrefixMatch("applesauce") << "\n"; // apple

    // DELETE WORD
    trie.deleteWord("apple");
    cout << trie.getWordFrequency("apple") << "\n"; // 1

    return 0;
}
