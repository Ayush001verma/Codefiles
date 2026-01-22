#include <bits/stdc++.h>

using namespace std;
#define int long long
using ldd = long double;
typedef pair<int, int> pii;
#define all(x) x.begin(), x.end()
#define allr(x) x.rbegin(), x.rend()
#define py cout << "YES" << endl
#define pn cout << "NO" << endl
#define pm cout << "-1\n"
#define po cout << "0\n"

/* ========================================================================
   ??????? ???????? ?? ??      ??         ??   ?? ??????? ??????? ???????
   ??         ??    ?? ??      ??         ??   ?? ??      ??   ?? ??
   ???????    ??    ?? ??      ??         ??????? ?????   ??????  ???????
        ??    ??    ?? ??      ??         ??   ?? ??      ??   ?? ??
   ???????    ??    ?? ??????? ???????    ??   ?? ??????? ??   ?? ???????
   ======================================================================= */

const int MOD1 = 998244353;
const int MOD2 = 1000000007;
const int INF = 1e18;
const int N = 300000;
const int MAXN = 300000 + 10;

void fastIO()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
}

struct TrieNode {
    TrieNode* child[2];
    TrieNode() {
        child[0] = child[1] = nullptr;
    }
};

class Trie {
    TrieNode* root;
public:
    Trie() {
        root = new TrieNode();
    }

    void insert(int x) {
        TrieNode* node = root;
        for (int i = 7; i >= 0; --i) { // Only 8 bits
            int bit = (x >> i) & 1;
            if (!node->child[bit]) {
                node->child[bit] = new TrieNode();
            }
            node = node->child[bit];
        }
    }

    int getMaxXor(int x) {
        TrieNode* node = root;
        int res = 0;
        for (int i = 7; i >= 0; --i) { // Only 8 bits
            int bit = (x >> i) & 1;
            if (node->child[1 - bit]) {
                res |= (1LL << i);
                node = node->child[1 - bit];
            } else {
                node = node->child[bit];
            }
        }
        return res;
    }
};

void Still_Here() {
    int n;
    cin >> n;
    vector<int> v(n);
    for (auto &i : v) cin >> i;

    Trie trie;
    trie.insert(0); 
    int prefixXor = 0, maxXor = 0;
    for (int i = 0; i < n; ++i) {
        prefixXor ^= v[i];
        maxXor = max(maxXor, trie.getMaxXor(prefixXor));
        trie.insert(prefixXor);
    }
    cout << maxXor << endl;
}

int32_t main()
{
    fastIO();
    int t = 1;
    cin >> t;
    while (t--)
    {
        Still_Here();
    }
    return 0;
}