#include <bits/stdc++.h>
using namespace std;
#define int long long
using ldd = long double;
typedef pair<int, int> ii;
#define all(x) x.begin(), x.end()
#define allr(x) x.rbegin(), x.rend()
#define py cout << "YES" << endl
#define pn cout << "NO" << endl
#define pm cout << "-1\n"
#define p1 cout << "1\n"
#define po cout << "0\n"

#ifndef ONLINE_JUDGE
#define debug(x) cerr << #x << " "; _print(x); cerr << endl;
#else
#define debug(x)
#endif

template <class T> void _print(T t) { cerr << t; }
template <class T, class V> void _print(pair<T, V> p) { cerr << "{"; _print(p.first); cerr << ","; _print(p.second); cerr << "}"; }
template <class T> void _print(vector<T> v) { cerr << "[ "; for (T i : v) { _print(i); cerr << " "; } cerr << "]"; }
template <class T> void _print(set<T> v) { cerr << "[ "; for (T i : v) { _print(i); cerr << " "; } cerr << "]"; }
template <class T> void _print(multiset<T> v) { cerr << "[ "; for (T i : v) { _print(i); cerr << " "; } cerr << "]"; }
template <class T, class V> void _print(map<T, V> v) { cerr << "[ "; for (auto i : v) { _print(i); cerr << " "; } cerr << "]"; }

/*==========================================================================
   ███████ ████████ ██ ██      ██         ██   ██ ███████ ███████ ███████
   ██         ██    ██ ██      ██         ██   ██ ██      ██   ██ ██     
   ███████    ██    ██ ██      ██         ███████ ███████ ██████  ███████
        ██    ██    ██ ██      ██         ██   ██ ██      ██   ██ ██     
   ███████    ██    ██ ███████ ███████    ██   ██ ███████ ██   ██ ███████
===========================================================================*/

const int MOD1 = 998244353;
const int MOD2 = 1000000007;
const int INF = 1e18;
const int N = 10000;
const int MAXN = 300000 + 10;

void fastIO() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
}

class MergeSortTree {
public:
    int n;
    vector<vector<int>> tree;

    MergeSortTree(const vector<int> &arr) {
        n = arr.size();
        tree.resize(4 * n);
        build(1, 0, n - 1, arr);
    }

    void build(int node, int left, int right, const vector<int> &arr) {
        if (left == right) {
            tree[node] = { arr[left] };
            return;
        }

        int mid = (left + right) / 2;
        build(node * 2, left, mid, arr);
        build(node * 2 + 1, mid + 1, right, arr);

        tree[node].resize(tree[node * 2].size() + tree[node * 2 + 1].size());
        merge(tree[node * 2].begin(), tree[node * 2].end(),
              tree[node * 2 + 1].begin(), tree[node * 2 + 1].end(),
              tree[node].begin());
    }

    int query(int node, int left, int right, int ql, int qr, int x) {
        if (right < ql || left > qr)
            return 0;

        if (ql <= left && right <= qr) {
            auto it = lower_bound(tree[node].begin(), tree[node].end(), x);
            return tree[node].end() - it;
        }

        int mid = (left + right) / 2;
        return query(node * 2, left, mid, ql, qr, x) +
               query(node * 2 + 1, mid + 1, right, ql, qr, x);
    }

    int query(int l, int r, int x) {
        if(l > r) return 0;
        return query(1, 0, n - 1, l, r, x);
    }
};

void Still_Here() {
    int n;
    cin >> n;
    vector<int>a(n);
    for(auto &i : a){
        cin >> i; 
        if(i > n) i = n;
        i--;
    }

    MergeSortTree mst(a);

    int count = 0;
    for(int i = 0; i < n; i++){
        count += mst.query(0, a[i], i);
        if(a[i] >= i) count--;
    }
    cout << count / 2 << endl;
}

int32_t main() {
    fastIO();
    int t = 1;
    // cin >> t;
    while (t--) {
        Still_Here();
    }
    return 0;
}