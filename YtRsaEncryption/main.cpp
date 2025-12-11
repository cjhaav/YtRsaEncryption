#define NOMINMAX
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <limits>
#include <windows.h>
#include <wincrypt.h>
#include <cstdio>

#include "Computation.hpp"
#include "Video.hpp"
#include "Crypt.hpp"

#pragma comment(lib, "Advapi32.lib")

int main() {
    std::cout << "Enter YouTube URL to use as PRNG: ";
    std::string url;
    std::getline(std::cin, url);

    auto videoBytes = getVideoBytes(url);
    if (videoBytes.size() < 32) {
        std::cerr << "Not enough randomness from video.\n";
        return 1;
    }

    // Non-deterministic primes
    int offset1 = secureRandomInt(videoBytes.size() - 2);
    int offset2 = secureRandomInt(videoBytes.size() - 2);

    unsigned long long p = generatePrime16(videoBytes, offset1);
    unsigned long long q = generatePrime16(videoBytes, offset2);

    while (p == q) {
        std::cout << "[PRIME P = Q]" << std::endl;
        offset2 = secureRandomInt(videoBytes.size() - 2);
        q = generatePrime16(videoBytes, offset2);
    }

    // Small RSA exponent to avoid overflow
    unsigned long long e = 17;

    unsigned long long n = p * q;
    unsigned long long phi = (p - 1) * (q - 1);
    unsigned long long d = modInverse(e, phi);

    std::cout << "\n[KEYS GENERATED]\n";
    std::cout << "p = " << p << "\n";
    std::cout << "q = " << q << "\n";
    std::cout << "n = " << n << "\n";
    std::cout << "phi = " << phi << "\n";
    std::cout << "e = " << e << "\n";
    std::cout << "d = " << d << "\n\n";

    // Encrypt message
    std::cout << "Enter a message to encrypt: ";
    std::string msg;
    std::getline(std::cin, msg);

    auto encrypted = encryptMessage(msg, e, n);

    std::cout << "\nEncrypted blocks:\n";
    for (auto v : encrypted)
        std::cout << v << " ";
    std::cout << "\n\n";

    // Decrypt encrypted blocks
    std::cout << "Enter encrypted blocks separated by spaces:\n";

    std::string blockLine;
    std::getline(std::cin, blockLine);

    std::vector<unsigned long long> userBlocks;
    std::stringstream ss(blockLine);
    unsigned long long x;

    while (ss >> x)
        userBlocks.push_back(x);

    std::string decrypted = decryptMessage(userBlocks, d, n);

    std::cout << "\nDecrypted message:\n" << decrypted << "\n";

    return 0;
}