#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vll vector<ll>

// Segment Tree and Lazy Propagation Arrays
vll segTree, lazy;

/*
    Function to build the segment tree from the given array.
    low, high  -> Represents the range of the segment.
    nodeIdx    -> Current index in the segment tree.
*/
void constructTree(vll &arr, ll low, ll high, ll nodeIdx) {
    if (low == high) {  
        segTree[nodeIdx] = arr[low];  // If it’s a leaf node, store array value.
        return;
    }
    ll mid = (low + high) / 2;
    
    // Recursively build the left child (2 * nodeIdx + 1) and right child (2 * nodeIdx + 2).
    constructTree(arr, low, mid, 2 * nodeIdx + 1);    
    constructTree(arr, mid + 1, high, 2 * nodeIdx + 2);
    
    // Store the sum of left and right child in current node.
    segTree[nodeIdx] = segTree[2 * nodeIdx + 1] + segTree[2 * nodeIdx + 2]; 
}

/*
    Function to propagate pending updates from lazy tree.
    This ensures all previous updates are applied before any new query/update.
*/
void lazypropagate(ll low, ll high, ll nodeIdx) {
    if (lazy[nodeIdx] != 0) { 
        segTree[nodeIdx] += (high - low + 1) * lazy[nodeIdx]; // Apply pending update.

        if (low != high) { // If not a leaf node, pass lazy value to children.
            lazy[2 * nodeIdx + 1] += lazy[nodeIdx];
            lazy[2 * nodeIdx + 2] += lazy[nodeIdx];
        }
        lazy[nodeIdx] = 0; // Clear lazy value after propagation.
    }
}

/*
    Function to update a range [l, r] by adding 'val'.
    low, high -> Current range of node in the segment tree.
    l, r      -> Query range to be updated (converted to 0-based index).
    nodeIdx   -> Index of current node in segment tree.
*/
void updateRange(ll low, ll high, ll l, ll r, ll nodeIdx, ll val) {
    lazypropagate(low, high, nodeIdx); // Apply any previous pending updates.

    if (low > r || high < l) return; // No overlap, return.

    if (low >= l && high <= r) { // Total overlap.
        lazy[nodeIdx] += val;  // Mark lazy update.
        lazypropagate(low, high, nodeIdx); // Apply lazy update immediately.
        return;
    }

    // Partial Overlap
    ll mid = (low + high) / 2;
    updateRange(low, mid, l, r, 2 * nodeIdx + 1, val);
    updateRange(mid + 1, high, l, r, 2 * nodeIdx + 2, val);

    // Update current node after updating children.
    segTree[nodeIdx] = segTree[2 * nodeIdx + 1] + segTree[2 * nodeIdx + 2]; 
}

/*
    Function to query the sum in range [l, r].
    low, high -> Current range of node in segment tree.
    l, r      -> Query range for sum (converted to 0-based index).
    nodeIdx   -> Index of current node in segment tree.
*/
ll query(ll low, ll high, ll l, ll r, ll nodeIdx) {
    lazypropagate(low, high, nodeIdx); // Apply any pending updates.

    if (low > r || high < l) return 0; // No overlap.

    if (low >= l && high <= r) return segTree[nodeIdx]; // Total overlap.

    // Partial Overlap
    ll mid = (low + high) / 2;
    return query(low, mid, l, r, 2 * nodeIdx + 1) + query(mid + 1, high, l, r, 2 * nodeIdx + 2);
}

// Main function to handle input and operations.
void solve() {
    ll n, m;
    cin >> n >> m;
    vll arr(n);
    for (ll i = 0; i < n; i++) cin >> arr[i];

    // Initialize segment tree and lazy tree.
    segTree.assign(4 * n, 0);
    lazy.assign(4 * n, 0);

    constructTree(arr, 0, n - 1, 0); // Build segment tree.

    while (m--) {
        ll type, x, y, val;
        cin >> type;
        if (type == 1) { // Update range.
            cin >> x >> y >> val;
            updateRange(0, n - 1, x - 1, y - 1, 0, val); // Convert 1-based index to 0-based.
        } else { // Query sum range.
            cin >> x >> y;
            cout << query(0, n - 1, x - 1, y - 1, 0) << endl; // Convert 1-based index to 0-based.
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
