#include "Person.h"
#include "GroupSubstitution.h"
#include "Vigenere.h"
#include "Playfair.h"
#include "DiffieHellman.h"
#include <stdexcept>
using namespace std;

static const string SECRET_KEY = "CYBERSECURITY";

Person::Person(string personName, int secret) {

    int minSecret = 2;
    int maxSecret = N - 2;

    // check if the private key is valid
    if (secret < minSecret || secret > maxSecret) {
        throw invalid_argument("Invalid private key");
    }

    name = personName;
    privateKey = secret;
    publicKey = modPower(G, privateKey, N);
    sharedKey = 0;
}

string Person::getName() const {
    return name;
}

int Person::getPublicKey() const {
    return publicKey;
}

int Person::getSharedKey() const {
    return sharedKey;
}

// Receive the other participant's public key
void Person::receivePublicKey(int otherPublicKey) {

    // Check if the public key is valid
    if (otherPublicKey < 1 || otherPublicKey >= N) {
        throw invalid_argument("Invalid public key");
    }

    sharedKey = modPower(otherPublicKey, privateKey, N);
}

Message Person::sendMessage(int method, const string& text) const {

    // Vigenere requires a shared key
    if (method == VIGENERE && sharedKey == 0) {
        throw logic_error("Exchange keys first");
    }

    Message packet{};

    packet.method = method;

    switch (method) {

        case GROUP_SUBSTITUTION:
            packet.ciphertext = groupEncode(text);
            break;

        case VIGENERE:
            packet.ciphertext =
                vigenereEncode(text, makeVigenereKey(sharedKey));
            break;

        case PLAYFAIR:
            packet.ciphertext =
                playfairEncode(text, SECRET_KEY, packet.playfairInfo);
            break;

        default:
            throw invalid_argument("Unknown method");
    }

    return packet;
}

string Person::receiveMessage(const Message& packet) const {

    // Vigenere requires a shared key
    if (packet.method == VIGENERE && sharedKey == 0) {
        throw logic_error("Exchange keys first");
    }

    switch (packet.method) {

        case GROUP_SUBSTITUTION:
            return groupDecode(packet.ciphertext);

        case VIGENERE:
            return vigenereDecode(
                packet.ciphertext, makeVigenereKey(sharedKey));

        case PLAYFAIR:
            return playfairDecode(
                packet.ciphertext, SECRET_KEY, packet.playfairInfo);

        default:
            throw invalid_argument("Unknown method");
    }
}

Tina::Tina(int secret) : Person("Tina", secret) {
}

Andris::Andris(int secret) : Person("Andris", secret) {
}

void exchangeKeys(Tina& tina, Andris& andris) {

    tina.receivePublicKey(andris.getPublicKey());
    andris.receivePublicKey(tina.getPublicKey());
}