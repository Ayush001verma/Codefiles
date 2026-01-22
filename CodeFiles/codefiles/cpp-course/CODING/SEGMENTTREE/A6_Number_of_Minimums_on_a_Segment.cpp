#include <bits/stdc++.h>
using namespace std;
#define int long long

struct SegmentTree {
    int n;
    vector<pair<int,int>> tree;
    
    SegmentTree(int sz) {
        n = sz;
        tree.assign(4 * n, {LLONG_MAX, 0});
    }
    
    void build(vector<int> &a, int node, int start, int end) {
        if (start == end) {
            tree[node] = {a[start], 1};
        } else {
            int mid = (start + end) / 2;
            build(a, 2 * node + 1, start, mid);
            build(a, 2 * node + 2, mid + 1, end);
            tree[node].first = min(tree[2 * node + 1].first, tree[2 * node + 2].first);
            tree[node].second = 0;
            if(tree[2 * node + 1].first == tree[node].first)
                tree[node].second += tree[2 * node + 1].second;
            if(tree[2 * node + 2].first == tree[node].first)
                tree[node].second += tree[2 * node + 2].second;
        }
    }
    
    void update(int node, int start, int end, int idx, int val) {
        if (start == end) {
            tree[node] = {val, 1};
        } else {
            int mid = (start + end) / 2;
            if (idx <= mid)
                update(2 * node + 1, start, mid, idx, val);
            else
                update(2 * node + 2, mid + 1, end, idx, val);
            
            tree[node].first = min(tree[2 * node + 1].first, tree[2 * node + 2].first);
            tree[node].second = 0;
            if(tree[2 * node + 1].first == tree[node].first)
                tree[node].second += tree[2 * node + 1].second;
            if(tree[2 * node + 2].first == tree[node].first)
                tree[node].second += tree[2 * node + 2].second;
        }
    }
    
    pair<int, int> query(int node, int start, int end, int l, int r) {
        if (r < start || end < l) 
            return {LLONG_MAX, 0};
        if (l <= start && end <= r) 
            return tree[node];
        int mid = (start + end) / 2;
        auto left = query(2 * node + 1, start, mid, l, r);
        auto right = query(2 * node + 2, mid + 1, end, l, r);
        
        if (left.first < right.first) 
            return left;
        if (right.first < left.first) 
            return right;
        return {left.first, left.second + right.second};
    }
};

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (int i = 0; i < n; i++) 
        cin >> a[i];
    
    SegmentTree seg(n);
    seg.build(a, 0, 0, n - 1);
    
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int idx, val;
            cin >> idx >> val;
            seg.update(0, 0, n - 1, idx, val);
        } else if (type == 2) {
            int l, r;
            cin >> l >> r;
            pair<int,int> ans = seg.query(0, 0, n - 1, l, r - 1);
            cout << ans.first << " " << ans.second << "\n";
        }
    }
    return 0;
}
