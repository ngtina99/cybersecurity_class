#ifndef VIGENERE_H
#define VIGENERE_H

#include <string>

std::string vigenereEncode(const std::string& text, const std::string& key);
std::string vigenereDecode(const std::string& text, const std::string& key);

#endif