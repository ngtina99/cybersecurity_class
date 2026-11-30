#ifndef PERSON_H
#define PERSON_H

#include <string>
#include "Playfair.h"

#define GROUP_SUBSTITUTION 1
#define VIGENERE 2
#define PLAYFAIR 3

struct Message {
    int method;
    std::string ciphertext;
    PlayfairInfo playfairInfo;
};

class Person {

private:
    std::string name;
    int privateKey;
    int publicKey;
    int sharedKey;

public:
    Person(std::string personName, int secret);

    std::string getName() const;
    int getPublicKey() const;
    int getSharedKey() const;

    void receivePublicKey(int otherPublicKey);

    Message sendMessage(int method, const std::string& text) const;
    std::string receiveMessage(const Message& packet) const;
};

class Tina : public Person {

public:
    Tina(int secret);
};

class Andris : public Person {

public:
    Andris(int secret);
};

void exchangeKeys(Tina& tina, Andris& andris);

#endif
