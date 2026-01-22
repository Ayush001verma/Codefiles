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

/*
    BRUTE FORCE --> IDEA TRY EVERY X BETWEEN [1, 2K];

    for(int x = 1; x <= 2*k; x++){
        int count = 0;
        for(int j = 0; j <= middle; j++){
            int mx = max(v[j], v[n - 1 - j]), mn = min(v[j], v[n - 1 - j]);
            if(mx + mn == x) continue;
            else if(mx + mn > x){
                if(1 + mn <= x) count += 1;
                else count += 2;
            }
            else{
                if(mx + k >= x) count += 1;
                else count += 2;
            }
        }
        cout << x << " " << count << endl;
    }
    
    //////////////////////////////////////////////////////////////////////////////
    OPTIMISATION --> 2ND LOOP OPTIMISE --> SEGMENT TREE WITH SORTED VECTOR AS NODES

    
    minimum and maximum value --> by changing only 1 of them ====> (min + 1) and (max + k)

    sorted arr --> [sum < x .........., sum = x.........., sum > x...........]
    
    int mx = max(v[j], v[n - 1 - j]), mn = min(v[j], v[n - 1 - j]);

    if(mx + mn == x) continue;
    else if(mx + mn > x){
        if(1 + mn <= x) count += 1; -----> we need count for this by segment tree
        else count += 2;
    }
    else{
        if(mx + k >= x) count += 1; -----> we need count for this by segment tree
        else count += 2;
    }
*/

struct SegmentTree {
    int n;
    vector<vector<int>> tree;

    SegmentTree(const vector<int>& a) {
        n = a.size();
        tree.resize(4 * n);
        build(a, 0, 0, n - 1);
    }

    void build(const vector<int>& a, int idx, int l, int r) {
        if (l == r) {
            tree[idx] = { a[l] };
        } else {
            int mid = (l + r) / 2;
            build(a, idx * 2 + 1, l, mid);
            build(a, idx * 2 + 2, mid + 1, r);
            auto &L = tree[idx * 2 + 1], &R = tree[idx * 2 + 2];
            tree[idx].resize(L.size() + R.size());
            merge(L.begin(), L.end(), R.begin(), R.end(), tree[idx].begin());
        }
    }

    int query_greater_and_equal(int idx, int l, int r, int ql, int qr, int x) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) {
            auto &v = tree[idx];
            return v.end() - lower_bound(v.begin(), v.end(), x);
        }
        int mid = (l + r) / 2;
        return query_greater_and_equal(idx * 2 + 1, l, mid, ql, qr, x)
             + query_greater_and_equal(idx * 2 + 2, mid + 1, r, ql, qr, x);
    }

    int query_lesser_and_equal(int idx, int l, int r, int ql, int qr, int x) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) {
            auto &v = tree[idx];
            return upper_bound(v.begin(), v.end(), x) - v.begin();
        }
        int mid = (l + r) / 2;
        return query_lesser_and_equal(idx * 2 + 1, l, mid, ql, qr, x)
             + query_lesser_and_equal(idx * 2 + 2, mid + 1, r, ql, qr, x);
    }

    int query_greater_and_equal(int ql, int qr, int x) {
        if (ql > qr || ql < 0 || qr >= n) return 0;
        return query_greater_and_equal(0, 0, n - 1, ql, qr, x);
    }

    int query_lesser_and_equal(int ql, int qr, int x) {
        if (ql > qr || ql < 0 || qr >= n) return 0;
        return query_lesser_and_equal(0, 0, n - 1, ql, qr, x);
    }
};

void Still_Here() {
    int n, k;
    cin >> n >> k;
    vector<int> v(n);
    for (auto &i : v) {
        cin >> i;
    }

    int sz = n / 2;
    vector<vector<int>> arr(sz, vector<int>(3));
    for (int i = 0; i < sz; i++) {
        arr[i][0] = v[i] + v[n - 1 - i];
        arr[i][1] = min(v[i], v[n - 1 - i]) + 1;
        arr[i][2] = max(v[i], v[n - 1 - i]) + k;
    }
    sort(all(arr));

    vector<int> s_arr(sz), low(sz), high(sz);
    for (int i = 0; i < sz; ++i) {
        s_arr[i] = arr[i][0];
        low[i] = arr[i][1];
        high[i] = arr[i][2];
    }

    SegmentTree segmn(low), segmx(high);    

    int minans = INF;
    for (int x = 2; x <= 2 * k; x++) {
        int count = 0;
        int lb = lower_bound(all(s_arr), x) - s_arr.begin();
        int ub = upper_bound(all(s_arr), x) - s_arr.begin();
        if(lb - 1 >= 0){
            int cnt_total = lb;
            int cnt = segmx.query_greater_and_equal(0, lb - 1, x);
            int cnt_left = cnt_total - cnt;
            count += cnt * 1 + cnt_left * 2;
        }
        if(ub < sz){
            int cnt_total = sz - ub;
            int cnt = segmn.query_lesser_and_equal(ub, sz - 1, x);
            int cnt_left = cnt_total - cnt;
            count += cnt * 1 + cnt_left * 2;
        }
        minans = min(minans, count);
    }
    cout << minans << endl;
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