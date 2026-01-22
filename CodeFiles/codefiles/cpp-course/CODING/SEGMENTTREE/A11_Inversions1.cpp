#include <iostream>
#include <vector>
using namespace std;

class SegmentTree {
public:
    vector<int> tree;
    int size;

    // Constructor to initialize segment tree
    SegmentTree(int n) {
        size = n;
        tree.resize(4 * n, 0);  // A segment tree requires a size of 4 * n
    }

    // Update function to mark elements as visited
    void update(int idx, int val, int node, int start, int end) {
        if (start == end) {
            tree[node] = val;  // Set the value at the leaf node
        } else {
            int mid = (start + end) / 2;
            if (idx <= mid) {
                update(idx, val, 2 * node + 1, start, mid);  // Left child: 2 * node + 1
            } else {
                update(idx, val, 2 * node + 2, mid + 1, end);  // Right child: 2 * node + 2
            }
            tree[node] = tree[2 * node + 1] + tree[2 * node + 2];  // Update current node value
        }
    }

    // Query function to get the sum of the range [L, R]
    int query(int L, int R, int node, int start, int end) {
        if (R < start || end < L) {
            return 0;  // No overlap
        }
        if (L <= start && end <= R) {
            return tree[node];  // Total overlap
        }
        int mid = (start + end) / 2;
        int leftQuery = query(L, R, 2 * node + 1, start, mid);  // Left child: 2 * node + 1
        int rightQuery = query(L, R, 2 * node + 2, mid + 1, end);  // Right child: 2 * node + 2
        return leftQuery + rightQuery;  // Return the combined result
    }

    // Public functions to simplify interface
    void update(int idx, int val) {
        update(idx, val, 0, 0, size - 1);  // Starting from root node
    }

    int query(int L, int R) {
        return query(L, R, 0, 0, size - 1);  // Query from root node
    }
};

int main() {
    int n;
    cin >> n;
    vector<int> p(n);

    // Input the permutation and convert it to 0-indexed
    for (int i = 0; i < n; i++) {
        cin >> p[i];
        p[i]--;  // Convert to 0-indexed
    }

    // Create a segment tree
    SegmentTree segTree(n);
    vector<int> result(n);

    // Process each element of the permutation
    for (int i = 0; i < n; i++) {
        // Query the range [p[i] + 1, n-1] for greater elements
        result[i] = segTree.query(p[i] + 1, n - 1);
        // Mark the element p[i] as visited in the segment tree
        segTree.update(p[i], 1);
    }

    // Output the results
    for (int i = 0; i < n; i++) {
        cout << result[i] << " ";
    }
    cout << endl;

    return 0;
}
