#include <bits/stdc++.h>
using namespace std;
#define int long long
using ldd = long double;
typedef pair<int, int> ii;
#define all(x) x.begin(), x.end()
#define allr(x) x.rbegin(), x.rend()
#define py cout << "YES" << endl
#define pn cout << "NO" << endl
#define pm cout << "-1\n"
#define p1 cout << "1\n"
#define po cout << "0\n"

#ifndef ONLINE_JUDGE
#define debug(x) cerr << #x << " "; _print(x); cerr << endl;
#else
#define debug(x)
#endif

template <class T> void _print(T t) { cerr << t; }
template <class T, class V> void _print(pair<T, V> p) { cerr << "{"; _print(p.first); cerr << ","; _print(p.second); cerr << "}"; }
template <class T> void _print(vector<T> v) { cerr << "[ "; for (T i : v) { _print(i); cerr << " "; } cerr << "]"; }
template <class T> void _print(set<T> v) { cerr << "[ "; for (T i : v) { _print(i); cerr << " "; } cerr << "]"; }
template <class T> void _print(multiset<T> v) { cerr << "[ "; for (T i : v) { _print(i); cerr << " "; } cerr << "]"; }
template <class T, class V> void _print(map<T, V> v) { cerr << "[ "; for (auto i : v) { _print(i); cerr << " "; } cerr << "]"; }

/*==========================================================================
   ███████ ████████ ██ ██      ██         ██   ██ ███████ ███████ ███████
   ██         ██    ██ ██      ██         ██   ██ ██      ██   ██ ██     
   ███████    ██    ██ ██      ██         ███████ ███████ ██████  ███████
        ██    ██    ██ ██      ██         ██   ██ ██      ██   ██ ██     
   ███████    ██    ██ ███████ ███████    ██   ██ ███████ ██   ██ ███████
===========================================================================*/

const int MOD1 = 998244353;
const int MOD2 = 1000000007;
const int INF = 1e18;
const int N = 10000;
const int MAXN = 300000 + 10;

void fastIO() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
}


const int mod = MOD1;

/*
 * Modular arithmetic struct with overloaded operators
 * Usage:
 * - mint x(5); // Initialization
 * - x += mint(3); // Operations
 * - x = x.pow(10); // Power with mod
 * - cout << x; // Output
 * Note: Define 'mod' before using (const int mod = 1e9+7;)
 */
struct mint{
    int x;
    mint (){ x = 0;}
    mint (int32_t xx){ x = xx % mod; if (x < 0) x += mod;}
    mint (long long xx){ x = xx % mod; if (x < 0) x += mod;}
    int val(){ return x; }
    mint &operator++(){ x++; if (x == mod) x = 0; return *this; }
    mint &operator--(){ if (x == 0) x = mod; x--; return *this; }
    mint operator++(int32_t){ mint result = *this; ++*this; return result; }
    mint operator--(int32_t){ mint result = *this; --*this; return result; }
    mint& operator+=(const mint &b){ x += b.x; if (x >= mod) x -= mod; return *this; }
    mint& operator-=(const mint &b){ x -= b.x; if (x < 0) x += mod; return *this; }
    mint& operator*=(const mint &b){ long long z = x; z *= b.x; z %= mod; x = (int)z; return *this; }
    mint operator+() const { return *this; }
    mint operator-() const { return mint() - *this; }
    mint operator/=(const mint &b){ return *this = *this * b.inv(); }
    mint power(long long n) const {
        mint ok = *this, r = 1;
        while (n){
            if (n & 1){ r *= ok; }
            ok *= ok;
            n >>= 1;
        }
        return r;
    }
    mint inv() const { return power(mod - 2); }
    friend mint operator+(const mint& a, const mint& b){ return mint(a) += b; }
    friend mint operator-(const mint& a, const mint& b){ return mint(a) -= b; }
    friend mint operator*(const mint& a, const mint& b){ return mint(a) *= b; }
    friend mint operator/(const mint& a, const mint& b){ return mint(a) /= b; }
    friend bool operator==(const mint& a, const mint& b){ return a.x == b.x; }
    friend bool operator!=(const mint& a, const mint& b){ return a.x != b.x; }
    mint power(mint a, long long n){ return a.power(n); }
    friend ostream &operator<<(ostream &os, const mint &m) { os << m.x; return os; }
    explicit operator bool() const { return x != 0; }
};

mint factorial(int n){
    mint res = 1;
    for (int i = 2; i <= n; i++)
        res *= i;
    return res;
}

class NCR {
public:
    int N;
    vector<mint> fact, inv;

    NCR(int maxN) {
        N = maxN;
        fact.resize(N);
        inv.resize(N);
        precompute();
    }

    void precompute() {
        fact[0] = 1;
        for (int i = 1; i < N; i++)
            fact[i] = fact[i - 1] * mint(i);

        inv[N - 1] = fact[N - 1].inv();
        for (int i = N - 2; i >= 0; i--)
            inv[i] = inv[i + 1] * mint(i + 1);
    }

    mint ncr(int n, int r) {
        if (r > n || r < 0) return mint(0);
        return fact[n] * inv[r] * inv[n - r];
    }
};

void Still_Here() {
    
}

int32_t main() {
    fastIO();
    int t = 1;
    cin >> t;
    while (t--) {
        Still_Here();
    }
    return 0;
}