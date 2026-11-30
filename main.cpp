
#include <iostream>
#include <string>
#include <stdexcept>
#include <random>

#include "Person.h"
#include "DiffieHellman.h"

using namespace std;

// terminal colors
const string RESET = "\033[0m";
const string CYAN = "\033[36m";
const string GREEN = "\033[32m";
const string YELLOW = "\033[33m";
const string RED = "\033[31m";
const string PINK = "\033[35m";
const string BLUE = "\033[34m";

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

static int readChoice(int maximum) {

    string input;

    while (getline(cin, input)) {

        if (input.size() == 1) {
            int choice = input[0] - '0';

            if (choice >= 1 && choice <= maximum) {
                return choice;
            }
        }

        cout << RED << "Invalid choice. Try again: " << RESET;
    }

    return 0;
}

static void deliverMessage(const Person& sender, const Person& receiver,
                           int method, const string& text) {

    Message packet = sender.sendMessage(method, text);
    string decoded = receiver.receiveMessage(packet);

    cout << CYAN << "\n========== SECRET MESSAGE ==========" << RESET << endl;
    cout << PINK << sender.getName() << " sends: " << RESET << text << endl;
    cout << YELLOW << "Encoded message: " << RESET << packet.ciphertext << endl;
    cout << GREEN << receiver.getName() << " receives: " << RESET << decoded << endl;
    cout << CYAN << "====================================" << RESET << endl;
}

int main() {

	// generate random private keys
	random_device rd;

	// private keys between 2 and N - 2
	uniform_int_distribution<int> distribution(2, N - 2);

	int tinaSecret = distribution(rd);
	int andrisSecret = distribution(rd);

	// make sure the private keys are different
	while (tinaSecret == andrisSecret) {
		andrisSecret = distribution(rd);
	}

	// create two people
	Tina tina(tinaSecret);
	Andris andris(andrisSecret);

	exchangeKeys(tina, andris);

    cout << CYAN << "MESSENGER:" << RESET << endl;

    cout << BLUE << "\n--- Diffie-Hellman Key Exchange ---" << RESET << endl;
    cout << "N: " << N << endl;
    cout << "G: " << G << endl;

    cout << "Tina's public key: " << tina.getPublicKey() << endl;
    cout << "Andris's public key: " << andris.getPublicKey() << endl;

    cout << GREEN << "Tina's shared key: " << tina.getSharedKey() << endl;
    cout << "Andris's shared key: " << andris.getSharedKey() << RESET << endl;

    if (tina.getSharedKey() == andris.getSharedKey()) {
        cout << GREEN << "[OK] Key exchange successful!" << RESET << endl;
    }
    else {
        cout << RED << "[ERROR] Key exchange failed." << RESET << endl;
        return 1;
    }

    while (true) {

        cout << CYAN << "\n--- Choose sender ---" << RESET << endl;
        cout << "1. Tina sends to Andris" << endl;
        cout << "2. Andris sends to Tina" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter a single number (1-3): ";

        int sender = readChoice(3);

        if (sender == 3 || sender == 0) {
            break;
        }

        cout << CYAN << "\n--- Choose encryption method ---" << RESET << endl;
        cout << "1. Group Substitution" << endl;
        cout << "2. Vigenere" << endl;
        cout << "3. Playfair" << endl;
        cout << "4. Back" << endl;
        cout << "Enter a single number (1-4): ";

        int method = readChoice(4);

        if (method == 0) {
            break;
        }

        if (method == 4) {
            continue;
        }

        string text;
        cout << "Enter message: ";

        if (!getline(cin, text)) {
            break;
        }

        if (!normalizeMessage(text)) {
            cout << RED << "Use 1-200 characters, letters and spaces only, with at least one letter." << RESET << endl;
            continue;
        }

        if (method == PLAYFAIR) {
            cout << YELLOW << "Note: Playfair converts J to I." << RESET << endl;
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
            cout << RED << "Error: " << error.what() << RESET << endl;
        }
    }

    cout << CYAN << "\nMessenger closed. Goodbye!" << RESET << endl;

    return 0;
}
