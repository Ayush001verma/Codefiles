#include <bits/stdc++.h>
using namespace std;
#define ll long long

const int N = 2e5 + 5;
vector<ll> tree(4 * N, 0);

ll query(ll idx, ll low, ll high, ll l, ll r) {
    if (r < low || high < l) return 0;
    if (l <= low && high <= r) return tree[idx];
    ll mid = (low + high) / 2;
    ll left = query(2 * idx, low, mid, l, r);
    ll right = query(2 * idx + 1, mid + 1, high, l, r);
    return left + right;
}

void update(ll node, ll l, ll r, ll idx) {
    if (l == r) {
        tree[node] = 1;
        return;
    }
    ll mid = (l + r) / 2;
    if (idx <= mid) update(2 * node, l, mid, idx);
    else update(2 * node + 1, mid + 1, r, idx);
    tree[node] = tree[2 * node] + tree[2 * node + 1];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n;
    cin >> n;
    vector<ll> v(2 * n);
    for (auto &i : v) {
        cin >> i;
    }

    map<ll, ll> pos, ans;

    for (ll i = 0; i < 2 * n; i++) {
        if (!pos.count(v[i])) {
            pos[v[i]] = i + 1;
        } else {
            int count = query(1, 1, 2 * n, pos[v[i]] + 1, i + 1 - 1);
            ans[v[i]] = (i+1 - pos[v[i]] - 1) - 2*count;
            update(1, 1, 2 * n, pos[v[i]]);
        }
    }

    for (ll i = 1; i <= n; i++) {
        cout << ans[i] << " ";
    }
    cout << endl;

    return 0;
}
