#include <iostream>
#include <vector>
using namespace std;

// Segment Tree class to handle range updates and queries
class SegmentTree {
    vector<vector<long long>> tree; // 3-element arrays for counts mod 3
    vector<long long> lazy;        // Lazy propagation array
    int n;

    // Lazy propagation function to apply pending updates
    void propagate(int node, int start, int end) {
        if (lazy[node] != 0) {
            int shifts = lazy[node] % 3; // Cyclic shifts (mod 3)
            if (shifts > 0) {
                vector<long long> newFreq(3, 0);
                for (int i = 0; i < 3; i++) {
                    newFreq[(i + shifts) % 3] = tree[node][i];
                }
                tree[node] = newFreq;
            }
            if (start != end) { // If not a leaf, propagate to children
                lazy[2 * node + 1] += lazy[node];
                lazy[2 * node + 2] += lazy[node];
            }
            lazy[node] = 0; // Clear lazy value for the current node
        }
    }

    // HERE NODE IS A VECTOR OF LENGHT --> 3

    // Function to update a range [l, r]
    void updateRange(int node, int start, int end, int l, int r) {
        propagate(node, start, end); // Apply pending updates
        if (start > r || end < l) return; // No overlap

        if (start >= l && end <= r) { // Complete overlap
            lazy[node] += 1; // Increment lazy value
            propagate(node, start, end);
            return;
        }

        // Partial overlap
        int mid = (start + end) / 2;
        updateRange(2 * node + 1, start, mid, l, r);
        updateRange(2 * node + 2, mid + 1, end, l, r);

        // Update current node based on children
        for (int i = 0; i < 3; i++) {
            tree[node][i] = tree[2 * node + 1][i] + tree[2 * node + 2][i];
        }
    }

    // Function to query the count of numbers divisible by 3 in range [l, r]
    long long queryRange(int node, int start, int end, int l, int r) {
        propagate(node, start, end); // Apply pending updates
        if (start > r || end < l) return 0; // No overlap

        if (start >= l && end <= r) { // Complete overlap
            return tree[node][0]; // Return count of elements divisible by 3
        }

        // Partial overlap
        int mid = (start + end) / 2;
        return queryRange(2 * node + 1, start, mid, l, r) +
               queryRange(2 * node + 2, mid + 1, end, l, r);
    }

public:
    // Constructor to initialize the segment tree with a given size
    SegmentTree(int size) {
        n = size;
        tree.resize(4 * n, vector<long long>(3, 0)); // Initialize segment tree
        lazy.resize(4 * n, 0);                       // Initialize lazy array
        build(0, 0, n - 1);                          // Build tree for initial array
    }

    // Build function to initialize the tree for the array
    void build(int node, int start, int end) {
        if (start == end) {
            tree[node][0] = 1; // Initially, all values are 0 (mod 3 = 0)
            return;
        }
        int mid = (start + end) / 2;
        build(2 * node + 1, start, mid);
        build(2 * node + 2, mid + 1, end);
        for (int i = 0; i < 3; i++) {
            tree[node][i] = tree[2 * node + 1][i] + tree[2 * node + 2][i];
        }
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
        if (type == 1) { // Update range [l, r]
            segTree.update(l, r);
        } else { // Query range [l, r]
            cout << segTree.query(l, r) << endl;
        }
    }

    return 0;
}
