#include <bits/stdc++.h>
using namespace std;

struct SegmentTree {
    int n;
    vector<int> st;

    SegmentTree(const vector<int>& a) {
        n = a.size();
        st.assign(4 * n, INT_MIN);
    }

    int query(int i, int j) {
        if(i > j) return INT32_MIN;
        return query(0, 0, n - 1, i, j);
    }

    int query(int scrIdx, int l, int r, int i, int j) {
        if (j < l || r < i) return INT32_MIN;
        if (i <= l && r <= j) return st[scrIdx];
        int m = (l + r) / 2;
        return max(query(2 * scrIdx + 1, l, m, i, j), query(2 * scrIdx + 2, m + 1, r, i, j));
    }

    void update(int idx, int val) {
        update(0, 0, n - 1, idx, val);
    }

    void update(int scrIdx, int l, int r, int idx, int val) {
        if (l == r) {
            st[scrIdx] = val;
            return;
        }
        int m = (l + r) / 2;
        if (idx <= m) update(2 * scrIdx + 1, l, m, idx, val);
        else update(2 * scrIdx + 2, m + 1, r, idx, val);
        st[scrIdx] = max(st[2 * scrIdx + 1], st[2 * scrIdx + 2]);
    }
};

int main() {
    vector<int> a = {5, 2, 8, 6, 3, 9, 1};
    SegmentTree st(a);

    cout << st.query(1, 5) << "\n";  // Output: 9
    st.update(2, 10);
    cout << st.query(1, 5) << "\n";  // Output: 10

    return 0;
}
