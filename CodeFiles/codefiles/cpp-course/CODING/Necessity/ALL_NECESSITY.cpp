#include <bits/stdc++.h>
using namespace std;
//==================================================[AYUSH VERMA]============================================================//
//==================================================[IIIT LUCKNOW]===========================================================//
#define py cout << "YES" << endl
#define pn cout << "NO" << endl
#define pm cout << "-1\n";
#define ff first
#define ss second
#define pb push_back
#define mp make_pair
#define all(v) (v).begin(), (v).end()
#define allr(v) (v).rbegin(), (v).rend()
using ld = long double;
typedef vector<pair<int, int>> vpi;



string addStrings(string a, string b) {
    if (a.length() < b.length()) swap(a, b);
    int n = a.length(), m = b.length(), carry = 0;
    string res = "";
    for (int i = 0; i < n; i++) {
        int x = a[n - 1 - i] - '0';
        int y = (i < m) ? b[m - 1 - i] - '0' : 0;
        int sum = x + y + carry;
        res += (sum % 10) + '0';
        carry = sum / 10;
    }
    if (carry) res += carry + '0';
    reverse(res.begin(), res.end());
    return res;
}

string subtractStrings(string a, string b) {
    if (a == b) return "0";
    bool neg = false;
    if (a.length() < b.length() || (a.length() == b.length() && a < b)) {
        swap(a, b);
        neg = true;
    }
    int n = a.length(), m = b.length(), borrow = 0;
    string res = "";
    for (int i = 0; i < n; i++) {
        int x = a[n - 1 - i] - '0';
        int y = (i < m) ? b[m - 1 - i] - '0' : 0;
        x -= borrow;
        if (x < y) {
            x += 10;
            borrow = 1;
        } else borrow = 0;
        res += (x - y) + '0';
    }
    while (res.back() == '0') res.pop_back();
    reverse(res.begin(), res.end());
    return neg ? "-" + res : res;
}


int first_Occurrence(vector<int> &arr, int x) {
    int l = 0, r = arr.size() - 1, res = -1;
    while (l <= r) {
        int m = (l + r) / 2;
        if (arr[m] == x) {
            res = m;
            r = m - 1;
        } else if (arr[m] < x) {
            l = m + 1;
        } else {
            r = m - 1;
        }
    }
    return res;
}


int binexp(int base, int exp, int mod)
{
    int res = 1;
    while (exp)
    {
        if (exp & 1)
            res = (res * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return res;
}

int binmul(int a, int b, int mod)
{
    int res = 0;
    while (b)
    {
        if (b & 1)
            res = (res + a) % mod;
        a = (a + a) % mod;
        b >>= 1;
    }
    return res;
}


int kadaneAlgorithm(vector<int> &arr)
{
    int max_sum = arr[0], current_sum = arr[0];
    for (int i = 1; i < arr.size(); i++)
    {
        current_sum = max(arr[i], current_sum + arr[i]);
        max_sum = max(max_sum, current_sum);
    }
    return max_sum;
}

int ncr(int n, int r, int mod) { 
    if (r > n) return 0; 
    if (r == 0) return 1; 
    if (r == 1) return n; 
    int rinv = modInverse(r, mod); 
    return ((n * ncr(n - 1, r - 1, mod)) % mod) * rinv % mod; 
}

int ncrWithoutMod(int n, int r) { 
    if (r > n) return 0; 
    if (r == 0 || r == n) return 1; 
    return ncrWithoutMod(n - 1, r - 1) + ncrWithoutMod(n - 1, r); 
}

//==========================================[CHECK IF THE NUMBER IS PRIME]==================================================//

bool isPrime(int n)
{
    if (n <= 1)
        return false;
    if (n <= 3)
        return true;
    if (n % 2 == 0 || n % 3 == 0)
        return false;
    for (int i = 5; i * i <= n; i = i + 6)
        if (n % i == 0 || n % (i + 2) == 0)
            return false;
    return true;
}

//==========================================[ALL DIVISORS OF A NUMBER]=====================================================//
vector<int> alldivisors(int x)
{
    vector<int> divisors;
    for (int i = 1; i * i <= x; i++)
    {
        if (x % i == 0)
        {
            divisors.push_back(i);
            if (i != x / i)
            {
                divisors.push_back(x / i);
            }
        }
    }
    return divisors;
}

//================================================[PRIME FACTORIZATION]====================================================//

vector<int>sieve(int n)
{
    vector<int> p, is_p(n + 1, 1);
    is_p[0] = is_p[1] = 0;
    for (int i = 2; i <= n; ++i)
    {
        if (is_p[i])
        {
            p.push_back(i);
            for (int j = i * 2; j <= n; j += i)
                is_p[j] = 0;
        }
    }
    return p;
}

void prime_factorize(int x, const vector<int> &p, map<int, int> &f)
{
    for (int i : p)
    {
        if (i * i > x)
            break;
        while (x % i == 0)
        {
            f[i]++;
            x /= i;
        }
    }
    if (x > 1)
        f[x]++;
}

//================================================[SQUARE ROOT]=============================================================//
int squareRoot(int x)
{
    if (x == 0 || x == 1)
        return x;
    int low = 1, high = x, ans = 0;
    while (low <= high)
    {
        int mid = low + (high - low) / 2;
        if (mid * mid == x)
            return mid;
        if (mid * mid < x)
        {
            ans = mid;
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }
    return ans;
}

//===================================================[CHECKER FUNCTIONS]=============================================================//
bool isPowerOf2(int n) {
    return n > 0 && (n & (n - 1)) == 0;
}


bool is_perfectsquare(int x) {
    if (x < 0) return false;
    int root = sqrtl(x);
    return (root * root) == x;
}

//========================= [PRIME FACTORIZATION WITHOUT SIEVE] =======================================//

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

//======================================================//
int gcd(int a, int b)
{
    if (a == 0)
        return b;
    return gcd(b % a, a);
}
//======================================================//
int lcm(int a, int b)
{
    return (a * b) / gcd(a, b);
}
//======================================================//

int modExp(int a, int b, int m) {
    int res = 1;
    while (b > 0) {
        if (b % 2 == 1) {
            res = (res * a) % m; 
        }
        a = (a * a) % m; 
        b /= 2; 
    }
    return res;
}

int modInverse(int b, int m) {
    return modExp(b, m - 2, m); 
}

int binExp(int base, int exp, int mod) {
    int res = 1;
    while (exp > 0) {
        if (exp & 1) res = (res * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return res;
}
int binMul(int a, int b, int mod) {
    int res = 0;
    a %= mod; 
    while (b > 0) {
        if (b & 1) res = (res + a) % mod;
        a = (a + a) % mod;
        b >>= 1;
    }
    return res;
}
int ncr(int n, int r, int mod) {
    if (r > n) return 0;
    if (r == 0) return 1;
    if (r == 1) return n;
    int rinv = modInverse(r, mod);
    return ((n * ncr(n - 1, r - 1, mod)) % mod) * rinv % mod;
}

void read(vector<int> &v, int n) {
    v.resize(n);
    for(int i = 0; i < n; i++) cin >> v[i];
}

void print(vector<int> &v) {
    for (auto x : v) cout << x << " ";
    cout << endl;
}

void Still_Here()
{
    
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--)
    {
        Still_Here();
    }
    return 0;
}
