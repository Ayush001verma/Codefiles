#include <bits/stdc++.h>
using namespace std;
#define int long long

struct SegTree {
    int n;
    vector<vector<int>> st;

    SegTree(vector<int>& a) {
        n = a.size();
        st.resize(4 * n);
        build(1, 0, n - 1, a);
    }

    void build(int p, int l, int r, vector<int>& a) {
        if (l == r) {
            st[p] = {a[l]};
            return;
        }
        int m = (l + r) / 2;
        build(p*2, l, m, a);
        build(p*2+1, m+1, r, a);
        st[p].resize(st[p*2].size() + st[p*2+1].size());
        merge(st[p*2].begin(), st[p*2].end(),
              st[p*2+1].begin(), st[p*2+1].end(),
              st[p].begin());
    }

    int query(int p, int l, int r, int ql, int qr, int x) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) {
            auto it = upper_bound(st[p].begin(), st[p].end(), x);
            return st[p].end() - it;
        }
        int m = (l + r) / 2;
        return query(p*2, l, m, ql, qr, x) + query(p*2+1, m+1, r, ql, qr, x);
    }

    int query(int l, int r, int x) {
        return query(1, 0, n-1, l, r, x);
    }
};

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, q; 
    cin >> n >> q;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    SegTree st(a);

    while (q--) {
        int l, r, x;
        cin >> l >> r >> x;
        l--, r--;
        cout << st.query(l, r, x) << "\n";
    }
}
