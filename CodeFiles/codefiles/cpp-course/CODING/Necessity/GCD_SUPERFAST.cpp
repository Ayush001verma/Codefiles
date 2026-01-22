
inline int gcd_superfast(int a, int b) {
    if (!a) return b;
    if (!b) return a;

    int shift = __builtin_ctzll(a | b); 
    a >>= __builtin_ctzll(a);

    while (b) {
        b >>= __builtin_ctzll(b);
        if (a > b) swap(a, b);
        b -= a;
    }
    return a << shift;
}