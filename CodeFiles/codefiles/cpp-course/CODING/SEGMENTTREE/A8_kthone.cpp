#include <iostream>
#include <vector>
using namespace std;

         ///            (all indices in this problem are from 0). //////////////
                               // ||| //
         ///////////// given in problem /////////////////////////

class SegmentTree {
public:
    int n;
    vector<int> tree; // tree[i] stores the number of ones in the segment
    SegmentTree(const vector<int>& arr) {
        n = arr.size();
        // Allocate a segment tree array with enough size (4*n is safe)
        tree.resize(4 * n, 0);
        build(arr, 0, 0, n - 1);
    }
    
    // Build the segment tree node 'node' covering the interval [l, r]
    void build(const vector<int>& arr, int node, int l, int r) {
        if (l == r) {
            tree[node] = arr[l];
        } else {
            int mid = (l + r) / 2;
            build(arr, 2 * node + 1, l, mid);
            build(arr, 2 * node + 2, mid + 1, r);
            tree[node] = tree[2 * node + 1] + tree[2 * node + 2];
        }
    }
    
    // Toggle the value at index pos and update the segment tree accordingly.
    void update(int pos, int node, int l, int r) {
        if (l == r) {
            // Toggle the value (if 0 then 1, if 1 then 0)
            tree[node] = 1 - tree[node];
        } else {
            int mid = (l + r) / 2;
            if (pos <= mid)
                update(pos, 2 * node + 1, l, mid);
            else
                update(pos, 2 * node + 2, mid + 1, r);
            tree[node] = tree[2 * node + 1] + tree[2 * node + 2];
        }
    }

/*
ONES ARE ALSO COUNTED IN 0-BASED INDEXING

Let's consider an example to explain why we use if (leftCount > k) instead of (>=):

0-Indexed Counting:
The query asks for the "k-th one" using 0-based indexing. This means that in the left subtree, if there are leftCount ones, they are numbered from 0 to leftCount - 1.

When leftCount == k:
If leftCount is exactly equal to k, then the k-th one is not in the left subtree because the left subtree holds ones with indices 0 to leftCount - 1. The k-th one (which is the (leftCount)-th one in 0-based indexing) must lie in the right subtree.
For instance, suppose leftCount = 3 and you are looking for k = 3 (which is the fourth one). The left subtree contains ones with indices 0, 1, 2, so the fourth one is in the right subtree.

Conclusion:
We only go to the left subtree if leftCount > k (meaning the k-th one is among those in the left subtree). If leftCount <= k (which includes the case leftCount == k), the k-th one lies in the right subtree, and we adjust the index by subtracting leftCount.

In summary, because of 0-based indexing, the condition leftCount > k correctly determines when the k-th one is in the left subtree.

*/
    // Find the index of the k-th one (k is 0-indexed)
    int query(int k, int node, int l, int r) {
        if (l == r) {
            return l;
        }
        int leftCount = tree[2 * node + 1];
        int mid = (l + r) / 2;
        // If left subtree has more than k ones, then answer lies in left subtree.
        if (leftCount > k)
            return query(k, 2 * node + 1, l, mid);
        else
        // k - leftcount
            return query(k - leftCount, 2 * node + 2, mid + 1, r);
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, m;
    cin >> n >> m;
    vector<int> arr(n);
    for (int i = 0; i < n; i++){
        cin >> arr[i];
    }
    
    SegmentTree segTree(arr);
    
    while(m--){
        int type;
        cin >> type;
        if(type == 1) {
            // Operation: toggle index i
            int i;
            cin >> i;
            segTree.update(i, 0, 0, n - 1);
        } else if(type == 2) {
            // Operation: find k-th one (0-indexed)
            int k;
            cin >> k;
            int pos = segTree.query(k, 0, 0, n - 1);
            cout << pos << "\n";
        }
    }
    return 0;
}