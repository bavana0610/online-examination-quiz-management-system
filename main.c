#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"

/* Shared settings used by all modules (extern declarations are in common.h). */
int totalQuestionsLimit = MAX_QUESTIONS;
int examPassPercentage = 40;

/* Reads a complete line safely and removes the newline character. */
void readLine(const char *prompt, char *buffer, size_t size)
{
    size_t length;
    int ch;

    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }

    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0';
    } else {
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* discard extra input */
        }
    }
}

/* Accepts only an integer within the requested range. */
int readInteger(const char *prompt, int min, int max)
{
    char line[64];
    char *end;
    long value;

    while (1) {
        readLine(prompt, line, sizeof(line));
        value = strtol(line, &end, 10);

        if (line[0] != '\0' && *end == '\0' &&
            value >= min && value <= max) {
            return (int)value;
        }
        printf("Invalid input. Enter a number from %d to %d.\n", min, max);
    }
}

/* Displays the main menu. */
void showMenu(void)
{
    printf("\n============================================\n");
    printf("       ONLINE EXAMINATION AND QUIZ SYSTEM\n");
    printf("============================================\n");
    printf("1. Admin - Add a question\n");
    printf("2. Student - Attend examination\n");
    printf("3. View saved performance reports\n");
    printf("4. Exit\n");
}

/* Main program joins the four project modules. */
int main(void)
{
    int choice;

    do {
        showMenu();
        choice = readInteger("Enter your choice: ", 1, 4);

        switch (choice) {
            case 1:
                addQuestion();
                break;
            case 2:
                conductExam();
                break;
            case 3:
                viewSavedResults();
                break;
            case 4:
                printf("\nThank you for using the system!\n");
                break;
        }
    } while (choice != 4);

    return 0;
}
