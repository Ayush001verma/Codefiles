#include <bits/stdc++.h>
using namespace std;
#define int long long

struct SegmentTree {
    int n;
    vector<int> tree, arr;

    SegmentTree(const vector<int>& input) {
        arr = input;
        n = arr.size();
        tree.assign(4 * n, 0);
        build(0, 0, n - 1);
    }

    void build(int node, int start, int end) {
        if (start == end) {
            tree[node] = arr[start];
        } else {
            int mid = (start + end) >> 1;
            int left = 2 * node + 1, right = 2 * node + 2;
            build(left, start, mid);
            build(right, mid + 1, end);
            tree[node] = tree[left] + tree[right];
        }
    }

    void update(int idx, int val) {
        update(0, 0, n - 1, idx, val);
    }

    void update(int node, int start, int end, int idx, int val) {
        if (start == end) {
            arr[idx] = val;
            tree[node] = val;
        } else {
            int mid = (start + end) >> 1;
            int left = 2 * node + 1, right = 2 * node + 2;
            if (idx <= mid) update(left, start, mid, idx, val);
            else update(right, mid + 1, end, idx, val);
            tree[node] = tree[left] + tree[right];
        }
    }

    int query(int L, int R) {
        return query(0, 0, n - 1, L, R);
    }

    int query(int node, int start, int end, int L, int R) {
        if (R < start || end < L) return 0;
        if (L <= start && end <= R) return tree[node];
        int mid = (start + end) >> 1;
        int left = 2 * node + 1, right = 2 * node + 2;
        int q1 = query(left, start, mid, L, R);
        int q2 = query(right, mid + 1, end, L, R);
        return q1 + q2;
    }
};

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<int> data = {1, 3, 5, 7, 9, 11};
    SegmentTree st(data);

    cout << st.query(1, 3) << "\n";  // 3+5+7 = 15
    st.update(1, 10);                // arr[1] = 10
    cout << st.query(1, 3) << "\n";  // 10+5+7 = 22

    return 0;
}
