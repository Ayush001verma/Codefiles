#include <bits/stdc++.h>
using namespace std;
#define int long long
using ldd = long double;
typedef pair<int, int> pii;
#define all(x) x.begin(), x.end()
#define allr(x) x.rbegin(), x.rend()
#define py cout << "YES" << endl
#define pn cout << "NO" << endl
#define pm cout << "-1\n";
#define po cout << "0\n";
/*
==========================================================================
  ███████ ████████ ██ ██      ██         ██   ██ ███████ ███████ ███████
  ██         ██    ██ ██      ██         ██   ██ ██      ██   ██ ██
  ███████    ██    ██ ██      ██         ███████ █████   ██████  ███████
       ██    ██    ██ ██      ██         ██   ██ ██      ██   ██ ██
  ███████    ██    ██ ███████ ███████    ██   ██ ███████ ██   ██ ███████
==========================================================================
*/
const int MOD1 = (998244353);
const int MOD2 = (1000000007);
const int INF = (1e18);
const int N = (1e6+5);
const int MAXN = (300000 + 10);
 
void fastIO()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
}
 
vector<int> fact(N), factinv(N);
 
int binExp(int base, int exp, int mod = MOD2) {
    int res = 1;
    while (exp) {
        if (exp & 1) res = (1LL * res * base) % mod;
        base = (1LL * base * base) % mod;
        exp >>= 1;
    }
    return res;
}
void precompute() {
    fact[0] = 1;
    for (int i = 1; i < N; i++) {
        fact[i] = (1LL * fact[i - 1] * i) % MOD2;
    }
    factinv[N - 1] = binExp(fact[N - 1], MOD2 - 2, MOD2);
    for (int i = N - 2; i >= 0; i--) {
        factinv[i] = (factinv[i+1] * (i+1)) % MOD2;
    }
}
int ncr(int n, int r, int mod = MOD2) {
    if (r > n || r < 0) return 0;
    return (1LL * fact[n] * factinv[r] % mod * factinv[n - r] % mod) % mod;
}