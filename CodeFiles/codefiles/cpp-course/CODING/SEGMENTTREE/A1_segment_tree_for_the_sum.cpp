#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vll vector<ll>

////////// # TOP NODE OF SEGEMENT TREE IS 0,    SO ALWAYS PASS IT
//////////// # TOP NODE CONTAINS RANGE OF (0 TO SIZE-1) // SIZE OF ORIGINAL ARRAY



// Function to build the segment tree
void constructTree(vll &segTree, vll &arr, ll left, ll right, ll nodeIdx) {
    // nodeIdx: The current index in the segment tree
    // left, right: The range of indices in the original array that this node covers

    if (left == right) {  
        // If we have reached a leaf node (covering a single element in the array)
        segTree[nodeIdx] = arr[left];
        return;
    }

    ll mid = (left + right) / 2;
    // Recursively build the left child (stored at 2 * nodeIdx + 1)
    constructTree(segTree, arr, left, mid, 2 * nodeIdx + 1);
    // Recursively build the right child (stored at 2 * nodeIdx + 2)
    constructTree(segTree, arr, mid + 1, right, 2 * nodeIdx + 2);
    
    // The current node stores the sum of its left and right children
    segTree[nodeIdx] = segTree[2 * nodeIdx + 1] + segTree[2 * nodeIdx + 2];
}

// Function to update a value in the segment tree
void modifyTree(vll &segTree, ll nodeIdx, ll left, ll right, ll targetIdx, ll newVal) {
    // nodeIdx: The current index in the segment tree
    // left, right: The range of indices in the original array that this node covers
    // targetIdx: The index in the original array that needs to be updated

    if (left == right) {
        // If we have reached the target leaf node, update the value
        segTree[nodeIdx] = newVal;
        return;
    }
    //////////////// EVERY NODE REPRESENTS A RANGE ---> L TO R
    ll mid = (left + right) / 2;
    if (targetIdx <= mid) {
        // If the target index is in the left half, update the left subtree
        modifyTree(segTree, 2 * nodeIdx + 1, left, mid, targetIdx, newVal);
    } else {
        // Otherwise, update the right subtree
        modifyTree(segTree, 2 * nodeIdx + 2, mid + 1, right, targetIdx, newVal);
    }
    
    // After updating the child, update the parent node
    segTree[nodeIdx] = segTree[2 * nodeIdx + 1] + segTree[2 * nodeIdx + 2];
}

// Function to query a range sum in the segment tree
ll rangeSumQuery(vll &segTree, ll nodeIdx, ll left, ll right, ll queryL, ll queryR) {
    // queryL, queryR: The range in the original array for which we need the sum

    if (queryL > right || queryR < left) return 0; // No overlap case
    if (queryL <= left && right <= queryR) return segTree[nodeIdx]; // Total overlap case
    
    ll mid = (left + right) / 2;
    // Query the left and right subtrees and return their sum
    ll leftSum = rangeSumQuery(segTree, 2 * nodeIdx + 1, left, mid, queryL, queryR);
    ll rightSum = rangeSumQuery(segTree, 2 * nodeIdx + 2, mid + 1, right, queryL, queryR);
    return leftSum + rightSum;
}

// Main function to handle input and operations
void executeOperations() {
    ll size, queries;
    cin >> size >> queries;
    vll values(size);
    
    // Read the input array
    for (int i = 0; i < size; i++) cin >> values[i];

    vll segTree(4 * size); // Segment tree can take up to 4*n space
    constructTree(segTree, values, 0, size - 1, 0);

    while (queries--) {
        ll opType, index, value;
        cin >> opType >> index >> value;

        if (opType == 1) {
            // Update operation: Change values[index] to value
            modifyTree(segTree, 0, 0, size - 1, index, value);
        } else {
            // Query operation: Get sum from index to value-1
            cout << rangeSumQuery(segTree, 0, 0, size - 1, index, value - 1) << endl;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    executeOperations();
    return 0;
}
