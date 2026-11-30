#ifndef DIFFIE_HELLMAN_H
#define DIFFIE_HELLMAN_H

#include <string>

const int N = 23;
const int G = 17;

int modPower(int base, int exponent, int modulus);
std::string makeVigenereKey(int sharedKey);

#endif