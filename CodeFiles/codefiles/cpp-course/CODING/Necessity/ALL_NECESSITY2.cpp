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
#define MOD 1000000007
using ll = long long;
using ldd = long double;
typedef vector<pair<ll, ll>> vpll;

bool isPrime(ll n) { 
    if (n <= 1) return false; 
    if (n <= 3) return true; 
    if (n % 2 == 0 || n % 3 == 0) return false; 
    for (ll i = 5; i * i <= n; i += 6) 
        if (n % i == 0 || n % (i + 2) == 0) 
            return false; 
    return true; 
}

int intLog10(long long n) {
    int res = 0;
    while (n >= 10) {
        n /= 10;
        res++;
    }
    return res;
}

vll alldivisors(ll x) { 
    vector<ll> divisors; 
    for (ll i = 1; i * i <= x; i++) { 
        if (x % i == 0) { 
            divisors.push_back(i); 
            if (i != x / i) divisors.push_back(x / i); 
        } 
    } 
    return divisors; 
}

vector<ll> sieve(ll n) { 
    vector<ll> p, is_p(n + 1, 1); 
    is_p[0] = is_p[1] = 0; 
    for (ll i = 2; i <= n; ++i) 
        if (is_p[i]) { 
            p.push_back(i); 
            for (ll j = i * 2; j <= n; j += i) 
                is_p[j] = 0; 
        } 
    return p; 
}

void factorize(ll x, const vector<ll> &p, map<ll, ll> &f) { 
    for (ll i : p) { 
        if (i * i > x) break; 
        while (x % i == 0) { 
            f[i]++; 
            x /= i; 
        } 
    } 
    if (x > 1) f[x]++; 
}

ll squareRoot(ll x) { 
    ll low = 0, high = x, mid; 
    while (low <= high) { 
        mid = (low + high) / 2; 
        if (mid * mid == x) return mid; 
        else if (mid * mid < x) low = mid + 1; 
        else high = mid - 1; 
    } 
    return high; 
}

void all_prime_factors(int x, map<int, int> &divs)
{
    int i = 2;
    while (i * i <= x)
    {
        while (x % i == 0)
        {
            divs[i]++;
            x /= i;
        }
        i++;
    }
    if (x > 1)
        divs[x]++;
}

bool isPowerOfTwo(ll n) { 
    return n > 0 && (n & (n - 1)) == 0; 
}

ll gcd(ll a, ll b) { 
    return a == 0 ? b : gcd(b % a, a); 
}

ll lcm(ll a, ll b) { 
    return a * b / gcd(a, b); 
}

ll modExp(ll a, ll b, ll m) { 
    ll res = 1; 
    while (b) { 
        if (b % 2) res = (res * a) % m; 
        a = (a * a) % m; 
        b /= 2; 
    } 
    return res; 
}

ll modInverse(ll b, ll m) { 
    return modExp(b, m - 2, m); 
}

ll binExp(ll base, ll exp, ll mod) { 
    ll res = 1; 
    while (exp) { 
        if (exp & 1) res = (res * base) % mod; 
        base = (base * base) % mod; 
        exp >>= 1; 
    } 
    return res; 
}

ll binMul(ll a, ll b, ll mod) { 
    ll res = 0; 
    while (b) { 
        if (b & 1) res = (res + a) % mod; 
        a = (a + a) % mod; 
        b >>= 1; 
    } 
    return res; 
}

ll ncr(ll n, ll r, ll mod) { 
    if (r > n) return 0; 
    if (r == 0) return 1; 
    if (r == 1) return n; 
    ll rinv = modInverse(r, mod); 
    return ((n * ncr(n - 1, r - 1, mod)) % mod) * rinv % mod; 
}

ll ncrWithoutMod(ll n, ll r) { 
    if (r > n) return 0; 
    if (r == 0 || r == n) return 1; 
    return ncrWithoutMod(n - 1, r - 1) + ncrWithoutMod(n - 1, r); 
}

void fastIO() { ios::sync_with_stdio(false); cin.tie(nullptr); }

vector<vector<ll>> matMul(const vector<vector<ll>> &A, const vector<vector<ll>> &B, ll mod) { 
    vector<vector<ll>> res(A.size(), vector<ll>(B[0].size(), 0)); 
    for (ll i = 0; i < A.size(); i++) 
        for (ll j = 0; j < B[0].size(); j++) 
            for (ll k = 0; k < B.size(); k++) 
                res[i][j] = (res[i][j] + A[i][k] * B[k][j]) % mod; 
    return res; 
}

vector<vector<ll>> matPow(vector<vector<ll>> A, ll p, ll mod) { 
    vector<vector<ll>> res(A.size(), vector<ll>(A.size(), 0)); 
    for (ll i = 0; i < A.size(); i++) res[i][i] = 1; 
    while (p) { 
        if (p % 2) res = matMul(res, A, mod); 
        A = matMul(A, A, mod); 
        p /= 2; 
    } 
    return res; 
}

string reverseString(string str) { 
    reverse(str.begin(), str.end()); 
    return str; 
}

ll countSetBits(ll n) { 
    return __builtin_popcount(n); 
}

ll charToInt(char c) { 
    return c - '0'; 
}

string intToString(ll n) { 
    return to_string(n); 
}

void swapNumbers(ll &a, ll &b) { 
    a ^= b ^= a ^= b; 
}

bool isLeapYear(ll year) { 
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0); 
}

ll kadaneAlgorithm(vll &arr) { 
    ll max_sum = arr[0], current_sum = arr[0]; 
    for (ll i = 1; i < arr.size(); i++) { 
        current_sum = max(arr[i], current_sum + arr[i]); 
        max_sum = max(max_sum, current_sum); 
    } 
    return max_sum; 
}

void Still_Here() {}

int main() {
    fastIO();
    ll t;
    cin >> t;
    while (t--) {
        Still_Here();
    }
    return 0;
}
