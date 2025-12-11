#include <vector>
#include <string>

#include "Crypt.hpp"
#include "Computation.hpp"

std::vector<unsigned long long> encryptMessage(const std::string& msg, unsigned long long e, unsigned long long n) {
    std::vector<unsigned long long> out;
    for (char c : msg)
        out.push_back(modexp((unsigned long long)c, e, n));
    return out;
}

std::string decryptMessage(const std::vector<unsigned long long>& blocks, unsigned long long d, unsigned long long n) {
    std::string msg;
    for (auto b : blocks)
        msg.push_back((char)modexp(b, d, n));
    return msg;
}