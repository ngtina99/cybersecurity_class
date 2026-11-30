#include "GroupSubstitution.h"
#include <stdexcept>
using namespace std;

// example string from the slide
const string alphabet = "AZBYCXDWEVFUGTHSIRJQKPLOM N";

string groupEncode(const string& text) {
    string result;

    for (char letter : text) {

        size_t position = alphabet.find(letter);

        if (position == string::npos) {
            throw invalid_argument("Invalid letter");
        }

        int row = position / 9;
        int firstColumn = (position / 3) % 3;
        int secondColumn = position % 3;

        result += char('A' + row);
        result += char('A' + firstColumn);
        result += char('A' + secondColumn);
    }

    return result;
}

string groupDecode(const string& text) {

    // check if the text contains 3 letter
    if (text.size() % 3 != 0) {
        throw invalid_argument("Invalid length");
    }

    // check if the text contains only A, B and C
	for (char letter : text) {
		if (letter != 'A' && letter != 'B' && letter != 'C') {
			throw invalid_argument("Invalid characters");
		}
	}


    string result;

    for (size_t i = 0; i < text.size(); i += 3) {

        int row = text[i] - 'A';
        int firstColumn = text[i + 1] - 'A';
        int secondColumn = text[i + 2] - 'A';

        int position = row * 9 + firstColumn * 3 + secondColumn;

        result += alphabet[position];
    }

    return result;
}
