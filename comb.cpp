#include <algorithm>
#include <vector>

// ============================== Combinatorics ==============================
// Requires mod.cpp (modAdd, modSub, modMul, modInv). mod must be prime.
// Table lookups need n <= limit; a bigger n throws std::out_of_range.

const int MAX_COMBINATIONS = 2000005;

struct Combinations {
    std::vector<long long> factorial;
    std::vector<long long> inverseFactorial;
    int mod;

    explicit Combinations(int limit = MAX_COMBINATIONS, int mod = 1000000007) {
        // Factorials from mod upwards are 0 and have no inverse.
        limit = std::min(limit, mod - 1);
        this->mod = mod;
        factorial.resize(limit + 1);
        inverseFactorial.resize(limit + 1);

        factorial[0] = 1;
        for (int i = 1; i <= limit; ++i) {
            factorial[i] = modMul(factorial[i - 1], i, mod);
        }

        inverseFactorial[limit] = modInv(factorial[limit], mod);
        for (int i = limit - 1; i >= 0; --i) {
            inverseFactorial[i] = modMul(inverseFactorial[i + 1], i + 1, mod);
        }
    }

    // 1 / n modulo mod, for 1 <= n <= limit.
    long long inverse(int n) const {
        return modMul(inverseFactorial.at(n), factorial.at(n - 1), mod);
    }

    // Ways to choose r of n items when order does not matter.
    long long nCr(int n, int r) const {
        if (n < 0 || r < 0 || r > n) return 0;
        long long top = factorial.at(n);
        return modMul(top,
                      modMul(inverseFactorial[r], inverseFactorial[n - r], mod),
                      mod);
    }

    // Ways to choose r of n items when order matters.
    long long nPr(int n, int r) const {
        if (n < 0 || r < 0 || r > n) return 0;
        long long top = factorial.at(n);
        return modMul(top, inverseFactorial[n - r], mod);
    }

    // nCr for huge n (up to 1e18) when min(r, n - r) <= limit. O(r).
    long long nCrLarge(long long n, long long r) const {
        if (n < 0 || r < 0 || r > n) return 0;
        r = std::min(r, n - r);

        long long result = inverseFactorial.at(r);
        for (long long i = 0; i < r; ++i) {
            result = modMul(result, n - i, mod);
        }
        return result;
    }

    // nPr for huge n (up to 1e18). Uses no table. O(min(r, mod)).
    long long nPrLarge(long long n, long long r) const {
        if (n < 0 || r < 0 || r > n) return 0;
        // r consecutive numbers always contain a multiple of mod.
        if (r >= mod) return 0;

        long long result = 1;
        for (long long i = 0; i < r; ++i) {
            result = modMul(result, n - i, mod);
        }
        return result;
    }

    // nCr modulo a small prime p for n, r up to 1e18 (Lucas' theorem).
    // Build the object with mod = p, e.g. Combinations(p - 1, p).
    long long nCrLucas(long long n, long long r) const {
        if (n < 0 || r < 0 || r > n) return 0;

        long long result = 1;
        while (r > 0) {
            long long nDigit = n % mod;
            long long rDigit = r % mod;
            if (rDigit > nDigit) return 0;

            result = modMul(result,
                            nCr(static_cast<int>(nDigit), static_cast<int>(rDigit)),
                            mod);
            n /= mod;
            r /= mod;
        }
        return result;
    }

    // Ways to put `items` identical balls into `boxes` different boxes,
    // where boxes may stay empty: C(items + boxes - 1, boxes - 1).
    long long starsAndBars(int items, int boxes) const {
        if (items < 0 || boxes < 0) return 0;
        if (boxes == 0) return items == 0 ? 1 : 0;
        return nCr(items + boxes - 1, boxes - 1);
    }

    // Same, but every box gets at least one ball: C(items - 1, boxes - 1).
    long long starsAndBarsNonEmpty(int items, int boxes) const {
        return starsAndBars(items - boxes, boxes);
    }

    // n-th Catalan number: C(2n, n) - C(2n, n + 1). Needs 2n <= limit.
    long long catalan(int n) const {
        if (n < 0) return 0;
        return modSub(nCr(2 * n, n), nCr(2 * n, n + 1), mod);
    }

    // Permutations of n items where no item stays in its place.
    // D(0) = 1 and D(n) = n * D(n - 1) + (-1)^n. Uses no table. O(n).
    long long derangements(int n) const {
        if (n < 0) return 0;

        long long result = 1;
        for (int i = 1; i <= n; ++i) {
            result = modMul(result, i, mod);
            result = (i % 2 == 0) ? modAdd(result, 1, mod)
                                  : modSub(result, 1, mod);
        }
        return result;
    }

    // (k1 + k2 + ... + km)! / (k1! * k2! * ... * km!).
    // Ways to arrange items where the k_i copies of item i look the same.
    long long multinomial(const std::vector<int>& counts) const {
        long long total = 0;
        for (int count : counts) {
            if (count < 0) return 0;
            total += count;
        }
        long long result = factorial.at(total);
        for (int count : counts) {
            result = modMul(result, inverseFactorial[count], mod);
        }
        return result;
    }
};

// Exact nCr without a modulus. The answer must fit in long long,
// which always holds for n <= 66.
long long nCrExact(long long n, long long r) {
    if (n < 0 || r < 0 || r > n) return 0;
    r = std::min(r, n - r);

    __int128 result = 1;
    for (long long i = 1; i <= r; ++i) {
        result = result * (n - r + i) / i;
    }
    return static_cast<long long>(result);
}

// table[n][r] = C(n, r) % mod for 0 <= n, r <= limit.
// Works for any mod, prime or not. O(limit^2) time and memory.
std::vector<std::vector<long long>> pascalTriangle(int limit, long long mod) {
    std::vector<std::vector<long long>> table(
        limit + 1, std::vector<long long>(limit + 1, 0));

    for (int n = 0; n <= limit; ++n) {
        table[n][0] = 1 % mod;
        for (int r = 1; r <= n; ++r) {
            table[n][r] = (table[n - 1][r - 1] + table[n - 1][r]) % mod;
        }
    }
    return table;
}
