#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vll vector<ll>

vll tree, lazy;


void lazy_prop(ll l, ll r, ll i) {
    if (lazy[i]) {
        tree[i] += lazy[i] * (r - l + 1);
        if (l != r) {
            lazy[2 * i + 1] += lazy[i];
            lazy[2 * i + 2] += lazy[i];
        }
        lazy[i] = 0;
    }
}

void update(ll l, ll r, ll ql, ll qr, ll i, ll val) {
    lazy_prop(l, r, i); 

    if (r < ql || l > qr) return; 

    if (ql <= l && r <= qr) { 
        lazy[i] += val;
        lazy_prop(l, r, i);
        return;
    }

   
    ll m = (l + r) / 2;
    update(l, m, ql, qr, 2 * i + 1, val);
    update(m + 1, r, ql, qr, 2 * i + 2, val);

    tree[i] = tree[2 * i + 1] + tree[2 * i + 2];
}

ll query(ll i, ll l, ll r, ll idx) {
    lazy_prop(l, r, i);
    if (l == r) return tree[i];

    ll m = (l + r) / 2;
    if (idx <= m) return query(2 * i + 1, l, m, idx);
    else return query(2 * i + 2, m + 1, r, idx);
}

void run() {
    ll n, m;
    cin >> n >> m;

    tree.assign(4 * n, 0);
    lazy.assign(4 * n, 0);

    while (m--) {
        ll type;
        cin >> type;
        if (type == 1) {
            ll l, r, v;
            cin >> l >> r >> v;
            update(0, n - 1, l, r - 1, 0, v);
        } else {
            ll idx;
            cin >> idx;
            cout << query(0, 0, n - 1, idx) << endl;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    run();
    return 0;
}
