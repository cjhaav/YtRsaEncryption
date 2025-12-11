#ifndef CRYPT_HPP
#define CRYPT_HPP

#include <vector>
#include <string>

std::vector<unsigned long long> encryptMessage(const std::string& msg, unsigned long long e, unsigned long long n);
std::string decryptMessage(const std::vector<unsigned long long>& blocks, unsigned long long d, unsigned long long n);

#endif // !CRYPT_HPP