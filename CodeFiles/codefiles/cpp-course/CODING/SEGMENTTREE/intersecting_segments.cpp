#include <bits/stdc++.h>
using namespace std;

class SegmentTree {
public:
    vector<int> tree;
    SegmentTree(int n) { tree.assign(4 * n, 0); }
    
    int query(int node, int l, int r, int start, int end) {
        if (start > r || end < l) return 0;
        if (start >= l && end <= r) return tree[node];
        int mid = (start + end) / 2;
        return query(node * 2, l, r, start, mid) + query(node * 2 + 1, l, r, mid + 1, end);
    }
    
    void update(int node, int idx, int start, int end, int val) {
        if (start > idx || end < idx) return;
        if (start == end) tree[node] = val;
        else {
            int mid = (start + end) / 2;
            update(node * 2, idx, start, mid, val);
            update(node * 2 + 1, idx, mid + 1, end, val);
            tree[node] = tree[node * 2] + tree[node * 2 + 1];
        }
    }
};

class Solver {
public:
    void solve() {
        int n;
        cin >> n;
        vector<int> pos(n + 1, 0), res(n + 1);
        SegmentTree segTree(2 * n);
        
        for (int i = 1; i <= 2 * n; i++) {
            int num;
            cin >> num;
            if (!pos[num]) pos[num] = i;
            else {
                res[num] = i - pos[num] - 1 - 2 * segTree.query(1, pos[num], i, 1, 2 * n);
                segTree.update(1, pos[num], 1, 2 * n, 1);
            }
        }
        for (int i = 1; i <= n; i++) cout << res[i] << " ";
        cout << endl;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Solver().solve();
    return 0;
}