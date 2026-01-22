#include <bits/stdc++.h>
using namespace std;
#define all(v) (v).begin(), (v).end()
using ll = long long;
typedef vector<pair<ll, ll>> vpll;

class SegmentTree {
public:
    vector<int> tree;
    SegmentTree(int size) { tree.assign(size * 4, 0); }
    
    int query(int node, int left, int right, int segStart, int segEnd) {
        if (segStart > right || segEnd < left) return 0; 
        if (segStart >= left && segEnd <= right) return tree[node]; 
        int leftChild = node * 2, rightChild = leftChild + 1, mid = (segStart + segEnd) / 2;
        return query(leftChild, left, right, segStart, mid) + query(rightChild, left, right, mid + 1, segEnd);
    }

    void update(int node, int idx, int segStart, int segEnd, int value) {
        if (segStart > idx || segEnd < idx) return;
        if (segStart == segEnd) tree[node] += value; 
        else {
            int leftChild = node * 2, rightChild = leftChild + 1, mid = (segStart + segEnd) / 2;
            update(leftChild, idx, segStart, mid, value);
            update(rightChild, idx, mid + 1, segEnd, value);
            tree[node] = tree[leftChild] + tree[rightChild];
        }
    }
};

class ProblemSolver {
public:
    void solve() {
        int n;
        cin >> n;
        vpll segments;
        for (int i = 0; i < n; i++) {
            ll start, end;
            cin >> start >> end;
            segments.push_back({start, i});
            segments.push_back({end, i});
        }
        sort(all(segments));

        vector<int> firstOccurrence(n, -1), nestedCount(n, 0);
        SegmentTree segTree(2 * n);

        for (int i = 0; i < 2 * n; i++) {
            int idx = segments[i].second;
            if (firstOccurrence[idx] == -1) {
                firstOccurrence[idx] = i;
            } else {
                nestedCount[idx] = segTree.query(1, firstOccurrence[idx] + 1, i, 0, 2 * n - 1);
                segTree.update(1, firstOccurrence[idx], 0, 2 * n - 1, 1);
            }
        }

        ll totalNested = 0;
        for (int i = 0; i < n; i++) {
            totalNested += nestedCount[i];
        }
        cout << totalNested << endl;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int testCases;
    cin >> testCases;
    while (testCases--) {
        ProblemSolver solver;
        solver.solve();
    }

    return 0;
}
