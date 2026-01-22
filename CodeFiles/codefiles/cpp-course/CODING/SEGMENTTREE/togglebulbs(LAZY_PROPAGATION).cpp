#include <iostream>
#include <vector>
using namespace std;

// Segment Tree class to handle range updates and queries
class SegmentTree {
    vector<long long> tree, lazy; // Tree and lazy propagation arrays
    int n;

    // Lazy propagation function to apply pending updates
    void propagate(int node, int start, int end) {
        if (lazy[node] % 2 != 0) { // Flip the segment only if the lazy value is odd
            tree[node] = (end - start + 1) - tree[node]; // Flip the segment
            if (start != end) { // If not a leaf node, propagate lazy updates to children
                lazy[2 * node + 1] += lazy[node];
                lazy[2 * node + 2] += lazy[node];
            }
        }
        lazy[node] = 0; // Reset lazy value for the current node
    }

    // Function to update a range [l, r]
    void updateRange(int node, int start, int end, int l, int r) {
        propagate(node, start, end); // Ensure pending updates are applied first
        if (start > r || end < l) return; // No overlap case

        if (start >= l && end <= r) { // Complete overlap case
            lazy[node] += 1; // Mark the node for flipping
            propagate(node, start, end); // Apply the flipping
            return;
        }

        // Partial overlap case
        int mid = (start + end) / 2;
        updateRange(2 * node + 1, start, mid, l, r); // Update left child
        updateRange(2 * node + 2, mid + 1, end, l, r); // Update right child

        // Update current node based on children's values
        tree[node] = tree[2 * node + 1] + tree[2 * node + 2];
    }

    // Function to query the sum in a range [l, r]
    long long queryRange(int node, int start, int end, int l, int r) {
        propagate(node, start, end); // Ensure pending updates are applied first
        if (start > r || end < l) return 0; // No overlap case

        if (start >= l && end <= r) return tree[node]; // Complete overlap case

        // Partial overlap case
        int mid = (start + end) / 2;
        long long left = queryRange(2 * node + 1, start, mid, l, r); // Query left child
        long long right = queryRange(2 * node + 2, mid + 1, end, l, r); // Query right child

        return left + right; // Return the sum of the results
    }

public:
    // Constructor to initialize the segment tree with a given size
    SegmentTree(int size) {
        n = size;
        tree.resize(4 * n, 0); // Initialize segment tree array
        lazy.resize(4 * n, 0); // Initialize lazy propagation array
    }

    // Public update function for a range
    void update(int l, int r) {
        updateRange(0, 0, n - 1, l, r);
    }

    // Public query function for a range
    long long query(int l, int r) {
        return queryRange(0, 0, n - 1, l, r);
    }
};

int main() {
    int n, q;
    cin >> n >> q; // Input size of array and number of queries

    SegmentTree segTree(n); // Initialize segment tree

    while (q--) {
        int type, l, r;
        cin >> type >> l >> r; // Input query type and range
        if (type == 0) { // Update range [l, r]
            segTree.update(l, r);
        } else { // Query range [l, r]
            cout << segTree.query(l, r) << endl;
        }
    }

    return 0;
}
