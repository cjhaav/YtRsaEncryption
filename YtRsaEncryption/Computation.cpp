// Computation.cpp
#include "Computation.hpp"

#include <windows.h>
#include <wincrypt.h>
#include <iostream>

// ------------------------------------------------------------
// Modular multiplication (overflow-safe, MSVC compatible)
// ------------------------------------------------------------
unsigned long long mulmod(unsigned long long a,
    unsigned long long b,
    unsigned long long mod)
{
    unsigned long long result = 0;
    a %= mod;

    while (b > 0) {
        if (b & 1ULL)
            result = (result + a) % mod;

        a = (a * 2ULL) % mod;
        b >>= 1;
    }

    return result;
}

// ------------------------------------------------------------
// Modular exponentiation
// ------------------------------------------------------------
unsigned long long modexp(unsigned long long base,
    unsigned long long exp,
    unsigned long long mod)
{
    unsigned long long result = 1;
    base %= mod;

    while (exp > 0) {
        if (exp & 1ULL)
            result = mulmod(result, base, mod);

        base = mulmod(base, base, mod);
        exp >>= 1;
    }

    return result;
}

// ------------------------------------------------------------
// Extended Euclidean modular inverse
// ------------------------------------------------------------
long long modInverse(long long a, long long m)
{
    long long m0 = m, y = 0, x = 1;

    while (a > 1) {
        long long q = a / m;
        long long t = m;

        m = a % m;
        a = t;
        t = y;

        y = x - q * y;
        x = t;
    }

    if (x < 0)
        x += m0;

    return x;
}

// ------------------------------------------------------------
// Secure random int using Windows CryptoAPI
// ------------------------------------------------------------
int secureRandomInt(int maxValue)
{
    if (maxValue <= 0) return 0;

    HCRYPTPROV hProvider = 0;
    if (!CryptAcquireContext(&hProvider, NULL, NULL,
        PROV_RSA_FULL, CRYPT_VERIFYCONTEXT)) {
        return 0;
    }

    DWORD value = 0;
    CryptGenRandom(hProvider, sizeof(value), (BYTE*)&value);
    CryptReleaseContext(hProvider, 0);

    return static_cast<int>(value % maxValue);
}

// ------------------------------------------------------------
// Miller–Rabin primality test (deterministic for 64-bit)
// ------------------------------------------------------------
static bool isPrimeMR(unsigned long long n)
{
    if (n < 2) return false;
    if ((n & 1ULL) == 0ULL) return (n == 2);

    // write n-1 = d * 2^s
    unsigned long long d = n - 1;
    int s = 0;
    while ((d & 1ULL) == 0ULL) {
        d >>= 1;
        ++s;
    }

    static const unsigned long long testPrimes[] = {
        2ULL, 325ULL, 9375ULL, 28178ULL, 450775ULL, 9780504ULL,
        1795265022ULL
    };

    for (unsigned long long a : testPrimes) {
        if (a % n == 0ULL) continue;

        unsigned long long x = modexp(a, d, n);
        if (x == 1ULL || x == n - 1) continue;

        bool composite = true;
        for (int r = 1; r < s; ++r) {
            x = mulmod(x, x, n);
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite) return false;
    }

    return true;
}

// ------------------------------------------------------------
// Generate 16-bit prime > 10000 from video bytes + offset
// ------------------------------------------------------------
unsigned long long generatePrime16(const std::vector<unsigned char>& rnd,
    int offset)
{
    if (rnd.size() < 2) {
        std::cerr << "[ERROR] Not enough random bytes for generatePrime16.\n";
        return 0;
    }

    if (offset < 0 || offset + 1 >= static_cast<int>(rnd.size())) {
        offset = secureRandomInt(static_cast<int>(rnd.size()) - 1);
        if (offset == static_cast<int>(rnd.size()) - 1)
            offset--;  // ensure offset+1 is valid
    }

    // Build a 16-bit value from two bytes
    unsigned long long p =
        (static_cast<unsigned long long>(rnd[offset]) << 8) |
        static_cast<unsigned long long>(rnd[offset + 1]);

    // Mix in some extra entropy so even same (rnd, offset) can differ
    p ^= static_cast<unsigned long long>(secureRandomInt(0x7FFFFFFF));

    // Map into [MIN_PRIME, MAX_16]
    const unsigned long long MIN_PRIME = 10001ULL;
    const unsigned long long MAX_16 = 65535ULL;
    const unsigned long long SPAN = MAX_16 - MIN_PRIME + 1ULL;

    p = MIN_PRIME + (p % SPAN);  // uniform in that range
    if ((p & 1ULL) == 0ULL)
        ++p;  // ensure odd; still in range because MAX_16 is odd

    while (true) {
        if (isPrimeMR(p))
            return p;

        p += 2;              // next odd
        if (p > MAX_16)      // wrap around within range
            p = MIN_PRIME | 1ULL;
    }
}
