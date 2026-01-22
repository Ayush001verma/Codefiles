#include <bits/stdc++.h>
using namespace std;

class disjoint_set {
    vector<int> parent, rank, size;
public:
    // Constructor to initialize DSU
    disjoint_set(int n) {
        parent.resize(n + 1);
        rank.assign(n + 1, 0);
        size.assign(n + 1, 1);
        for (int i = 0; i <= n; i++) parent[i] = i;
    }

    // Find function with path compression
    int find_ultimate_parent(int node) {
        return (node == parent[node]) ? node : (parent[node] = find_ultimate_parent(parent[node]));
    }

    // Union by rank
    void union_by_rank(int u, int v) {
        int up_u = find_ultimate_parent(u);
        int up_v = find_ultimate_parent(v);
        if (up_u == up_v) return;
        if (rank[up_u] < rank[up_v]) {
            parent[up_u] = up_v;
        } else if (rank[up_u] > rank[up_v]) {
            parent[up_v] = up_u;
        } else {
            parent[up_v] = up_u;
            rank[up_u]++;
        }
    }

    // Union by size
    void union_by_size(int u, int v) {
        int up_u = find_ultimate_parent(u);
        int up_v = find_ultimate_parent(v);
        if (up_u == up_v) return;
        if (size[up_u] < size[up_v]) {
            parent[up_u] = up_v;
            size[up_v] += size[up_u];
        } else {
            parent[up_v] = up_u;
            size[up_u] += size[up_v];
        }
    }

    // Get size of the component
    int get_size(int node) {
        return size[find_ultimate_parent(node)];
    }
};

void solve() {
    int n, m;
    cin >> n >> m;
    disjoint_set ds(n);
    for (int i = 0; i < m; i++) {
        int group_size; cin >> group_size;
        int first = -1;
        for (int j = 0; j < group_size; j++) {
            int x; cin >> x;
            if (first == -1) first = x;
            else ds.union_by_size(first, x);
        }
    }
    for (int i = 1; i <= n; i++) {
        cout << ds.get_size(i) << " ";
    }
    cout << "\n";
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    // cin >> t;
    while (t--) solve();
    return 0;
}