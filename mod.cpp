#include <cstdint>

// ============================ Modular Arithmetic ============================
// Results are always in [0, mod), negative inputs included.
// powerMod, modAdd, modSub and modMul work for any mod.
// modInv and modDiv need a prime mod.

int powerMod(long long base, long long exponent, long long mod) {
    base %= mod;
    if (base < 0) base += mod;

    long long result = 1 % mod;
    while (exponent > 0) {
        if (exponent & 1) result = result * base % mod;
        base = base * base % mod;
        exponent >>= 1;
    }
    return static_cast<int>(result);
}

int modAdd(long long x, long long y, long long mod) {
    x %= mod;
    y %= mod;
    long long result = (x + y) % mod;
    return static_cast<int>(result < 0 ? result + mod : result);
}

int modSub(long long x, long long y, long long mod) {
    x %= mod;
    y %= mod;
    long long result = (x - y) % mod;
    return static_cast<int>(result < 0 ? result + mod : result);
}

int modMul(long long x, long long y, long long mod) {
    x %= mod;
    y %= mod;
    long long result = x * y % mod;
    return static_cast<int>(result < 0 ? result + mod : result);
}

int modInv(long long x, long long mod) {
    return powerMod(x, mod - 2, mod);
}

int modDiv(long long x, long long y, long long mod) {
    return modMul(x, modInv(y, mod), mod);
}
