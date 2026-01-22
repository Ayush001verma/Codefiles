#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef vector<ll> vll;

// Function to build the segment tree
void build(vector<pair<ll,ll>>& tree, vll &a, ll st, ll en, ll idx) {
    if (st == en) {
        tree[idx].first = a[st];
        tree[idx].second = 1;
        return;
    }
    ll mid = (st + en) / 2;
    build(tree, a, st, mid, 2 * idx + 1);
    build(tree, a, mid + 1, en, 2 * idx + 2);
    ll mini = min(tree[2 * idx + 1].first, tree[2 * idx + 2].first);
    tree[idx].first = mini;
    tree[idx].second = 0;
    if (tree[2 * idx + 1].first == mini) tree[idx].second += tree[2 * idx + 1].second;
    if (tree[2 * idx + 2].first == mini) tree[idx].second += tree[2 * idx + 2].second;
}

// Function to update a value in the segment tree
void pointupdatetree(vector<pair<ll,ll>>& tree, ll src, ll low, ll high, ll idx, ll val) {
    if (low == high) {
        tree[src].first = val;
        tree[src].second = 1;
        return;
    }
    ll mid = (low + high) / 2;
    if (idx <= mid)
        pointupdatetree(tree, 2 * src + 1, low, mid, idx, val);
    else
        pointupdatetree(tree, 2 * src + 2, mid + 1, high, idx, val);

    ll mini = min(tree[2 * src + 1].first, tree[2 * src + 2].first);
    tree[src].first = mini;
    tree[src].second = 0;
    if (tree[2 * src + 1].first == mini) tree[src].second += tree[2 * src + 1].second;
    if (tree[2 * src + 2].first == mini) tree[src].second += tree[2 * src + 2].second;
}

// Function to query the minimum value and count of the minimum in the range [l, r]
pair<ll, ll> query(vector<pair<ll,ll>>& tree, ll src, ll low, ll high, ll l, ll r) {
    if (l > high || r < low) return {LLONG_MAX, 0}; // No overlap
    if (l <= low && high <= r) return tree[src]; // Total overlap
    ll mid = (low + high) / 2;
    pair<ll, ll> left = query(tree, 2 * src + 1, low, mid, l, r);
    pair<ll, ll> right = query(tree, 2 * src + 2, mid + 1, high, l, r);
    if (left.first < right.first) {
        return left;
    } else if (left.first > right.first) {
        return right;
    } else {
        return {left.first, left.second + right.second}; // If equal, sum the counts
    }
}

// Main function to handle input and operations
void solve() {
    ll n, m;
    cin >> n >> m;
    vll v(n);
    for (int i = 0; i < n; i++) cin >> v[i];
    vector<pair<ll, ll>> tree(4 * n);
    build(tree, v, 0, n - 1, 0);
    while (m--) {
        ll type, x, y;
        cin >> type >> x >> y;
        if (type == 1) {
            pointupdatetree(tree, 0, 0, n - 1, x, y);
        } else {
            pair<ll, ll> ans = query(tree, 0, 0, n - 1, x, y - 1);
            cout << ans.first << " " << ans.second << endl;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
