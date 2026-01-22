#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9 + 5;

/*

BASICALYY , IT GOES TO EVERY ELEMENT POSITION WHOSE strength is less than or equal to p


Identifies which segments (subranges) might have elements satisfying the condition (≤ p).

[[[[Checks each element]]]] in those segments. If an element's value is less than or equal to p, it counts it.

Merges results from smaller segments to answer the query for the larger segment.

To sum up:

The tree traverses the relevant segments.

It only considers elements whose strength (value) is less than or equal to p.

It counts all such valid elements that satisfy the condition.

*/

struct SegmentTree {
    int n;
    vector<int> tree;

    SegmentTree(int _n) {
        n = _n;
        tree.assign(4 * n, INF);
    }

    void update(int v, int tl, int tr, int pos, int val) {
        if (tl == tr) {
            if (val == 0) {
                tree[v] = INF;
            } else {
                tree[v] = val;
            }
            return;
        }
        int tm = (tl + tr) / 2;
        if (pos <= tm)
            update(v * 2, tl, tm, pos, val);
        else
            update(v * 2 + 1, tm + 1, tr, pos, val);
        tree[v] = min(tree[v * 2], tree[v * 2 + 1]);
    }

    int quake(int v, int tl, int tr, int l, int r, int p) {
        if (tr < l || tl > r || tree[v] > p) return 0;
        if (tl == tr) {
            if (tree[v] <= p) {
                tree[v] = INF;
                return 1;
            }
            return 0;
        }
        int tm = (tl + tr) / 2;
        int res = quake(v * 2, tl, tm, l, r, p) + quake(v * 2 + 1, tm + 1, tr, l, r, p);
        tree[v] = min(tree[v * 2], tree[v * 2 + 1]);
        return res;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    SegmentTree st(n);

    for (int i = 0; i < m; ++i) {
        int type;
        cin >> type;
        if (type == 1) {
            int idx, h;
            cin >> idx >> h;
            st.update(1, 0, n - 1, idx, h);
        } else {
            int l, r, p;
            cin >> l >> r >> p;
            r--;
            cout << st.quake(1, 0, n - 1, l, r, p) << '\n';
        }
    }

    return 0;
}
