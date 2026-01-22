#include <bits/stdc++.h>
using namespace std;
#define ll long long

const int N = 1e5 + 5;

struct Node {
    ll a[41];
    Node() {
        memset(a, 0, sizeof a);
    }
};

Node seg[4 * N];
ll arr[N];

Node merge(Node l, Node r) {
    Node res;
    for (int i = 1; i <= 40; ++i)
        res.a[i] = l.a[i] + r.a[i];
    return res;
}

void build(int idx, int l, int r) {
    if (l == r) {
        int val = arr[l];
        seg[idx].a[val]++;
        return;
    }
    int m = (l + r) / 2;
    build(2 * idx, l, m);
    build(2 * idx + 1, m + 1, r);
    seg[idx] = merge(seg[2 * idx], seg[2 * idx + 1]);
}

void update(int idx, int l, int r, int pos, int val) {
    if (l == r) {
        memset(seg[idx].a, 0, sizeof seg[idx].a);
        seg[idx].a[val]++;
        return;
    }
    int m = (l + r) / 2;
    if (pos <= m)
        update(2 * idx, l, m, pos, val);
    else
        update(2 * idx + 1, m + 1, r, pos, val);
    seg[idx] = merge(seg[2 * idx], seg[2 * idx + 1]);
}

Node query(int idx, int l, int r, int ql, int qr) {
    if (ql > r || qr < l)
        return Node();
    if (ql <= l && r <= qr)
        return seg[idx];
    int m = (l + r) / 2;
    return merge(query(2 * idx, l, m, ql, qr),
                 query(2 * idx + 1, m + 1, r, ql, qr));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> arr[i];

    build(1, 1, n);

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int l, r, x;
            cin >> l >> r >> x;
            Node res = query(1, 1, n, l, r);
            int cnt = 0;
            for(int i = 1; i <= 40; i++){
                if(res.a[i] > 0) cnt++;
            }
            cout << cnt << endl;
        } else {
            int pos, val;
            cin >> pos >> val;
            update(1, 1, n, pos, val);
        }
    }

    return 0;
}
