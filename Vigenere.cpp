#include "Vigenere.h"
#include <stdexcept>
using namespace std;

#define ENCODE 1
#define DECODE -1

static void checkInput(const string& text, const string& key) {

    // check if the key is empty
    if (key.empty()) {
        throw invalid_argument("Empty key");
    }

    // vheck if the key contains only uppercase letters
    for (char letter : key) {
        if (letter < 'A' || letter > 'Z') {
            throw invalid_argument("Invalid key");
        }
    }

    // check if the text contains only uppercase letters and spaces
    for (char letter : text) {
        if ((letter < 'A' || letter > 'Z') && letter != ' ') {
            throw invalid_argument("Invalid text");
        }
    }
}

static string vigenereProcess(const string& text, const string& key, int mode) {

    checkInput(text, key);

    string result;
    size_t keyIndex = 0;

    for (char letter : text) {

        if (letter == ' ') {
            result += ' ';
        }
        else {
            // calculate the shift using the repeating key
            int shift = key[keyIndex % key.size()] - 'A';

            // convert the letter into a number
            int position = letter - 'A';

            // calculate the position depending on the mode
            int newPosition = (position + mode * shift + 26) % 26;

            // convert the number back into a letter
            result += char('A' + newPosition);

            keyIndex++;
        }
    }

    return result;
}

string vigenereEncode(const string& text, const string& key) {
    return vigenereProcess(text, key, ENCODE);
}

string vigenereDecode(const string& text, const string& key) {
    return vigenereProcess(text, key, DECODE);
}