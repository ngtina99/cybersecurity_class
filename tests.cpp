#include <iostream>
#include <string>
#include <stdexcept>
#include "Person.h"
#include "GroupSubstitution.h"
#include "Vigenere.h"
#include "Playfair.h"
#include "DiffieHellman.h"
using namespace std;

const string RESET = "\033[0m";
const string CYAN = "\033[36m";
const string GREEN = "\033[32m";
const string RED = "\033[31m";

static void showSection(const string& title) {
    cout << CYAN << "\n--- " << title << " ---" << RESET << endl;
}

static void checkTest(bool passed, const string& name, int& failures, int& total) {

    total++;

    if (passed) {
        cout << GREEN << "[PASS] " << RESET << name << endl;
    }
    else {
        cout << RED << "[FAIL] " << RESET << name << endl;
        failures++;
    }
}

// check communication in one direction
static bool testMessage(const Person& sender, const Person& receiver,
                        int method, const string& text) {

    Message packet = sender.sendMessage(method, text);
    string decoded = receiver.receiveMessage(packet);

    return decoded == text;
}

int main() {

    int failures = 0;
    int total = 0;

    cout << CYAN << "TESTS:" << RESET << endl;

    showSection("Mission 1: Crack the group code");

    // Group Substitution
    checkTest(groupEncode("TITOK") == "BBBBCBBBBCBCCAC",
              "Group encoding", failures, total);
    checkTest(groupDecode("BBBBCBBBBCBCCAC") == "TITOK",
              "Group decoding", failures, total);

    showSection("Mission 2: Master the secret key");

    // Vigenere
    checkTest(vigenereEncode("HELLO", "KEY") == "RIJVS",
              "Vigenere encoding", failures, total);
    checkTest(vigenereDecode("RIJVS", "KEY") == "HELLO",
              "Vigenere decoding", failures, total);

    showSection("Mission 3: Unlock the matrix");

    // Playfair
    PlayfairInfo info;
    string text = "HIDE THE GOLD IN THE TREE STUMP";
    string key = "PLAYFAIR EXAMPLE";
    string encoded = playfairEncode(text, key, info);

    checkTest(encoded == "BMODZBXDNABEKUDMUIXMMOUVIF",
              "Playfair encoding", failures, total);
    checkTest(playfairDecode(encoded, key, info) == text,
              "Playfair decoding", failures, total);

    showSection("Mission 4: Secret handshake");

    // Diffie-Hellman key exchange
    Tina tina(6);
    Andris andris(15);
    exchangeKeys(tina, andris);

    checkTest(tina.getPublicKey() == 12 && andris.getPublicKey() == 15,
              "Diffie-Hellman public keys", failures, total);
    checkTest(tina.getSharedKey() == 13 && andris.getSharedKey() == 13,
              "Diffie-Hellman shared keys", failures, total);
    checkTest(tina.sendMessage(VIGENERE, "TITOK").ciphertext == "QPRDP",
              "Vigenere uses the shared key", failures, total);

    showSection("Mission 5: Deliver the messages");

    // all three methods in both directions
    int methods[] = {GROUP_SUBSTITUTION, VIGENERE, PLAYFAIR};
    string names[] = {"Group Substitution", "Vigenere", "Playfair"};

    for (int i = 0; i < 3; i++) {

        checkTest(testMessage(tina, andris, methods[i], "HELLO ANDRIS"),
                  names[i] + ": Tina to Andris", failures, total);
        checkTest(testMessage(andris, tina, methods[i], "HELLO TINA"),
                  names[i] + ": Andris to Tina", failures, total);
    }

    showSection("Mission 6: Tricky letters");

    // Playfair: repeated letters, fillers and spaces
    text = "  BALLOON XX  ";
    encoded = playfairEncode(text, key, info);
    checkTest(playfairDecode(encoded, key, info) == text,
              "Playfair fillers and spaces", failures, total);

    encoded = playfairEncode("JAZZ", key, info);
    checkTest(playfairDecode(encoded, key, info) == "IAZZ",
              "Playfair J to I conversion", failures, total);

    showSection("Mission 7: Reject bad input");

    // invalid input must be rejected
    bool rejected = false;

    try {
        groupDecode("AB");
    }
    catch (const invalid_argument&) {
        rejected = true;
    }

    checkTest(rejected, "Invalid group length", failures, total);

    rejected = false;

    try {
        vigenereEncode("HELLO", "");
    }
    catch (const invalid_argument&) {
        rejected = true;
    }

    checkTest(rejected, "Empty Vigenere key", failures, total);

    showSection("Bonus mission: Undercover messages");

    checkTest(testMessage(tina, andris, GROUP_SUBSTITUTION, "MEET AT THE CASTLE"),
              "Castle rendezvous", failures, total);
    checkTest(testMessage(andris, tina, VIGENERE, "THE PIZZA IS SECURE"),
              "Operation secret pizza", failures, total);
    checkTest(testMessage(tina, andris, PLAYFAIR, "MEET AT THE BALLOON FESTIVAL"),
              "Balloon festival and repeated letters", failures, total);

    // result
    cout << CYAN << "\n--------------------------------------------" << RESET << endl;
    cout << "Tests passed: " << total - failures << " / " << total << endl;
    if (failures == 0) {
        cout << GREEN << "All tests passed!" << RESET << endl;
        return 0;
    }

    cout << RED << "Failed tests: " << failures << RESET << endl;
    return 1;
}
