#include <bits/stdc++.h>
using namespace std;
#define ll long long

struct Matrix {
    ll a[2][2];
    Matrix(ll x = 1) {
        a[0][0] = a[1][1] = x;
        a[0][1] = a[1][0] = 0;
    }
};

ll r;
int n, m;

vector<Matrix> tree;
vector<Matrix> mat;

Matrix multiply(Matrix A, Matrix B) {
    Matrix res(0);
    for(int i = 0; i < 2; i++)
        for(int j = 0; j < 2; j++)
            for(int k = 0; k < 2; k++)
                res.a[i][j] = (res.a[i][j] + A.a[i][k] * B.a[k][j]) % r;
    return res;
}

void build(int v, int tl, int tr) {
    if(tl == tr) {
        tree[v] = mat[tl];
    } else {
        int tm = (tl + tr) / 2;
        build(2*v, tl, tm);
        build(2*v+1, tm+1, tr);
        tree[v] = multiply(tree[2*v], tree[2*v+1]);
    }
}

Matrix query(int v, int tl, int tr, int l, int r_) {
    if(l > r_) return Matrix();
    if(l == tl && r_ == tr) return tree[v];
    int tm = (tl + tr) / 2;
    Matrix left = query(2*v, tl, tm, l, min(r_, tm));
    Matrix right = query(2*v+1, tm+1, tr, max(l, tm+1), r_);
    return multiply(left, right);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> r >> n >> m;
    mat.resize(n);
    tree.resize(4 * n);

    for(int i = 0; i < n; i++) {
        cin >> mat[i].a[0][0] >> mat[i].a[0][1];
        cin >> mat[i].a[1][0] >> mat[i].a[1][1];
    }

    build(1, 0, n - 1);

    while(m--) {
        int l, r_;
        cin >> l >> r_;
        Matrix res = query(1, 0, n - 1, l - 1, r_ - 1);
        cout << res.a[0][0] << " " << res.a[0][1] << "\n";
        cout << res.a[1][0] << " " << res.a[1][1] << "\n";
        if(m) cout << "\n";
    }
    return 0;
}
