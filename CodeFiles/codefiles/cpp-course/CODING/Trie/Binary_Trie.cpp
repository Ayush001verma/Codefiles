/*
========================================================
BINARY TRIE (64-BIT) – XOR-FOCUSED IMPLEMENTATION (C++)
========================================================

FEATURES INCLUDED (K-th smallest REMOVED):
1) Insert number (multiset supported)
2) Remove number
3) Maximum XOR with a given number
4) Minimum XOR with a given number
5) Count numbers with (x XOR num) < K
6) Maximum XOR pair in an array
7) Minimum XOR pair in an array

--------------------------------------------------------
DESIGNED FOR:
• XOR problems
• Competitive programming
• Interviews
• 64-bit integers (long long)
========================================================
*/

#include <bits/stdc++.h>
using namespace std;

class BinaryTrie {
private:
    struct Node {
        Node* child[2];
        long long cnt;   // how many numbers pass through this node

        Node() {
            child[0] = child[1] = nullptr;
            cnt = 0;
        }
    };

    Node* root;
    static const int MAX_BIT = 63; // 64-bit numbers

public:
    BinaryTrie() {
        root = new Node();
    }

    // INSERT a number
    void insert(long long x) {
        Node* node = root;
        node->cnt++;

        for (int b = MAX_BIT; b >= 0; b--) {
            int bit = (x >> b) & 1;
            if (!node->child[bit])
                node->child[bit] = new Node();
            node = node->child[bit];
            node->cnt++;
        }
    }

    // REMOVE a number (assumes it exists)
    void remove(long long x) {
        Node* node = root;
        node->cnt--;

        for (int b = MAX_BIT; b >= 0; b--) {
            int bit = (x >> b) & 1;
            node = node->child[bit];
            node->cnt--;
        }
    }

    // MAXIMUM XOR with given number
    long long getMaxXor(long long x) {
        Node* node = root;
        long long ans = 0;

        for (int b = MAX_BIT; b >= 0; b--) {
            int bit = (x >> b) & 1;
            int want = 1 - bit;

            if (node->child[want] && node->child[want]->cnt > 0) {
                ans |= (1LL << b);
                node = node->child[want];
            } else {
                node = node->child[bit];
            }
        }
        return ans;
    }

    // MINIMUM XOR with given number
    long long getMinXor(long long x) {
        Node* node = root;
        long long ans = 0;

        for (int b = MAX_BIT; b >= 0; b--) {
            int bit = (x >> b) & 1;

            if (node->child[bit] && node->child[bit]->cnt > 0) {
                node = node->child[bit];
            } else {
                ans |= (1LL << b);
                node = node->child[1 - bit];
            }
        }
        return ans;
    }

    // COUNT numbers such that (x XOR num) < K
    long long countXorLessThan(long long x, long long K) {
        Node* node = root;
        long long res = 0;

        for (int b = MAX_BIT; b >= 0; b--) {
            if (!node) break;

            int xb = (x >> b) & 1;
            int kb = (K >> b) & 1;

            if (kb == 1) {
                if (node->child[xb])
                    res += node->child[xb]->cnt;
                node = node->child[1 - xb];
            } else {
                node = node->child[xb];
            }
        }
        return res;
    }

    // MAXIMUM XOR PAIR IN ARRAY
    long long maxXorPair(const vector<long long>& arr) {
        BinaryTrie t;
        long long ans = 0;

        for (long long x : arr) {
            if (t.root->cnt > 0)
                ans = max(ans, t.getMaxXor(x));
            t.insert(x);
        }
        return ans;
    }

    long long minXorPair(const vector<long long>& arr) {
        BinaryTrie t;
        long long ans = LLONG_MAX;

        for (long long x : arr) {
            if (t.root->cnt > 0) {
                long long cur = t.getMinXor(x);
                ans = min(ans, cur);
            }
            t.insert(x);
        }
        return ans;
    }

    long long getMaxOr(long long x) {
        Node* node = root;
        long long num = 0;

        for (int b = MAX_BIT; b >= 0; b--) {
            int xb = (x >> b) & 1;

            int pref, alt;
            if (xb == 0) {
                pref = 1; alt = 0;
            } else {
                pref = 0; alt = 1;
            }

            if (node->child[pref] && node->child[pref]->cnt > 0) {
                node = node->child[pref];
                if (pref) num |= (1LL << b);
            } else {
                node = node->child[alt];
                if (alt) num |= (1LL << b);
            }
        }
        return num;
    }
};

/*
====================
EXAMPLE MAIN
====================
*/

int main() {
    BinaryTrie bt;

    vector<long long> a = {10, 5, 25, 2};

    // Insert elements
    for (long long x : a)
        bt.insert(x);

    // Max / Min XOR with a number
    cout << bt.getMaxXor(5) << "\n";
    cout << bt.getMinXor(5) << "\n";

    // Count XOR < K
    cout << bt.countXorLessThan(5, 10) << "\n";

    // Max / Min XOR pair in array
    cout << bt.maxXorPair(a) << "\n";
    cout << bt.minXorPair(a) << "\n";

    // Remove a number
    bt.remove(10);
    cout << bt.getMaxXor(5) << "\n";

    return 0;
}
