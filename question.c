#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "common.h"

/* Writes one question to the question data file. */
int saveQuestion(const Question *question)
{
    FILE *fp = fopen(QUESTION_FILE, "ab");
    int success;

    if (fp == NULL) {
        printf("Error: cannot open the question file.\n");
        return 0;
    }

    success = (fwrite(question, sizeof(Question), 1, fp) == 1);
    fclose(fp);
    return success;
}

/* Loads questions saved by the administrator into an array. */
int loadQuestions(Question questions[])
{
    FILE *fp = fopen(QUESTION_FILE, "rb");
    int count = 0;

    if (fp == NULL) {
        return 0;
    }

    while (count < totalQuestionsLimit &&
           fread(&questions[count], sizeof(Question), 1, fp) == 1) {
        count++;
    }

    fclose(fp);
    return count;
}

/* Displays one question and its answer choices. */
void displayQuestion(const Question *question, int number)
{
    int i;

    printf("\nQuestion %d: %s\n", number, question->text);

    if (question->type == QUESTION_MCQ) {
        for (i = 0; i < 4; i++) {
            printf("  %c) %s\n", 'A' + i, question->options[i]);
        }
        printf("Your answer (A/B/C/D): ");
    } else {
        printf("  T) True\n  F) False\n");
        printf("Your answer (T/F): ");
    }
}

/* Admin adds either a multiple-choice or a true/false question. */
void addQuestion(void)
{
    Question q;
    char answer[ANSWER_LEN];
    int i;

    memset(&q, 0, sizeof(q));
    q.type = readInteger("Question type (1 = MCQ, 2 = True/False): ", 1, 2);
    readLine("Enter the question: ", q.text, sizeof(q.text));

    if (q.type == QUESTION_MCQ) {
        for (i = 0; i < 4; i++) {
            char prompt[40];
            snprintf(prompt, sizeof(prompt), "Enter option %c: ", 'A' + i);
            readLine(prompt, q.options[i], sizeof(q.options[i]));
        }

        while (1) {
            readLine("Correct option (A/B/C/D): ", answer, sizeof(answer));
            if (strlen(answer) == 1) {
                answer[0] = (char)toupper((unsigned char)answer[0]);
                if (answer[0] >= 'A' && answer[0] <= 'D') {
                    q.correct.mcqAnswer = answer[0] - 'A';
                    break;
                }
            }
            printf("Please enter A, B, C or D.\n");
        }
    } else {
        while (1) {
            readLine("Correct answer (T/F): ", answer, sizeof(answer));
            if (strlen(answer) == 1) {
                answer[0] = (char)toupper((unsigned char)answer[0]);
                if (answer[0] == 'T' || answer[0] == 'F') {
                    q.correct.trueFalseAnswer = (answer[0] == 'T') ? 1 : 0;
                    break;
                }
            }
            printf("Please enter T or F.\n");
        }
    }

    if (saveQuestion(&q)) {
        printf("Question saved successfully.\n");
    } else {
        printf("Question could not be saved.\n");
    }
}
