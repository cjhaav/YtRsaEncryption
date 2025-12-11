#ifndef COMPUTATION_H
#define COMPUTATION_H

#include <vector>
#include <string>

unsigned long long mulmod(unsigned long long a,
    unsigned long long b,
    unsigned long long mod);
unsigned long long modexp(unsigned long long base,
    unsigned long long exp,
    unsigned long long mod);
long long modInverse(long long a, long long m);
int secureRandomInt(int maxValue);
unsigned long long generatePrime16(const std::vector<unsigned char>& rnd, int offset);

#endif // !COMPUTATION_H