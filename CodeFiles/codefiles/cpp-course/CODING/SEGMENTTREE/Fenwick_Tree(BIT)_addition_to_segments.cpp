

///////////////////////// ADDITION TO SEGMENTS ///////////////////////
/*
There is an array of n
 elements, initially filled with zeros. You need to write a data structure that processes two types of queries:

add to the segment from l
 to r−1
 the number v
,
find the current value of element i
.
You may have heard that such requests can be made using the tree of segments with mass change operations (we will talk about it in the next lesson), but this problem can be solved using a regular segment tree.

Input
The first line contains two numbers n
 and m
 (1≤n,m≤100000
), the size of the array and the number of operations. The following lines contain the description of the operations. The description of each operation is as follows:

1 l
 r
 v
: add the value v
 to the segment from l
 to r−1
 (0≤l<r≤n
, 0≤v≤109
).
2 i
: find the value of the element with index i
 (0≤i<n
).
*/

#include <bits/stdc++.h>
using namespace std;
#define ll long long

const int N = 100005;
ll BIT[N]; // Fenwick Tree
int n, m;

// Update function for range increment
void update(int idx, ll val) {
    for (; idx < N; idx += idx & -idx)
        BIT[idx] += val;
}

// Get prefix sum till idx
ll query(int idx) {
    ll sum = 0;
    for (; idx > 0; idx -= idx & -idx)
        sum += BIT[idx];
    return sum;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    cin >> n >> m;
    while (m--) {
        int type;
        cin >> type;
        if (type == 1) { // Range update
            int l, r, v;
            cin >> l >> r >> v;
            l++, r++; // Convert to 1-based indexing for BIT
            update(l, v);
            update(r, -v);
        } else { // Point query
            int i;
            cin >> i;
            cout << query(i + 1) << '\n';
        }
    }
    return 0;
}
