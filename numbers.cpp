#include <bits/stdc++.h>
using namespace std;

// ============================== Number Theory ==============================

// Smallest prime factor sieve: smallestPrime[x] for 0 <= x <= limit.
vector<int> buildSieve(int limit) {
    vector<int> smallestPrime(limit + 1);
    iota(smallestPrime.begin(), smallestPrime.end(), 0);

    for (int i = 2; 1LL * i * i <= limit; ++i) {
        if (smallestPrime[i] != i) continue;
        for (int j = i * i; j <= limit; j += i) {
            if (smallestPrime[j] == j) smallestPrime[j] = i;
        }
    }
    return smallestPrime;
}

// Factorizes 1 <= n <= limit in O(log n) using buildSieve's table.
// Returns {prime, exponent} pairs in increasing order.
vector<pair<int, int>> factorizeWithSieve(int n, const vector<int>& smallestPrime) {
    vector<pair<int, int>> result;
    while (n > 1) {
        int p = smallestPrime[n];
        int exponent = 0;
        while (n % p == 0) {
            n /= p;
            ++exponent;
        }
        result.push_back({p, exponent});
    }
    return result;
}

// Generate all primes up to limit.
vector<int> generatePrimes(int limit) {
    vector<bool> isPrime(limit + 1, true);
    if (limit >= 0) isPrime[0] = false;
    if (limit >= 1) isPrime[1] = false;

    for (int p = 2; 1LL * p * p <= limit; ++p) {
        if (!isPrime[p]) continue;
        for (int multiple = p * p; multiple <= limit; multiple += p) {
            isPrime[multiple] = false;
        }
    }

    vector<int> primes;
    for (int i = 2; i <= limit; ++i) {
        if (isPrime[i]) primes.push_back(i);
    }
    return primes;
}

// Generate all positive divisors.
vector<long long> getDivisors(long long n) {
    vector<long long> divisors;
    for (long long i = 1; i * i <= n; ++i) {
        if (n % i != 0) continue;
        divisors.push_back(i);
        if (i * i != n) divisors.push_back(n / i);
    }
    return divisors;
}

long long countDivisors(long long n) {
    long long result = 1;
    for (long long p = 2; p * p <= n; ++p) {
        if (n % p != 0) continue;

        int exponent = 0;
        while (n % p == 0) {
            n /= p;
            ++exponent;
        }
        result *= exponent + 1;
    }
    if (n > 1) result *= 2;
    return result;
}

// Returns {prime, exponent} pairs.
// For 32-bit values.
vector<pair<long long, int>> getPrimeFactorsSmall(long long n) {
    vector<pair<long long, int>> result;
    if (n <= 1) return result;

    for (long long p = 2; p * p <= n; p += (p == 2 ? 1 : 2)) {
        if (n % p != 0) continue;

        int exponent = 0;
        while (n % p == 0) {
            n /= p;
            ++exponent;
        }
        result.push_back({p, exponent});
    }

    if (n > 1) result.push_back({n, 1});
    return result;
}

