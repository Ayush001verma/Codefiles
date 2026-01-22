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
const int N = 10000;
const int MAXN = 300000 + 10;

void fastIO() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
}

struct SegmentTree {
    int n;
    vector<int> st;

    SegmentTree(const vector<int>& a) {
        n = a.size();
        st.resize(4 * n);
        build(a, 0, 0, n - 1);
    }

    void build(const vector<int>& a, int i, int l, int r) {
        if (l == r) {
            st[i] = a[l];
            return;
        }
        int m = (l + r) / 2;
        build(a, 2 * i + 1, l, m);
        build(a, 2 * i + 2, m + 1, r);
        st[i] = max(st[2 * i + 1], st[2 * i + 2]);
    }

    int query(int i, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return -INF;  
        if (ql <= l && r <= qr) return st[i];  
        int m = (l + r) / 2;
        int left = query(2 * i + 1, l, m, ql, qr);
        int right = query(2 * i + 2, m + 1, r, ql, qr);
        return max(left, right);
    }

    int query(int l, int r) {
        return query(0, 0, n - 1, l, r);
    }
};


void Still_Here() {
    int n;
    cin >> n;
    vector<int>a(n);
    for(auto &i : a){
        cin >> i;
    }
    int m;
    cin >> m;
    // power, kill_no
    vector<pii>powers(m);
    for(auto &i : powers){
        cin >> i.first;
    }
    for(auto &i : powers){
        cin >> i.second;
    }
    sort(all(powers));
    vector<int>max_kill(m);
    max_kill[m-1] = powers[m-1].second;
    for(int i = n-2; i >= 0; i--){
        max_kill[i] = max(powers[i].second, max_kill[i+1]);
    }
    int idx = 0, days = 0;
    while (idx < n)
    {
        int lo = idx, hi = n-1, curridx = -1;
        while (lo <= hi)
        {
            int mid = (hi - lo) / 2 + lo;
            int kill_req = (mid - idx + 1);
        }
        
    }
    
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