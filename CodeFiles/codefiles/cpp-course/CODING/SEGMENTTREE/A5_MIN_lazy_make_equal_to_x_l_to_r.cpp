#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vll vector<ll>

vll segTree, lazy;
vector<bool> isPending; // To track pending updates

/*
    Function to build the segment tree for range minimum query (RMQ).
    It stores the minimum element in the given range.
*/
void constructTree(vll &arr, ll low, ll high, ll nodeIdx) {
    if (low == high) {  
        segTree[nodeIdx] = arr[low];  // Leaf node stores the array value.
        return;
    }
    ll mid = (low + high) / 2;
    constructTree(arr, low, mid, 2 * nodeIdx + 1);
    constructTree(arr, mid + 1, high, 2 * nodeIdx + 2);

    // Store the minimum of left and right child
    segTree[nodeIdx] = min(segTree[2 * nodeIdx + 1], segTree[2 * nodeIdx + 2]);
}

/*
    Function to propagate pending lazy updates before any operation.
*/
void lazypropagate(ll low, ll high, ll nodeIdx) {
    if (isPending[nodeIdx]) {  // Apply pending update
        segTree[nodeIdx] = lazy[nodeIdx];  // Set entire range to lazy[nodeIdx]

        if (low != high) { // If not a leaf node, mark children for update
            lazy[2 * nodeIdx + 1] = lazy[nodeIdx];
            lazy[2 * nodeIdx + 2] = lazy[nodeIdx];
            isPending[2 * nodeIdx + 1] = true;
            isPending[2 * nodeIdx + 2] = true;
        }

        isPending[nodeIdx] = false; // Clear lazy value after propagation
    }
}

/*
    Function to update a range [l, r] by setting all elements to 'val'.
*/
void updateRange(ll low, ll high, ll l, ll r, ll nodeIdx, ll val) {
    lazypropagate(low, high, nodeIdx); // Apply pending updates.

    if (low > r || high < l) return; // No overlap

    if (low >= l && high <= r) { // Total overlap
        lazy[nodeIdx] = val;
        isPending[nodeIdx] = true;
        lazypropagate(low, high, nodeIdx);
        return;
    }

    ll mid = (low + high) / 2;
    updateRange(low, mid, l, r, 2 * nodeIdx + 1, val);
    updateRange(mid + 1, high, l, r, 2 * nodeIdx + 2, val);

    // Update current node with the minimum of its children.
    segTree[nodeIdx] = min(segTree[2 * nodeIdx + 1], segTree[2 * nodeIdx + 2]);
}

/*
    Function to query the minimum in range [l, r].
*/
ll queryMin(ll low, ll high, ll l, ll r, ll nodeIdx) {
    lazypropagate(low, high, nodeIdx); // Apply pending updates.

    if (low > r || high < l) return LLONG_MAX; // No overlap.

    if (low >= l && high <= r) return segTree[nodeIdx]; // Total overlap.

    ll mid = (low + high) / 2;
    return min(queryMin(low, mid, l, r, 2 * nodeIdx + 1), queryMin(mid + 1, high, l, r, 2 * nodeIdx + 2));
}

// Main function to handle input and operations.
void solve() {
    ll n, m;
    cin >> n >> m;
    vll arr(n);
    for (ll i = 0; i < n; i++) cin >> arr[i];

    // Initialize segment tree and lazy tree.
    segTree.assign(4 * n, LLONG_MAX);
    lazy.assign(4 * n, 0);
    isPending.assign(4 * n, false);

    constructTree(arr, 0, n - 1, 0); // Build segment tree.

    while (m--) {
        ll type, x, y, val;
        cin >> type;
        if (type == 1) { // Update range (set all elements to val)
            cin >> x >> y >> val;
            updateRange(0, n - 1, x - 1, y - 1, 0, val);
        } else { // Query minimum in range
            cin >> x >> y;
            cout << queryMin(0, n - 1, x - 1, y - 1, 0) << endl;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
