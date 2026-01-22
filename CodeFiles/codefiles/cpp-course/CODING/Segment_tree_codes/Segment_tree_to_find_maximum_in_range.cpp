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

/* ========================================================================
   ███████ ████████ ██ ██      ██         ██   ██ ███████ ███████ ███████
   ██         ██    ██ ██      ██         ██   ██ ██      ██   ██ ██     
   ███████    ██    ██ ██      ██         ███████ █████   ██████  ███████
        ██    ██    ██ ██      ██         ██   ██ ██      ██   ██ ██     
   ███████    ██    ██ ███████ ███████    ██   ██ ███████ ██   ██ ███████
   ======================================================================= */

const int MOD1 = 998244353;
const int MOD2 = 1000000007;
const int INF = 1e18;
// const int N = 10000;
const int MAXN = 300000 + 10;

void fastIO() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
}

struct ST {
    int n;
    vector<int> a, t;

    ST(vector<int>& v) {
        a = v;
        n = a.size();
        t.assign(4 * n, 0);
        build(0, 0, n - 1);
    }

    void build(int i, int l, int r) {
        if (l == r) {
            t[i] = a[l];
            return;
        }
        int m = (l + r) / 2;
        build(2 * i + 1, l, m);
        build(2 * i + 2, m + 1, r);
        t[i] = max(t[2 * i + 1], t[2 * i + 2]);
    }

   
    int query(int ql, int qr, int x) {
        return find(0, 0, n - 1, ql, qr, x);
    }

    int find(int i, int l, int r, int ql, int qr, int x) {
        if (r < ql || l > qr || t[i] <= x) return -1;
        if (l == r) return l;
        int m = (l + r) / 2;
        int left = find(2 * i + 1, l, m, ql, qr, x);
        if (left != -1) return left;
        return find(2 * i + 2, m + 1, r, ql, qr, x);
    }
};

int count_the_tower(int N, vector<int>A){
    ST seg(A);
    int maxcnt = 0;
    for(int i = 0; i <= N-2; i++){
        int idx = seg.query(i+1, N-1, A[i]);
        if(idx != -1){
            maxcnt = max(maxcnt, idx - i - 1);
        }
    }
    cout << maxcnt << endl;
}

void Still_Here() {
   int n = 5;
    vector<int>v = {2, 1, 3, 4, 1};
    cout << count_the_tower(n, v) << endl;
}

int32_t main() {
    fastIO();
    int t = 1;
    cin >> t;
    while (t--) {
        Still_Here();
    }
    return 0;
}