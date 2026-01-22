#include<bits/stdc++.h>
using namespace std;

// Segment Tree class to handle the inversion count and restore the permutation
class Segment_tree {

public:
    vector<int> tree; // The segment tree to store the counts of available positions

    // Constructor to initialize the segment tree with size n*4
    Segment_tree(int n) {
        tree.resize(n * 4); // Resizing the segment tree to handle up to 4*n elements
    }

    // Function to query the k-th available position (1-based index)
    int query(int node, int sum, int st, int sp) {
        // If the segment tree node represents a single position
        if (st == sp) return st; // Return the position if it's the right one

        int lft = (2*node); // Left child node
        int rght = 2*node + 1;    // Right child node
        int mid = st + ((sp - st) / 2); // Middle index of the range

        // If there are enough available positions in the right half, query right child

        if (tree[rght] > sum) { /* we cant take EQUAL TO AS SUMIS EQUAL THEN THE FIRST NODE FROM LEFT SIDE OF RIGHT SUBTREE
         WILL BE THE ONE WITH THAT SUM , SO THE ACTUAL NODE WILL LIE IN LEFT SUBTREE */
            return query(rght, sum, mid + 1, sp);
        } else {
            // Otherwise, query the left child
            return query(lft, sum - tree[rght], st, mid);
        }
    }

    // Function to build the segment tree (initialize it)
    void build(int node, int st, int sp) {
        if (st == sp) {
            tree[node] = 1; // Each position initially is available (set to 1)
        } else {
            int lft = (node << 1); // Left child node
            int rght = lft + 1;    // Right child node
            int mid = st + ((sp - st) >> 1); // Middle index

            // Recursively build the left and right subtrees
            build(lft, st, mid);
            build(rght, mid + 1, sp);

            // Combine the results from the left and right subtrees
            tree[node] = operation(tree[lft], tree[rght]);
        }
    }

    // Function to update the segment tree, marking a position as occupied (set to 0)
    void update(int node, int index, int st, int sp) {
        if (st > index || sp < index) return; // If the index is out of the range, return
        if (st == sp) {
            tree[node] = 0; // Mark the position as occupied
        } else {
            int lft = (node << 1); // Left child node
            int rght = lft + 1;    // Right child node
            int mid = st + ((sp - st) >> 1); // Middle index

            // Recursively update the left and right subtrees
            update(lft, index, st, mid);
            update(rght, index, mid + 1, sp);

            // Recompute the number of available positions after the update
            tree[node] = operation(tree[lft], tree[rght]);
        }
    }

    // Function to combine the results of two child nodes (here, simple addition)
    int operation(int l, int r) {
        return l + r; // Sum the available positions from the left and right subtrees
    }
};

// TC class contains the main logic to restore the permutation
class TC {

public:
    void solve() {
        int N;
        cin >> N; // Read the size of the permutation

        vector<int> v(N + 1); // Vector to store the inversion counts
        for (int i = 1; i <= N; i++) {
            cin >> v[i]; // Read the inversion count array
        }

        // Create and build the segment tree
        Segment_tree tree(N);
        tree.build(1, 1, N); // Initialize the tree with N positions

        vector<int> ans; // Vector to store the final restored permutation

        // Iterate over the inversion counts from right to left (restoring the permutation)
        for (int i = N; i > 0; i--) {
            // Find the (v[i] + 1)-th available position (1-based index)
            int id = tree.query(1, v[i], 1, N);
            tree.update(1, id, 1, N); // Mark this position as filled (occupied)
            ans.push_back(id); // Add the restored number to the answer
        }

        // Reverse the answer array because we processed it from right to left
        reverse(ans.begin(), ans.end());

        // Print the restored permutation
        for (auto x : ans) {
            cout << x << " "; // Output the permutation
        }
        cout << endl; // End the output with a newline
    }
};

int main() {
    ios_base::sync_with_stdio(false); // Fast input/output

    int testcases = 1; // Only one test case
    for (int i = 1; i <= testcases; i++) {
        TC tc; // Create an instance of the TC class
        tc.solve(); // Call the solve function to restore the permutation
    }

    return 0; // Return from the main function
}
