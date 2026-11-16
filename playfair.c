
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define SIZE 5

#define SECRET_KEY "CYBERSECURITY"
#define MESSAGE "I am learning cybersecurity"

// Calculate sizes, including '\0'.
#define MESSAGE_SIZE (sizeof(MESSAGE))
#define SECRET_KEY_SIZE (sizeof(SECRET_KEY))

// Extra capacity for filler letters
#define BUFFER_SIZE (2 * MESSAGE_SIZE)

// Matrix: 5x5 = 25 letters, so I and J share a position.
const char ALPHABET[] = "ABCDEFGHIKLMNOPQRSTUVWXYZ";


// 1. Convert a character to an allowed letter.
char normalize(char letter) {

    // Convert lowercase letters to uppercase.
    letter = (char)toupper((unsigned char)letter);

    // Replace J with I.
    if (letter == 'J')
        letter = 'I';

    // Return the letter or ignore invalid characters.
    return (letter >= 'A' && letter <= 'Z') ? letter : '\0';
}


// 2. Create the 5x5 Playfair secret key matrix.
void create_matrix(const char *secret_key,
                   char matrix[SIZE][SIZE]) {

    // Track which letters have already been used.
    int used[26] = {0};

    // Count the letters added to the matrix.
    int n = 0;

    const char *sources[] = {secret_key, ALPHABET};

    // Add letters from the secret key first,
    // then add the remaining alphabet letters.
    for (int s = 0; s < 2; s++) {

        for (int i = 0; sources[s][i] != '\0'; i++) {

            char letter = normalize(sources[s][i]);

            // Add only valid and unused letters.
            if (letter != '\0' && !used[letter - 'A']) {

                used[letter - 'A'] = 1;

                // Division gives the row.
                // Modulo gives the column.
                matrix[n / SIZE][n % SIZE] = letter;

                n++;
            }
        }
    }
}


// 3. Normalize the message and save the positions of spaces.
void normalize_message(const char *message,
                       char *normalized_message,
                       int *space_positions,
                       int *space_count) {

    int j = 0;

    // Position in the message containing letters and spaces.
    int position = 0;

    *space_count = 0;

    for (int i = 0; message[i] != '\0'; i++) {

        if (message[i] == ' ') {

            // Save the position of the space
            // so we can restore it after decryption.
            space_positions[*space_count] = position;

            (*space_count)++;
            position++;

        } else {

            char letter = normalize(message[i]);

            // Copy only valid letters.
            if (letter != '\0') {

                normalized_message[j++] = letter;
                position++;
            }
        }
    }

    // End the message with a null terminator.
    normalized_message[j] = '\0';
}


// 4. Prepare the message in pairs.
// Record the positions of inserted filler letters.
void prepare_message(const char *normalized_message,
                     char *prepared_message,
                     int *is_filler) {

    int i = 0, j = 0;

    while (normalized_message[i] != '\0') {

        char first_letter = normalized_message[i];
        char second_letter = normalized_message[i + 1];

        // Copy the original letter.
        prepared_message[j] = first_letter;

        // 0 means this is an original letter.
        is_filler[j] = 0;

        j++;

        // If the letters are identical or
        // the last letter has no partner.
        if (second_letter == '\0' ||
            first_letter == second_letter) {

            // Insert X as a filler.
            // Use Q if the letter itself is X.
            prepared_message[j] =
                (first_letter == 'X') ? 'Q' : 'X';

            // 1 means this letter was inserted.
            is_filler[j] = 1;

            j++;

            // Move forward by one original letter.
            i++;

        } else {

            // The second letter is also original.
            prepared_message[j] = second_letter;
            is_filler[j] = 0;

            j++;

            // Both letters have been processed.
            i += 2;
        }
    }

    // End the prepared message.
    prepared_message[j] = '\0';
}


// 5. Find a letter's position in the matrix.
int find_position(char matrix[SIZE][SIZE], char letter) {

    for (int row = 0; row < SIZE; row++) {

        for (int column = 0; column < SIZE; column++) {

            if (matrix[row][column] == letter) {

                // Convert row and column to a single index.
                return row * SIZE + column;
            }
        }
    }

    // Return -1 if the letter was not found.
    return -1;
}


