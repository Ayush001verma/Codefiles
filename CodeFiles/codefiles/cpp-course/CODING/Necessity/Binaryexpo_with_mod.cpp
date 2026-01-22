/*
int binpow(int a, int b, int m) {
    int r = 1;
    a %= m;
    while (b) {
        if (b & 1) r = (1LL * r * a) % m;
        a = (1LL * a * a) % m;
        b >>= 1;
    }
    return r;
}
*/