
////////////////////////////////////////E. Iva & Pav//////////////////////////////
/////////////////////////////////////// codeforces////////////////////////////
#include <bits/stdc++.h>
using namespace std;
#define ll long long

const int MAXN = 200005;

vector<ll> seg_tree(4 * MAXN);

void build(vector<ll>& a, int v, int tl, int tr) {
    if (tl == tr) {
        seg_tree[v] = a[tl];
    } else {
        int tm = (tl + tr) / 2;
        build(a, 2 * v, tl, tm);
        build(a, 2 * v + 1, tm + 1, tr);
        seg_tree[v] = seg_tree[2 * v] & seg_tree[2 * v + 1];
    }
}

ll query(int v, int tl, int tr, int l, int r) {
    if (l > r) return (1LL << 31) - 1;
    if (l == tl && r == tr) {
        return seg_tree[v];
    }
    int tm = (tl + tr) / 2;
    return query(2 * v, tl, tm, l, min(r, tm)) &
           query(2 * v + 1, tm + 1, tr, max(l, tm + 1), r);
}

int find_max_r(int l, int k, int n) {
    int low = l, high = n, res = -1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (query(1, 1, n, l, mid) >= k) {
            res = mid;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return res;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;

        vector<ll> a(n + 1);
        for (int i = 1; i <= n; i++) cin >> a[i];

        build(a, 1, 1, n);

        int q;
        cin >> q;
        while (q--) {
            int l, k;
            cin >> l >> k;

            int res = find_max_r(l, k, n);
            cout << res << " ";
        }
        cout << "\n";
    }

    return 0;
}
