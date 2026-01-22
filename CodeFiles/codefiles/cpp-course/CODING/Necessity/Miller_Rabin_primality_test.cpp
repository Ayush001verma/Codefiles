#include <bits/stdc++.h>
using namespace std;
#define int long long

struct PrimeUtils {
    // Safe modular multiplication: (a * b) % mod without overflow
    static int mulmod(int a, int b, int mod) {
        return (int)((__int128)a * b % mod);
    }

    // Fast modular exponentiation: (x^p) % mod
    static int powmod(int x, int p, int mod) {
        int res = 1 % mod;
        x %= mod;
        while (p) {
            if (p & 1) res = mulmod(res, x, mod);
            x = mulmod(x, x, mod);
            p >>= 1;
        }
        return res;
    }

    // Miller-Rabin Primality Test (deterministic for 64-bit integers)
    // ---------------------------------------------------------------
    // - This is a probabilistic primality test in general,
    //   but with fixed bases {2,325,9375,28178,450775,9780504,1795265022}
    //   it becomes *deterministic* for all n < 2^64.
    //
    // - That means this implementation is 100% correct
    //   for numbers up to 1e18 (~10^18).
    //
    // Time Complexity: O(log n) per check
    // Much faster than trial division.
    static bool isPrime(int n) {
        if (n < 2) return false;
        for (int p : {2LL, 3LL, 5LL, 7LL, 11LL, 13LL, 17LL, 19LL, 23LL})
            if (n % p == 0) return n == p;

        int d = n - 1, s = 0;
        while ((d & 1) == 0) d >>= 1, s++;

        for (int a : {2LL, 325LL, 9375LL, 28178LL, 450775LL, 9780504LL, 1795265022LL}) {
            if (a % n == 0) continue;
            int x = powmod(a % n, d, n);
            if (x == 1 || x == n - 1) continue;
            bool comp = true;
            for (int r = 1; r < s; r++) {
                x = mulmod(x, x, n);
                if (x == n - 1) { comp = false; break; }
            }
            if (comp) return false;
        }
        return true;
    }
};

signed main() {
    int n; 
    cin >> n;
    cout << (PrimeUtils::isPrime(n) ? "Prime\n" : "Composite\n");
}
