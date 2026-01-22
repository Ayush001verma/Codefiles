#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef vector<pair<ll, ll>> vpll;
typedef vector<ll> vll; // Corrected: vector<ll,ll> to vector<ll>

// Function to build the segment tree
void build(vpll &tree, vll &a, ll st, ll en, ll idx) {
    if (st == en) {
        tree[idx] = {a[st], st}; // Store the value and its index
        return;
    }
    ll mid = (st + en) / 2;
    build(tree, a, st, mid, 2 * idx + 1);
    build(tree, a, mid + 1, en, 2 * idx + 2);
    tree[idx] = max(tree[2 * idx + 1], tree[2 * idx + 2]); // Max by value
}

// Function to update a value in the segment tree
void pointupdatetree(vpll &tree, ll src, ll low, ll high, ll idx, ll val) {
    if (low == high) {
        tree[src] = {val, low}; // Update value and its index
        return;
    }
    ll mid = (low + high) / 2;
    if (idx <= mid)
        pointupdatetree(tree, 2 * src + 1, low, mid, idx, val);
    else
        pointupdatetree(tree, 2 * src + 2, mid + 1, high, idx, val);
    tree[src] = max(tree[2 * src + 1], tree[2 * src + 2]); // Max by value
}

// Function to query the minimum index j such that j >= l and a[j] >= x
void query(vpll &tree, ll src, ll low, ll high, ll l, ll x, ll &ans) {
    if (tree[src].first < x || high < l) return; // No valid index in this segment
    if (low == high) {
        if (low >= l) ans = low; // Check if it satisfies the condition
        return;
    }
    ll mid = (low + high) / 2;
    if (tree[2 * src + 1].first >= x) { // Corrected: Removed invalid second condition in if clause
        query(tree, 2 * src + 1, low, mid, l, x, ans); // Explore the left subtree
    } 
    if (ans == -1) { // Ensure exploration of the right subtree only if answer isn't found
        query(tree, 2 * src + 2, mid + 1, high, l, x, ans); // Explore the right subtree
    }
}

// Main function to handle input and operations
void solve() {
    ll n, m;
    cin >> n >> m;
    vll v(n);
    for (ll i = 0; i < n; i++)
        cin >> v[i];
    vpll tree(4 * n); // Segment tree stores pairs {value, index}
    build(tree, v, 0, n - 1, 0);
    while (m--) {
        ll type;
        cin >> type;
        if (type == 1) {
            ll x, y;
            cin >> x >> y;
            pointupdatetree(tree, 0, 0, n - 1, x, y);
        } else {
            ll x, l;
            cin >> x >> l;
            ll ans = -1;
            query(tree, 0, 0, n - 1, l, x, ans);
            cout << ans << endl;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
