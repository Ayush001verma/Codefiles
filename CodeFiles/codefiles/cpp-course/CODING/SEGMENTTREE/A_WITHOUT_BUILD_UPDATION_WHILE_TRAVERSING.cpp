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
   ███████ ████████ ██ ██      ██         ██   ██ ███████ ███████ ███████
   ██         ██    ██ ██      ██         ██   ██ ██      ██   ██ ██     
   ███████    ██    ██ ██      ██         ███████ █████   ██████  ███████
        ██    ██    ██ ██      ██         ██   ██ ██      ██   ██ ██     
   ███████    ██    ██ ███████ ███████    ██   ██ ███████ ██   ██ ███████
   ======================================================================= */

const int MOD1 = 998244353;
const int MOD2 = 1000000007;
const int INF = 1e18;
const int N = 200100;
vector<int> tree(4 * N, 0);

void fastIO() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
}

void update(int v, int l, int r, int idx) {
    if (l == r) {
        tree[v]++;
    } else {
        int m = (l + r) / 2;
        if (idx <= m)
            update(2 * v, l, m, idx);
        else
            update(2 * v + 1, m + 1, r, idx);
        tree[v] = tree[2 * v] + tree[2 * v + 1];
    }
}

int query(int v, int l, int r, int ql, int qr) {
    if (qr < l || r < ql)
        return 0;
    if (ql <= l && r <= qr)
        return tree[v];
    int m = (l + r) / 2;
    return query(2 * v, l, m, ql, qr) + query(2 * v + 1, m + 1, r, ql, qr);
}

void reset_tree() {
    fill(tree.begin(), tree.end(), 0);
}

void Still_Here() {
    int n; cin >> n;
    vector<int> v(n);
    for (auto &i : v) {
        cin >> i;
    }
    int count = 0;
    for (int i = 0; i < n; i++) {
        count += query(1, 1, N - 1, v[i], N - 1);
        update(1, 1, N - 1, v[i]);
    }
    cout << count << endl;
    reset_tree(); 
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
