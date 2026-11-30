#include <iostream>
#include <string>
#include <stdexcept>
#include "Person.h"
#include "DiffieHellman.h"
using namespace std;

static bool normalizeMessage(string& text) {

    if (text.empty() || text.size() > 200) {
        return false;
    }

    bool hasLetter = false;

    for (char& letter : text) {

        if (letter >= 'a' && letter <= 'z') {
            letter = char(letter - 'a' + 'A');
        }

        if (letter >= 'A' && letter <= 'Z') {
            hasLetter = true;
        }
        else if (letter != ' ') {
            return false;
        }
    }

    return hasLetter;
}

// Read a menu choice between 0 and the maximum value
static int readChoice(int maximum) {

    string input;

    while (getline(cin, input)) {

        if (input.size() == 1) {
            int choice = input[0] - '0';

            if (choice >= 0 && choice <= maximum) {
                return choice;
            }
        }

        cout << "Invalid choice. Try again: ";
    }

    return 0;
}

// send an encoded message from one person to the other
static void deliverMessage(const Person& sender, const Person& receiver, int method, const string& text) {

    Message packet = sender.sendMessage(method, text);
    string decoded = receiver.receiveMessage(packet);

    cout << "\n" << sender.getName() << " sends: " << text << endl;
    cout << "Encoded message: " << packet.ciphertext << endl;
    cout << receiver.getName() << " receives: " << decoded << endl;
}

int main() {

    // two people with different private keys
    Tina tina(6);
    Andris andris(15);

    exchangeKeys(tina, andris);

    cout << "=== Encrypted Messenger ===" << endl;
    cout << "N: " << N << endl;
    cout << "G: " << G << endl;

    cout << "Tina's public key: " << tina.getPublicKey() << endl;
    cout << "Andris's public key: " << andris.getPublicKey() << endl;

    cout << "Tina's shared key: " << tina.getSharedKey() << endl;
    cout << "Andris's shared key: " << andris.getSharedKey() << endl;

    while (true) {

        cout << "\n1 Tina sends to Andris" << endl;
        cout << "2 Andris sends to Tina" << endl;
        cout << "3 Exit" << endl;
        cout << "Enter a single number (1-3): ";

        int sender = readChoice(2);

        if (sender == 0) {
            break;
        }

        cout << "\n1 Group Substitution" << endl;
        cout << "2 Vigenere" << endl;
        cout << "3 Playfair" << endl;
        cout << "4 Back" << endl;
        cout << "Enter a single number (1-4): ";

        int method = readChoice(3);

        if (method == 0) {
            continue;
        }

        string text;
        cout << "Enter message: ";

        if (!getline(cin, text)) {
            break;
        }

        if (!normalizeMessage(text)) {
            cout << "Use 1-200 characters, letters and spaces only, with at least one letter." << endl;
            continue;
        }

        if (method == PLAYFAIR) {
            cout << "Note: Playfair converts J to I." << endl;
        }

        try {
            if (sender == 1) {
                deliverMessage(tina, andris, method, text);
            }
            else {
                deliverMessage(andris, tina, method, text);
            }
        }
        catch (const exception& error) {
            cout << "Error: " << error.what() << endl;
        }
    }

    cout << "Program ended." << endl;

    return 0;
}
