#include <bits/stdc++.h>
using namespace std;
using ll = long long;



///////////////////https://chatgpt.com/share/6803a161-8eb0-8009-94f7-f24f1e5f9855///////////////////////////


static const int MAXV = 40;  // maximum value in the array

struct Node {
    ll countVal[MAXV + 1];
    ll inversions;
    Node() {
        inversions = 0;
        memset(countVal, 0, sizeof(countVal));
    }
};

int n, q;
vector<int> arr;
vector<Node> segTree;

// Merge two child nodes into a parent node
Node mergeNodes(const Node &leftChild, const Node &rightChild) {
    Node parent;
    // build prefix sums over rightChild.countVal
    ll prefixRight[MAXV + 1] = {0};
    for (int v = 1; v <= MAXV; ++v) {
        prefixRight[v] = prefixRight[v - 1] + rightChild.countVal[v];
    }
    // cross-segment inversions: pairs (i in left, j in right) with a[i] > a[j]
    ll crossInversions = 0;
    for (int v = 1; v <= MAXV; ++v) {
        crossInversions += leftChild.countVal[v] * prefixRight[v - 1];
    }
    // total inversions is left + right + cross
    parent.inversions = leftChild.inversions + rightChild.inversions + crossInversions;
    // aggregate counts
    for (int v = 1; v <= MAXV; ++v) {
        parent.countVal[v] = leftChild.countVal[v] + rightChild.countVal[v];
    }
    return parent;
}

// Build the segment tree over arr[lowIdx..highIdx], node at nodeIdx
void buildTree(int nodeIdx, int lowIdx, int highIdx) {
    if (lowIdx == highIdx) {
        segTree[nodeIdx].inversions = 0;
        segTree[nodeIdx].countVal[arr[lowIdx]] = 1;
        return;
    }
    int midIdx = (lowIdx + highIdx) >> 1;
    int leftChild = 2 * nodeIdx;
    int rightChild = 2 * nodeIdx + 1;
    buildTree(leftChild,  lowIdx,     midIdx);
    buildTree(rightChild, midIdx + 1, highIdx);
    segTree[nodeIdx] = mergeNodes(
        segTree[leftChild],
        segTree[rightChild]
    );
}

// Point-update: set arr[srcIdx] = val
void updatePoint(int nodeIdx, int lowIdx, int highIdx, int srcIdx, int val) {
    if (lowIdx == highIdx) {
        // reset and set new single-value count
        memset(segTree[nodeIdx].countVal, 0, sizeof(segTree[nodeIdx].countVal));
        segTree[nodeIdx].countVal[val] = 1;
        segTree[nodeIdx].inversions = 0;
        return;
    }
    int midIdx = (lowIdx + highIdx) >> 1;
    int leftChild = 2 * nodeIdx;
    int rightChild = 2 * nodeIdx + 1;
    if (srcIdx <= midIdx)
        updatePoint(leftChild,  lowIdx,     midIdx, srcIdx, val);
    else
        updatePoint(rightChild, midIdx + 1, highIdx, srcIdx, val);

    segTree[nodeIdx] = mergeNodes(
        segTree[leftChild],
        segTree[rightChild]
    );
}

// Range-query [queryL..queryR] for inversion count
Node queryRange(int nodeIdx, int lowIdx, int highIdx, int queryL, int queryR) {
    if (queryL <= lowIdx && highIdx <= queryR) {
        return segTree[nodeIdx];
    }
    int midIdx = (lowIdx + highIdx) >> 1;
    int leftChild = 2 * nodeIdx;
    int rightChild = 2 * nodeIdx + 1;
    if (queryR <= midIdx) {
        return queryRange(leftChild,  lowIdx,     midIdx, queryL, queryR);
    }
    if (queryL > midIdx) {
        return queryRange(rightChild, midIdx + 1, highIdx, queryL, queryR);
    }
    Node leftRes  = queryRange(leftChild,  lowIdx,     midIdx, queryL, queryR);
    Node rightRes = queryRange(rightChild, midIdx + 1, highIdx, queryL, queryR);
    return mergeNodes(leftRes, rightRes);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> q;
    arr.resize(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> arr[i];
    }

    // allocate segment tree (4×n is safe)
    segTree.assign(4 * (n + 1), Node());
    buildTree(1, 1, n);

    while (q--) {
        int type, x, y;
        cin >> type >> x >> y;
        if (type == 1) {
            // query inversions on [x..y]
            Node answer = queryRange(1, 1, n, x, y);
            cout << answer.inversions << "\n";
        } else {
            // update arr[x] = y
            updatePoint(1, 1, n, x, y);
        }
    }
    return 0;
}