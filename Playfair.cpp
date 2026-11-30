#include "Playfair.h"
#include <stdexcept>
using namespace std;

#define ENCODE 1
#define DECODE -1

const int SIZE = 5;
const string PLAYFAIR_ALPHABET = "ABCDEFGHIKLMNOPQRSTUVWXYZ";

static char normalizeLetter(char letter) {

    if (letter >= 'a' && letter <= 'z') {
        letter = char(letter - 'a' + 'A');
    }

    if (letter == 'J') {
        letter = 'I';
    }

    if (letter >= 'A' && letter <= 'Z') {
        return letter;
    }

    return '\0';
}

static void createMatrix(const string& key, char matrix[SIZE][SIZE]) {

    bool used[26] = {};
    int position = 0;

    string letters = key + PLAYFAIR_ALPHABET;

    for (char character : letters) {

        char letter = normalizeLetter(character);

        if (letter == '\0') {
            continue;
        }

        int index = letter - 'A';

        if (!used[index]) {

            int row = position / SIZE;
            int column = position % SIZE;

            matrix[row][column] = letter;

            used[index] = true;
            position++;
        }
    }
}

static string normalizeMessage(const string& text,
                               vector<int>& spaces) {

    string result;
    int position = 0;

    spaces.clear();

    for (char character : text) {

        if (character == ' ') {
            spaces.push_back(position);
            position++;
        }
        else {
            char letter = normalizeLetter(character);

            if (letter != '\0') {
                result += letter;
                position++;
            }
        }
    }

    return result;
}

static string prepareMessage(const string& text, vector<bool>& fillers) {

    string result;

    fillers.clear();

    for (size_t i = 0; i < text.size();) {

        char firstLetter = text[i];

        result += firstLetter;
        fillers.push_back(false);

        // check for a missing second letter or repeated letters
        if (i + 1 == text.size() || firstLetter == text[i + 1]) {

            // Q if the first letter is already X
            if (firstLetter == 'X') {
                result += 'Q';
            }
            else {
                result += 'X';
            }

            fillers.push_back(true);

            i++;
        }
        else {
            result += text[i + 1];
            fillers.push_back(false);

            i += 2;
        }
    }

    return result;
}

static int findPosition(const char matrix[SIZE][SIZE], char letter) {

    for (int row = 0; row < SIZE; row++) {

        for (int column = 0; column < SIZE; column++) {

            if (matrix[row][column] == letter) {
                return row * SIZE + column;
            }
        }
    }

    return -1;
}

static string playfairProcess(const string& text, const char matrix[SIZE][SIZE], int mode) {

    // check if the message contains complete pairs
    if (text.size() % 2 != 0) {
        throw invalid_argument("Invalid length");
    }

    // check if the selected mode is valid
    if (mode != ENCODE && mode != DECODE) {
        throw invalid_argument("Invalid mode");
    }

    string result;

    for (size_t i = 0; i < text.size(); i += 2) {

        int firstPosition = findPosition(matrix, text[i]);
        int secondPosition = findPosition(matrix, text[i + 1]);

        // check if both letters exist in the matrix
        if (firstPosition == -1 || secondPosition == -1) {
            throw invalid_argument("Invalid letter");
        }

        int firstRow = firstPosition / SIZE;
        int firstColumn = firstPosition % SIZE;

        int secondRow = secondPosition / SIZE;
        int secondColumn = secondPosition % SIZE;

        if (firstRow == secondRow) {

            int newFirstColumn = (firstColumn + mode + SIZE) % SIZE;
            int newSecondColumn = (secondColumn + mode + SIZE) % SIZE;

            result += matrix[firstRow][newFirstColumn];
            result += matrix[secondRow][newSecondColumn];
        }

        else if (firstColumn == secondColumn) {

            int newFirstRow = (firstRow + mode + SIZE) % SIZE;
            int newSecondRow = (secondRow + mode + SIZE) % SIZE;

            result += matrix[newFirstRow][firstColumn];
            result += matrix[newSecondRow][secondColumn];
        }

        else {
            result += matrix[firstRow][secondColumn];
            result += matrix[secondRow][firstColumn];
        }
    }

    return result;
}

static string restoreMessage(const string& text, const PlayfairInfo& info) {

    if (text.size() != info.is_filler.size()) {
        throw invalid_argument("Invalid filler information");
    }

    string result;
    size_t spaceIndex = 0;

    for (size_t i = 0; i < text.size(); i++) {

        if (info.is_filler[i]) {
            continue;
        }

        // restore spaces before adding the next letter
        while (spaceIndex < info.space_positions.size() &&
               info.space_positions[spaceIndex] ==
               static_cast<int>(result.size())) {

            result += ' ';
            spaceIndex++;
        }

        result += text[i];
    }

    // restore remaining spaces at the end
    while (spaceIndex < info.space_positions.size()) {

        if (info.space_positions[spaceIndex] !=
            static_cast<int>(result.size())) {

            throw invalid_argument("Invalid space information");
        }

        result += ' ';
        spaceIndex++;
    }

    return result;
}

string playfairEncode(const string& text, const string& key, PlayfairInfo& info) {

    char matrix[SIZE][SIZE];

    createMatrix(key, matrix);

    string normalized = normalizeMessage(text, info.space_positions);
    string prepared = prepareMessage(normalized, info.is_filler);

    return playfairProcess(prepared, matrix, ENCODE);
}

string playfairDecode(const string& text, const string& key, const PlayfairInfo& info) {

    char matrix[SIZE][SIZE];

    createMatrix(key, matrix);

    string decoded = playfairProcess(text, matrix, DECODE);

    return restoreMessage(decoded, info);
}