//////////https://codeforces.com/gym/583030/problem/B2/////////////

#include <bits/stdc++.h>
using namespace std;
#define vll vector<long long>
#define py cout << "YES" << endl
#define pn cout << "NO" << endl
#define pm cout << "-1\n";
#define ff first
#define ss second
#define pb push_back
#define mp make_pair
#define all(v) (v).begin(), (v).end()
#define allr(v) (v).rbegin(), (v).rend()
using ll = long long;
using ldd = long double;
typedef vector<pair<ll, ll>> vpll;

vector<ll> fact(1e6 + 1, 1);

long long modExp(long long a, long long b, long long m)
{
    long long res = 1;
    while (b > 0)
    {
        if (b % 2 == 1)
        {
            res = (res * a) % m;
        }
        a = (a * a) % m;
        b /= 2;
    }
    return res;
}

long long modInverse(long long b, long long m)
{
    return modExp(b, m - 2, m);
}

ll ncr(ll n, ll r, ll mod)
{
    if (r > n)
        return 0;
    return fact[n] * modInverse(fact[r], mod) % mod * modInverse(fact[n - r], mod) % mod;
}

void Still_Here()
{
    ll n;
    cin >> n;
    ll mod = 1e9 + 7;
    vll v(2 * n);
    ll even = 0, odd = 0;
    for (int i = 0; i < 2 * n; i++)
    {
        cin >> v[i];
        if (v[i] % 2 == 0)
            even++;
        else
            odd++;
    }
    if (even != n || odd != n)
    {
        cout << 0 << endl;
        return;
    }
    ll ans = ncr(even, even / 2, mod);
    ans = (ans * fact[even]) % mod;
    ans = (ans * fact[odd]) % mod;
    cout << ans << endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll mod = 1e9 + 7;
    for (int i = 2; i <= 1e6; i++)
    {
        fact[i] = (fact[i - 1] * i) % mod;
    }
    int t;
    cin >> t;
    while (t--)
    {
        Still_Here();
    }
    return 0;
}



// int fact[N];

// void precompute() {
//     fact[0] = 1;
//     for (int i = 1; i < N; i++) {
//         fact[i] = fact[i - 1] * i;
//     }
// }

// int nCr(int n, int r) {
//     if (r > n) return 0;
//     return fact[n] / (fact[r] * fact[n - r]);
// }