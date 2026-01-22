#include <bits/stdc++.h>
using namespace std;

const int N = 200005;
int spf[N]; // smallest prime factor
vector<int> primes; // list of all primes

void build_spf_and_primes() {
    for (int i = 2; i < N; i++) {
        if (spf[i] == 0) {
            spf[i] = i;
            primes.push_back(i); // i is prime
        }
        for (int p : primes) {
            if (p > spf[i] || i * p >= N) break;
            spf[i * p] = p;
        }
    }
}

vector<pair<int,int>> factorize(int x) {
    vector<pair<int,int>> res;
    while (x > 1) {
        int p = spf[x], cnt = 0;
        while (x % p == 0) {
            x /= p;
            cnt++;
        }
        res.push_back({p, cnt});
    }
    return res;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;
    vector<int> a(n);
    for (auto &x : a) cin >> x;

    build_spf_and_primes();

    cout << "List of primes up to 2e5:\n";
    for (auto p : primes) cout << p << " ";
    cout << "\n\n";

    cout << "Prime factorizations:\n";
    for (int i = 0; i < n; i++) {
        vector<pair<int,int>> f = factorize(a[i]);
        cout << "Factors of " << a[i] << ": ";
        for (auto p : f) cout << p.first << "^" << p.second << " ";
        cout << '\n';
    }
}