// Returns {prime, exponent} pairs.
// For large 64-bit values.
vector<pair<long long, int>> getPrimeFactorsLarge(long long n) {
    vector<pair<long long, int>> result;
    if (n <= 1) return result;

    using ull = unsigned long long;
    using u128 = __uint128_t;

    auto multiplyMod = [](ull a, ull b, ull mod) {
        return (ull)((u128)a * b % mod);
    };

    auto powerMod = [&](ull base, ull exponent, ull mod) {
        ull result = 1;
        while (exponent) {
            if (exponent & 1) result = multiplyMod(result, base, mod);
            base = multiplyMod(base, base, mod);
            exponent >>= 1;
        }
        return result;
    };

    auto isPrime = [&](ull n) -> bool {
        if (n < 2) return false;

        static constexpr ull smallPrimes[] = {
            2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37
        };
        for (ull p : smallPrimes) {
            if (n % p == 0) return n == p;
        }

        ull d = n - 1;
        int s = 0;
        while ((d & 1) == 0) {
            d >>= 1;
            ++s;
        }

        static constexpr ull bases[] = {
            2, 325, 9375, 28178, 450775, 9780504, 1795265022
        };
        for (ull a : bases) {
            if (a % n == 0) continue;

            ull x = powerMod(a % n, d, n);
            if (x == 1 || x == n - 1) continue;

            bool composite = true;
            for (int r = 1; r < s; ++r) {
                x = multiplyMod(x, x, n);
                if (x == n - 1) {
                    composite = false;
                    break;
                }
            }
            if (composite) return false;
        }
        return true;
    };

    mt19937_64 rng(
        chrono::steady_clock::now().time_since_epoch().count()
    );

    auto pollardRho = [&](ull n) -> ull {
        if (n % 2 == 0) return 2;
        if (n % 3 == 0) return 3;

        while (true) {
            ull c = rng() % (n - 1) + 1;
            ull x = rng() % (n - 2) + 2;
            ull y = x;
            ull d = 1;

            for (ull length = 1; d == 1; length <<= 1) {
                x = y;
                for (ull i = 0; i < length; ++i) {
                    u128 next = (u128)multiplyMod(y, y, n) + c;
                    if (next >= n) next -= n;
                    y = (ull)next;

                    d = gcd(x > y ? x - y : y - x, n);
                    if (d != 1) break;
                }
            }
            if (d != n) return d;
        }
    };

    unordered_map<ull, int> exponent;
    auto factor = [&](auto&& self, ull n) -> void {
        if (n == 1) return;
        if (isPrime(n)) {
            ++exponent[n];
            return;
        }

        ull divisor = pollardRho(n);
        self(self, divisor);
        self(self, n / divisor);
    };
    factor(factor, (ull)n);

    result.reserve(exponent.size());
    for (const auto& [prime, count] : exponent) {
        result.push_back({(long long)prime, count});
    }
    sort(result.begin(), result.end());
    return result;
}

long long binomialPower(long long base, long long exponent) {
    long long result = 1;
    while (exponent > 0) {
        if (exponent & 1) result *= base;
        base *= base;
        exponent >>= 1;
    }
    return result;
}

// Euler's totient: how many 1 <= k <= n have gcd(k, n) = 1. O(sqrt n).
long long eulerPhi(long long n) {
    long long result = n;
    for (long long p = 2; p * p <= n; ++p) {
        if (n % p != 0) continue;
        while (n % p == 0) n /= p;
        result -= result / p;
    }
    if (n > 1) result -= result / n;
    return result;
}

// phi[x] for every 0 <= x <= limit. O(limit log log limit).
vector<int> buildPhiSieve(int limit) {
    vector<int> phi(limit + 1);
    iota(phi.begin(), phi.end(), 0);

    for (int i = 2; i <= limit; ++i) {
        if (phi[i] != i) continue;  // already touched, so not prime
        for (int j = i; j <= limit; j += i) {
            phi[j] -= phi[j] / i;
        }
    }
    return phi;
}

// For a, b >= 0: returns g = gcd(a, b) and sets x, y so that a*x + b*y = g.
long long extendedGcd(long long a, long long b, long long& x, long long& y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }

    long long x1, y1;
    long long g = extendedGcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

// Inverse of a modulo any m >= 1, prime or not.
// Returns -1 when no inverse exists (gcd(a, m) != 1).
long long modInverseAny(long long a, long long m) {
    a %= m;
    if (a < 0) a += m;

    long long x, y;
    if (extendedGcd(a, m, x, y) != 1) return -1;
    x %= m;
    return x < 0 ? x + m : x;
}

// Chinese remainder theorem for x = r1 (mod m1) and x = r2 (mod m2).
// Returns {x, lcm(m1, m2)} with 0 <= x < lcm, or {-1, -1} if no x exists.
// For more equations, merge the result with the next one, one at a time.
// lcm(m1, m2) must fit in long long.
pair<long long, long long> chineseRemainder(long long r1, long long m1,
                                            long long r2, long long m2) {
    r1 %= m1;
    if (r1 < 0) r1 += m1;
    r2 %= m2;
    if (r2 < 0) r2 += m2;

    long long x, y;
    long long g = extendedGcd(m1, m2, x, y);
    if ((r2 - r1) % g != 0) return {-1, -1};

    long long step = m2 / g;
    __int128 t = (__int128)((r2 - r1) / g) * x % step;
    if (t < 0) t += step;

    long long lcm = m1 / g * m2;
    __int128 answer = ((__int128)m1 * t + r1) % lcm;
    return {(long long)answer, lcm};
}
