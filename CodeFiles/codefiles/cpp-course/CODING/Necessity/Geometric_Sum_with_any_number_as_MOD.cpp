#include <bits/stdc++.h>
using namespace std;
#define int long long

/*
     🧩 SPECIALITY:
     ✅ Does NOT use modular inverse.
     ✅ Works even when modulus m is NON-PRIME or PRIME.
     ✅ Prevents overflow via __int128.
     ✅ Safe for very large n and r.
*/

struct GeometricSum {
    int m; // modulus

    GeometricSum(int mod) : m(mod) {}

    // Modular multiplication using __int128 to prevent overflow
    int mulmod(int a, int b) {
        __int128 x = (__int128)a * b;
        x %= m;
        return (int)x;
    }

    // Modular exponentiation: computes (a^b) % m
    int mod_pow(int a, int b) {
        int res = 1 % m;
        while (b > 0) {
            if (b & 1) res = mulmod(res, a);
            a = mulmod(a, a);
            b >>= 1;
        }
        return res;
    }

    // Recursive geometric sum: (r^0 + r^1 + r^2 + ... + r^(n-1)) % m
    int geom_sum(int r, int n) {
        if (n == 0) return 0;
        if (n == 1) return 1 % m;

        if (n % 2 == 0) {
            int half = geom_sum(r, n / 2);
            int pow_half = mod_pow(r, n / 2);
            return mulmod(half, (1 + pow_half) % m);
        } else {
            int prev = geom_sum(r, n - 1);
            int pow_prev = mod_pow(r, n - 1);
            return (prev + pow_prev) % m;
        }
    }
};

/*
-----------------------------------------------------
📘 STRUCT EXPLANATION

🔹 Name: GeometricSum
🔹 Purpose:
    Efficiently compute geometric series modulo m:
        S = (r^0 + r^1 + r^2 + ... + r^(n-1)) % m

🔹 Components:

1️⃣ int m
   - The modulus value stored for the struct instance.

2️⃣ mulmod(a, b)
   - Performs modular multiplication using 128-bit integer (__int128).
   - Prevents overflow during large (a*b) operations.
   - Returns (a * b) % m safely even for large 64-bit inputs.

3️⃣ mod_pow(a, b)
   - Computes (a^b) % m using binary exponentiation.
   - Time complexity: O(log b).

4️⃣ geom_sum(r, n)
   - Computes geometric sum recursively:
        For even n: S(n) = S(n/2) * (1 + r^(n/2))
        For odd n:  S(n) = S(n-1) + r^(n-1)
   - Each recursion halves n (O(log n) depth).
   - Each level uses mod_pow (O(log n)).
   - ⚙️ Total complexity: O((log n)^2).

-----------------------------------------------------
🧩 SPECIALITY:
✅ Does NOT use modular inverse.
✅ Works even when modulus m is NOT prime.
✅ Prevents overflow via __int128.
✅ Safe for very large n and r.

-----------------------------------------------------
*/

signed main() {
    int m = 17;
    GeometricSum G(m);
    int r = 10, n = 6;
    cout << G.geom_sum(r, n) << endl;  // Computes (r^0 + r^1 + ... + r^(n-1)) % m
}
