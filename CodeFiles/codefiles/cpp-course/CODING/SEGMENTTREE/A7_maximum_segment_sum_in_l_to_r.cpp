#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Node {
    long long sum, pref, suf, seg;
};

Node merge(Node left, Node right) {
    Node result;
    result.sum = left.sum + right.sum;
    result.pref = max(left.pref, left.sum + right.pref);
    result.suf = max(right.suf, right.sum + left.suf);
    result.seg = max({left.seg, right.seg, left.suf + right.pref});
    return result;
}

class SegmentTree {
    vector<Node> tree;
    vector<long long> arr;
    int n;

    void build(int node, int start, int end) {
        if (start == end) {
            tree[node].sum = arr[start];
            tree[node].pref = max(0LL, arr[start]);
            tree[node].suf = max(0LL, arr[start]);
            tree[node].seg = max(0LL, arr[start]);
        } else {
            int mid = (start + end) / 2;
            build(2 * node + 1, start, mid);       // Left child is 2 * node + 1
            build(2 * node + 2, mid + 1, end);     // Right child is 2 * node + 2
            tree[node] = merge(tree[2 * node + 1], tree[2 * node + 2]);
        }
    }

    void update(int node, int start, int end, int idx, long long value) {
        if (start == end) {
            arr[start] = value;
            tree[node].sum = value;
            tree[node].pref = max(0LL, value);
            tree[node].suf = max(0LL, value);
            tree[node].seg = max(0LL, value);
        } else {
            int mid = (start + end) / 2;
            if (idx <= mid)
                update(2 * node + 1, start, mid, idx, value);   // Left child
            else
                update(2 * node + 2, mid + 1, end, idx, value); // Right child
            tree[node] = merge(tree[2 * node + 1], tree[2 * node + 2]);
        }
    }

    Node query(int node, int start, int end, int l, int r) {
        if (r < start || end < l) {
            return {0, 0, 0, 0}; // Return a neutral value when out of range
        }
        if (l <= start && end <= r) {
            return tree[node]; // Return the node if it's completely within range
        }
        int mid = (start + end) / 2;
        Node left = query(2 * node + 1, start, mid, l, r);    // Left child
        Node right = query(2 * node + 2, mid + 1, end, l, r); // Right child
        return merge(left, right); // Merge the results from the left and right child
    }

public:
    SegmentTree(const vector<long long>& arr) {
        this->arr = arr;
        this->n = arr.size();
        tree.resize(4 * n);
        build(0, 0, n - 1); // Start building with 0-based index
    }

    void update(int idx, long long value) {
        update(0, 0, n - 1, idx, value); // Start updating with 0-based index
    }

    long long maxSegment() {
        return tree[0].seg; // Return the maximum segment sum of the entire array
    }

    long long maxSubsegmentin_l_r(int l, int r) {
        return query(0, 0, n - 1, l, r).seg; // Return the max subsegment sum in range [l, r]
    }
};

int main() {
    int n, m;
    cin >> n >> m;
    vector<long long> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    SegmentTree st(arr);

    cout << st.maxSegment() << endl;

    for (int i = 0; i < m; i++) {
        int idx;
        long long value;
        cin >> idx >> value;
        st.update(idx, value);
        cout << st.maxSegment() << endl;
    }

    return 0;
}
