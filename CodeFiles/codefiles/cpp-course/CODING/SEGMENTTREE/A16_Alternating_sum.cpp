#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vll vector<ll>

vll tree;

void build(ll idx, ll l, ll r, vll &a) {
    if (l == r) {
        ll sign = (l & 1) ? 1 : -1;
        tree[idx] = a[l] * sign;
        return;
    }
    ll m = (l + r) / 2;
    build(2 * idx, l, m, a);
    build(2 * idx + 1, m + 1, r, a);
    tree[idx] = tree[2 * idx] + tree[2 * idx + 1];
}

ll query(ll idx, ll l, ll r, ll ql, ll qr) {
    if (qr < l || r < ql) return 0;
    if (ql <= l && r <= qr) return tree[idx];
    ll m = (l + r) / 2;
    return query(2 * idx, l, m, ql, qr) + query(2 * idx + 1, m + 1, r, ql, qr);
}

void update(ll idx, ll l, ll r, ll pos, ll val, vll &a) {
    if (l == r) {
        a[l] = val;
        ll sign = (l & 1) ? 1 : -1;
        tree[idx] = a[l] * sign;
        return;
    }
    ll m = (l + r) / 2;
    if (pos <= m)
        update(2 * idx, l, m, pos, val, a);
    else
        update(2 * idx + 1, m + 1, r, pos, val, a);
    tree[idx] = tree[2 * idx] + tree[2 * idx + 1];
}

void run() {
    ll n;
    cin >> n;
    vll v(n + 1);
    v[0] = 0;
    for (ll i = 1; i <= n; i++) {
        cin >> v[i];
    }
    tree.assign(4 * n, 0);
    build(1, 1, n, v);
    ll q;
    cin >> q;
    while (q--) {
        ll type;
        cin >> type;
        if (type == 0) {
            ll i, j;
            cin >> i >> j;
            update(1, 1, n, i, j, v);
        } else {
            ll l, r;
            cin >> l >> r;
            ll sign = (l & 1) ? 1 : -1;
            ll ans = query(1, 1, n, l, r) * sign;
            cout << ans << endl;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    run();
    return 0;
}
