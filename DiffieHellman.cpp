#include "DiffieHellman.h"
using namespace std;

int modPower(int base, int exponent, int modulus) {

    int result = 1;

    for (int i = 0; i < exponent; i++) {
        result = (result * base) % modulus;
    }

    return result;
}

string makeVigenereKey(int sharedKey) {

    string key = "KULCS";

    for (char& letter : key) {

        int position = letter - 'A';

        int newPosition = (position + sharedKey) % 26;

        letter = char('A' + newPosition);
    }

    return key;
}
