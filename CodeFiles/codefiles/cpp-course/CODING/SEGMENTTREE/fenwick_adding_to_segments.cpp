#include <bits/stdc++.h>
using namespace std;

class FenwickTree {
public:
    vector<long long> tree;
    int n;

    FenwickTree(int size) {
        n = size;
        tree.resize(n + 1, 0);  // 1-based indexing
    }

    void update(int idx, long long delta) {
        while (idx <= n) {
            tree[idx] += delta;
            idx += idx & -idx;
        }
    }

    long long query(int idx) {
        long long res = 0;
        while (idx > 0) {
            res += tree[idx];
            idx -= idx & -idx;
        }
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    FenwickTree ft(n + 1);  // To handle indices up to n (original array's size is n)

    while (m--) {
        int t;
        cin >> t;
        if (t == 1) {
            int l, r;
            long long v;
            cin >> l >> r >> v;
            ft.update(l + 1, v);   // Convert to 1-based index
            ft.update(r + 1, -v);
        } else {
            int i;
            cin >> i;
            cout << ft.query(i + 1) << '\n';  // Sum up to i+1 in 1-based index
        }
    }

    return 0;
}
