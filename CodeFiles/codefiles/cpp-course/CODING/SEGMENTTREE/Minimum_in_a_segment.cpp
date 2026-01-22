#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef vector<ll> vll;

// Function to build the segment tree
void build(vll &tree, vll &a, ll low, ll high, ll src) {
    if (low == high) {
        tree[src] = a[low];
        return;
    }
    ll mid = (low + high) / 2;
    build(tree, a, low, mid, 2 * src + 1);
    build(tree, a, mid + 1, high, 2 * src + 2);
    tree[src] = min(tree[2 * src + 1], tree[2 * src + 2]);
}

// Function to update a value in the segment tree
void pointupdatetree(vll &tree, ll src, ll low, ll high, ll idx, ll val) {
    if (low == high) {
        tree[src] = val;
        return;
    }
    ll mid = (low + high) / 2;
    if (idx <= mid)
        pointupdatetree(tree, 2 * src + 1, low, mid, idx, val);
    else
        pointupdatetree(tree, 2 * src + 2, mid + 1, high, idx, val);
    tree[src] = min(tree[2 * src + 1], tree[2 * src + 2]);
}

// Function to query the minimum value in the range [l, r]
ll query(vll &tree, ll src, ll low, ll high, ll l, ll r) {
    if (l > high || r < low) return LLONG_MAX; // No overlap
    if (l <= low && high <= r) return tree[src]; // Total overlap
    ll mid = (low + high) / 2;
    ll left = query(tree, 2 * src + 1, low, mid, l, r);
    ll right = query(tree, 2 * src + 2, mid + 1, high, l, r);
    return min(left, right);
}

// Main function to handle input and operations
void solve() {
    ll n, m;
    cin >> n >> m;
    vll v(n);
    for (int i = 0; i < n; i++) cin >> v[i];
    vll tree(4 * n);
    build(tree, v, 0, n - 1, 0);
    while (m--) {
        ll type, x, y;
        cin >> type >> x >> y;
        if (type == 1) {
            pointupdatetree(tree, 0, 0, n - 1, x , y);
        } else {
            cout << query(tree, 0, 0, n - 1, x, y - 1) << endl;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