// 6. Encrypt or decrypt the message.
//
// direction =  1 -> encryption
// direction = -1 -> decryption
int transform(const char *message,
              char *output_message,
              char matrix[SIZE][SIZE],
              int direction) {

    size_t message_length = strlen(message);

    // The message must contain complete pairs.
    // The direction must be either 1 or -1.
    if (message_length % 2 != 0 ||
        (direction != 1 && direction != -1)) {

        return 0;
    }

    // Process two letters at a time.
    for (size_t i = 0; i < message_length; i += 2) {

        // Find the position of both letters.
        int first_position =
            find_position(matrix, message[i]);

        int second_position =
            find_position(matrix, message[i + 1]);

        // Check if both letters exist in the matrix.
        if (first_position == -1 ||
            second_position == -1) {

            return 0;
        }

        // Get the row and column of the first letter.
        int first_row = first_position / SIZE;
        int first_column = first_position % SIZE;

        // Get the row and column of the second letter.
        int second_row = second_position / SIZE;
        int second_column = second_position % SIZE;


        // RULE 1: Both letters are in the same row.
        if (first_row == second_row) {

            // Encryption: move right.
            // Decryption: move left.
            // Adding SIZE prevents negative indices.

            output_message[i] =
                matrix[first_row]
                [(first_column + direction + SIZE) % SIZE];

            output_message[i + 1] =
                matrix[second_row]
                [(second_column + direction + SIZE) % SIZE];
        }


        // RULE 2: Both letters are in the same column.
        else if (first_column == second_column) {

            // Encryption: move down.
            // Decryption: move up.

            output_message[i] =
                matrix[(first_row + direction + SIZE) % SIZE]
                [first_column];

            output_message[i + 1] =
                matrix[(second_row + direction + SIZE) % SIZE]
                [second_column];
        }


        // RULE 3: Letters form a rectangle.
        else {

            // Keep the rows but exchange the columns.
            // This rule is the same for encryption
            // and decryption.

            output_message[i] =
                matrix[first_row][second_column];

            output_message[i + 1] =
                matrix[second_row][first_column];
        }
    }

    // End the output message.
    output_message[message_length] = '\0';

    // Return 1 to indicate success.
    return 1;
}


// 7. Restore the original spaces and remove fillers.
void restore_message(const char *decrypted_message,
                     char *restored_message,
                     const int *space_positions,
                     int space_count,
                     const int *is_filler) {

    // Index in the restored message.
    int j = 0;

    // Index in the saved space positions.
    int space_index = 0;

    for (int i = 0; decrypted_message[i] != '\0'; i++) {

        // Skip X or Q letters inserted by the algorithm.
        if (is_filler[i] == 1) {
            continue;
        }

        // Restore spaces at their original positions.
        while (space_index < space_count &&
               space_positions[space_index] == j) {

            // ' ' is the ASCII space character (32).
            restored_message[j++] = ' ';

            space_index++;
        }

        // Copy the original decrypted letter.
        restored_message[j++] = decrypted_message[i];
    }

    // Restore any spaces at the end of the message.
    while (space_index < space_count) {

        restored_message[j++] = ' ';
        space_index++;
    }

    // End the restored message.
    restored_message[j] = '\0';
}


// 8. Program execution.
int main(void) {

    // Create a 5x5 matrix.
    char matrix[SIZE][SIZE];


    // Arrays for each stage of the algorithm.
    char normalized_message[MESSAGE_SIZE];

    // Extra capacity for inserted filler letters.
    char prepared_message[BUFFER_SIZE];
    char encrypted_message[BUFFER_SIZE];
    char decrypted_message[BUFFER_SIZE];

    // Final message with restored spaces.
    char restored_message[MESSAGE_SIZE];


    // Store the positions of spaces.
    int space_positions[MESSAGE_SIZE];

    // Count the total number of spaces.
    int space_count = 0;

    // Record which letters are inserted fillers.
    int is_filler[BUFFER_SIZE];


    // Generate the Playfair secret key matrix.
    create_matrix(SECRET_KEY, matrix);


    // Remove spaces and save their positions.
    normalize_message(MESSAGE, normalized_message,
                      space_positions, &space_count);


    // Prepare pairs and remember inserted fillers.
    prepare_message(normalized_message,
                    prepared_message, is_filler);


    // Print the Playfair matrix.
    printf("Playfair Matrix:\n");

    for (int row = 0; row < SIZE; row++) {

        for (int column = 0; column < SIZE; column++) {

            printf("%c ", matrix[row][column]);
        }

        printf("\n");
    }


    // Print the original message.
    printf("\nOriginal: %s\n", MESSAGE);


    // Print the saved positions of the spaces.
    printf("Space positions: ");

    for (int i = 0; i < space_count; i++) {

        printf("%d ", space_positions[i]);
    }

    printf("\n");


    // Print the prepared pairs.
    printf("Prepared: ");

    for (size_t i = 0;
         prepared_message[i] != '\0'; i += 2) {

        printf("%c%c ", prepared_message[i],
               prepared_message[i + 1]);
    }

    printf("\n");


    // Encrypt and decrypt the message.
    // 1 means encryption.
    // -1 means decryption.
    if (!transform(prepared_message,
                   encrypted_message, matrix, 1) ||

        !transform(encrypted_message,
                   decrypted_message, matrix, -1)) {

        fprintf(stderr, "Invalid cipher input.\n");

        return 1;
    }


    // Restore the spaces and remove inserted fillers.
    restore_message(decrypted_message, restored_message,
                    space_positions, space_count,
                    is_filler);


    // Display the encrypted message.
    printf("Encrypted: %s\n", encrypted_message);

    // Decrypted letters before restoring formatting.
    printf("Raw decrypted: %s\n", decrypted_message);

    // Final decrypted message with spaces.
    printf("Decrypted: %s\n", restored_message);


    // Program finished successfully.
    return 0;
}
