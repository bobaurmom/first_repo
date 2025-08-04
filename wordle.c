#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdbool.h>
#include <locale.h>

#define WORD_LENGTH 5
#define MAX_ATTEMPTS 6
#define DICTIONARY_SIZE 6000 


char **wordList = NULL;
int wordCount = 0;
static bool eliminated[26] = {0};
// Function to display instruction
void instructions() {
    printf("---------------------------");
    printf("\n💜\033[38;5;206m Welcome To Wordle.\033[0m💜\n");
    printf("📢-------------------------📢\n");
    printf("This is a word guessing game where you have to guess a 5-letter word.\n");
    printf("You have 6 attempts to guess the word.\n");
    printf("After each guess, letters will be marked as follows:\n");
    printf("\033[1;32m- Green\033[0m: Correct letter in the correct position\n");
    printf("\033[1;33m- Yellow\033[0m: Correct letter in the wrong position\n");
    printf("\033[1;37m- White\033[0m: Incorrect letter\n");
    printf("You can only use words from the dictionary.\n");
    printf("\033[1;31mNOTE\033[0m: NO BRAINROT WORDS EX(\033[1;31mGYATT\033[0m)\n");
    printf("Good luck have fun  ;)\n");
    printf("💜-------------------------💜\n");
}
//our dictionary is a list of words, each word is 5 letters long
//we load the dictionary from a file, each word on a new line
void freeDictionary() {
    for (int i = 0; i < wordCount; i++) {
        free(wordList[i]);
    }
    free(wordList);
}
// Function to load the dictionary from a file
int loadDictionary(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Could not open dictionary file!\n");
        return 0;
    }
    wordList = malloc(DICTIONARY_SIZE * sizeof(char*));
    wordCount = 0;
    char buffer[WORD_LENGTH + 16];
    while (fgets(buffer, sizeof(buffer), file)) {
        // Remove newline character if present
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }

        // Only add words of correct length
        if (strlen(buffer) == WORD_LENGTH) {
            wordList[wordCount] = malloc(WORD_LENGTH + 1);
            strcpy(wordList[wordCount], buffer);
            wordCount++;

            // Stop if dictionary size limit reached
            if (wordCount >= DICTIONARY_SIZE) {
                break;
            }
        }
    }
    fclose(file);
    return wordCount;
}
// Function to check if a guess is a valid or not
int isValidWord(const char *guess) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(guess, wordList[i]) == 0) {
            return 1;
        }
    }
    return 0;
}
void printFeedback(const char *guess, const char *target) {
    int used[WORD_LENGTH] = {0};
    char feedback[WORD_LENGTH + 1];
    // Initialize feedback array to '_' for all positions and null-terminate it
    for (int i = 0; i < WORD_LENGTH; i++) {
        feedback[i] = '_';
    }
    feedback[WORD_LENGTH] = '\0';
    // First pass: correct position
    for (int i = 0; i < WORD_LENGTH; i++) {
        if (guess[i] == target[i]) {
            feedback[i] = 'O';
            used[i] = 1;
        }
    }
    // Second pass: correct letter, wrong position
    for (int i = 0; i < WORD_LENGTH; i++) {
        if (feedback[i] == 'O') continue;
        for (int j = 0; j < WORD_LENGTH; j++) {
            if (!used[j] && guess[i] == target[j]) {
                feedback[i] = 'X';
                used[j] = 1;
                break;
            }
        }
    }
    // Print the color
    printf("Feedback: ");
    for (int i = 0; i < WORD_LENGTH; i++) {
        char ch = toupper(guess[i]);
        if (feedback[i] == 'O') {
            printf("\033[1;32m%c\033[0m", ch); // Green
        } else if (feedback[i] == 'X') {
            printf("\033[1;33m%c\033[0m", ch); // Yellow
        } else {
            printf("%c", ch); // White
        }
        printf(" ");
    }
    printf("\n");
}
// Track and print eliminated letters
void eliminatedletters(const char *guess, const char *target) {
    for (int i = 0; i < 5; i++) {
        // If letter is not in target at any position, mark as eliminated
        bool found = false;
        for (int j = 0; j < 5 ; j++) {
            if (guess[i] == target[j]) {
                found = true;
                break;
            }
        }
        if (!found) {
            eliminated[guess[i] - 'a'] = true;
        }
    }
    printf("Eliminated letters: ");
    for (int i = 0; i < 26; i++) {
        if (eliminated[i]) {
            printf("\033[1;31m%c\033[0m, ", 'a' + i);
        }
    }
    printf("\n");
}
// Function to start the game
// The game will randomly select a word from the dictionary and the player has to guess it
void startGame() {
    if (wordCount == 0) {
        printf("Dictionary not loaded!\n");
        return;
    }
    srand((unsigned int)time(NULL));
    int idx = rand() % wordCount;
    const char *target = wordList[idx];
    char guess[WORD_LENGTH + 16];
    // Initialize attempts counter
    int attempts = 0;
    printf("🩷\033[38;5;206m----------------------------\033[0m🩷\n");
    printf("Start guessing!!!\n");
    while (attempts < MAX_ATTEMPTS) {
        printf("Attempt %d/%d:\n", attempts + 1, MAX_ATTEMPTS);
        printf("Enter your guess (5 LETTERS): ");
        scanf("%5s", guess);
        // Lowercase input
        for (int i = 0; i < WORD_LENGTH; i++) guess[i] = tolower(guess[i]);
        guess[WORD_LENGTH] = '\0';
        if (strlen(guess) != WORD_LENGTH) {
            printf("Please enter a 5-LETTER word please 🥺\n");
            continue;
        }
        if (!isValidWord(guess)) {
            printf("please guess a real word okie?🥺\n");
            continue;
        }
        attempts++;
        if (strcmp(guess, target) == 0) {
            printf("\033[1;32m\nYou guessed it right! 🎉\n\033[0m");
            printf("good job! You guessed the word was: {\033[1;32m%s\033[0m} ,so smart☺️\n", target);
            return;
        }
        eliminatedletters(guess, target);
        printFeedback(guess, target);
        printf("\033[38;5;206m----------------------------\033[0m\n");
    }
    printf("\033[1;31mGAME OVER😢\033[0m\n");
    printf("It okie let try again The word was: \033[1;32m%s\033[0m🥹\n", target);
}
// Function to exit the game
void exitGame() {
    printf("Bye Bye <3\n");
    freeDictionary();
    exit(0);
}
// Main function to run the game
int main() {

    if (!loadDictionary("dictionary.txt")) {
        return 1;
    }
    printf("Select an option:\n");
    int running = 1;
    while (running) {
        printf("1. Start Normal Game\n");
        printf("2. Instructions\n");
        printf("3. Exit\n");
        printf("Your choice: ");
        // Get user input for choice
        int choice;
        if (scanf("%d",&choice) != 1) {
            printf("Please enter a number\n");
            int x;
            while ((x = getchar()) != '\n' &&x != EOF);
            continue;
        }
        switch (choice) {
            case 1:
                startGame();
                break;
            case 2:
                instructions();
                break;
            case 3:
                exitGame();
                break;
            default:
                printf("Pick a Valid choice please😁\n");
        }
    }
    freeDictionary();
    return 0;
}