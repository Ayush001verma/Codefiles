#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef vector<ll> vll;

// Function to build the segment tree
void build(vll &tree, vll &a, ll st, ll en, ll idx)
{
    if (st == en)
    {
        tree[idx] = a[st];
        return;
    }
    ll mid = (st + en) / 2;
    build(tree, a, st, mid, 2 * idx + 1);
    build(tree, a, mid + 1, en, 2 * idx + 2);
    tree[idx] = max(tree[2 * idx + 1], tree[2 * idx + 2]);
}

// Function to update a value in the segment tree
void pointupdatetree(vll &tree, ll src, ll low, ll high, ll idx, ll val)
{
    if (low == high)
    {
        tree[src] = val;
        return;
    }
    ll mid = (low + high) / 2;
    if (idx <= mid)
        pointupdatetree(tree, 2 * src + 1, low, mid, idx, val);
    else
        pointupdatetree(tree, 2 * src + 2, mid + 1, high, idx, val);
    tree[src] = max(tree[2 * src + 1], tree[2 * src + 2]);
}

ll query(vll &tree, ll src, ll low, ll high, ll x) {
    if (tree[src] < x) return -1; // No valid index in this segment
    if (low == high) {
        return low;
    }
    ll mid = (low + high) / 2;
    ll leftval = tree[2 * src + 1];
    if (leftval >= x) {
        query(tree, 2 * src + 1, low, mid, x); // Explore the left subtree
    } else {
        query(tree, 2 * src + 2, mid + 1, high, x); // Explore the right subtree
    }
}


// Main function to handle input and operations
void solve()
{
    ll n, m;
    cin >> n >> m;
    vll v(n);
    for (int i = 0; i < n; i++) cin >> v[i];
    vll tree(4 * n);
    build(tree, v, 0, n - 1, 0);
    while (m--)
    {
        ll type;
        cin >> type;
        if (type == 1)
        {
            ll x, y;
            cin >> x >> y;
            pointupdatetree(tree, 0, 0, n - 1, x, y);
        }
        else
        {
            ll x;
            cin >> x;
            ll ans = query(tree, 0, 0, n - 1, x);
            cout<<ans<<endl;
        }
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
