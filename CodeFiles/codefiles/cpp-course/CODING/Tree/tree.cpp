#include <bits/stdc++.h>
using namespace std;
#define infinity 1e18
#define iint __int128
#define int long long
#define mod1 998244353
#define mod2 1000000007
#define ldd long double
#define ii pair<int, int>
#define sz(r) ((int)r.size())
#define pn cout << "NO" << endl
#define py cout << "YES" << endl
#define out(x) cout << x << endl
#define all(x) x.begin(), x.end()
#define allr(x) x.rbegin(), x.rend()

// initialize
// t.init(n);
// t.addEdge(u, v); --> NO need of t.addEdge(v, u);
// t.dfs();
// NOW U CAN USE ALL FEATURES --> t.dfs() initializes all of them;





// Tree data structure with Binary Lifting
// --------------------------------------
// Preprocessing Time Complexity: O(n log n)
// Query Time Complexity: O(log n)
// Memory Complexity: O(n log n)
//
// Provides the following operations:
// 1) addEdge(u, v)                 -> add an undirected tree edge
// 2) dfs(root)                     -> preprocess depths, parents, tin/tout, subtree sizes
// 3) lca(a, b)                     -> lowest common ancestor of a and b
// 4) goup(x, k)                    -> k-th ancestor of node x
// 5) dist(a, b)                    -> distance between nodes a and b
// 6) isAncestor(u, v)              -> check if u is ancestor of v
// 7) subtreeSize(u)                -> size of subtree rooted at u
// 8) isInSubtree(a, b)             -> check if b lies in subtree of a
// 9) isOnPath(a, b, x)             -> check if x lies on path a → b
// 10) getParent(u)                 -> direct parent of u
// 11) getHeight()                  -> height of the tree
//
struct Tree {

    int n;
    vector<vector<int>> adj;
    vector<vector<int>> lift;
    vector<int> d;
    vector<int> tin, tout;
    vector<int> sub;
    int timer;

    bool initialized = false;
    bool dfsed = false;

    // ---------------------------------------------------
    // Initialize data structures
    // Time: O(n log n)
    // ---------------------------------------------------
    void init(int nn) {
        n = nn;
        adj.assign(n + 1, {});
        lift.assign(n + 1, vector<int>(20, 0));
        d.assign(n + 1, 0);
        tin.assign(n + 1, 0);
        tout.assign(n + 1, 0);
        sub.assign(n + 1, 0);
        initialized = true;
    }

    // ---------------------------------------------------
    // Add undirected edge
    // Time: O(1)
    // ---------------------------------------------------
    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // ---------------------------------------------------
    // Build binary lifting table
    // Time: O(n log n)
    // ---------------------------------------------------
    void build() {
        for (int j = 1; j < 20; j++)
            for (int i = 1; i <= n; i++)
                lift[i][j] = lift[lift[i][j - 1]][j - 1];
    }

    // ---------------------------------------------------
    // DFS preprocessing
    // Time: O(n)
    // ---------------------------------------------------
    void dfs(int u, int parent) {
        tin[u] = ++timer;
        sub[u] = 1;
        for (int v : adj[u]) {
            if (v != parent) {
                d[v] = d[u] + 1;
                lift[v][0] = u;
                dfs(v, u);
                sub[u] += sub[v];
            }
        }
        tout[u] = timer;
    }

    // ---------------------------------------------------
    // Run DFS from root
    // Time: O(n log n)
    // ---------------------------------------------------
    void dfs(int root = 1) {
        timer = 0;
        d[root] = 0;
        dfs(root, -1);
        build();
        dfsed = true;
    }

    // ---------------------------------------------------
    // Lowest Common Ancestor
    // Time: O(log n)
    // ---------------------------------------------------
    int lca(int a, int b) {
        if (d[a] < d[b]) swap(a, b);

        int diff = d[a] - d[b];
        for (int i = 0; i < 20; i++)
            if (diff & (1 << i))
                a = lift[a][i];

        if (a == b) return a;

        for (int i = 19; i >= 0; i--) {
            if (lift[a][i] != lift[b][i]) {
                a = lift[a][i];
                b = lift[b][i];
            }
        }
        return lift[a][0];
    }

    // ---------------------------------------------------
    // k-th ancestor of x
    // Time: O(log n)
    // ---------------------------------------------------
    int goup(int x, int k) {
        for (int i = 0; i < 20; i++)
            if (k & (1 << i))
                x = lift[x][i];
        return x;
    }

    // ---------------------------------------------------
    // Distance between nodes
    // Time: O(log n)
    // ---------------------------------------------------
    int dist(int a, int b) {
        int c = lca(a, b);
        return d[a] + d[b] - 2 * d[c];
    }

    // ---------------------------------------------------
    // Check ancestor
    // Time: O(1)
    // ---------------------------------------------------
    bool isAncestor(int u, int v) {
        return tin[u] <= tin[v] && tout[v] <= tout[u];
    }

    // ---------------------------------------------------
    // Subtree size
    // Time: O(1)
    // ---------------------------------------------------
    int subtreeSize(int u) {
        return sub[u];
    }

    // ---------------------------------------------------
    // Check if b lies in subtree of a
    // Time: O(1)
    // ---------------------------------------------------
    bool isInSubtree(int a, int b) {
        return tin[a] <= tin[b] && tout[b] <= tout[a];
    }

    // ---------------------------------------------------
    // Check if x lies on path a → b
    // Uses distance property
    // Time: O(log n)
    // ---------------------------------------------------
    bool isOnPath(int a, int b, int x) {
        return dist(a, x) + dist(x, b) == dist(a, b);
    }

    // ---------------------------------------------------
    // Get direct parent of node u
    // Time: O(1)
    // ---------------------------------------------------
    int getParent(int u) {
        return lift[u][0];
    }

    // ---------------------------------------------------
    // Get height of the tree (max depth)
    // Time: O(n)
    // ---------------------------------------------------
    int getHeight() {
        int h = 0;
        for (int i = 1; i <= n; i++)
            h = max(h, d[i]);
        return h;
    }

    // of node
    int getDepth(int u){
        return d[u];
    }
};


void NeverEnf() {
    
}

int32_t main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--) {
        NeverEnf();
    }
    return 0;
}