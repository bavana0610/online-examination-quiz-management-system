#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "common.h"

/* Compares a student's answer with the correct answer. */
int evaluateAnswer(const Question *question, const char *answer)
{
    char choice;

    if (answer == NULL || answer[0] == '\0') {
        return 0;
    }

    choice = (char)toupper((unsigned char)answer[0]);

    if (question->type == QUESTION_MCQ) {
        return (choice >= 'A' && choice <= 'D' &&
                choice - 'A' == question->correct.mcqAnswer);
    }

    return ((choice == 'T' && question->correct.trueFalseAnswer == 1) ||
            (choice == 'F' && question->correct.trueFalseAnswer == 0));
}

/* Evaluates every answer using array pointers and returns the total score. */
int calculateScore(const Question questions[], int count,
                   char answers[][ANSWER_LEN], int scores[])
{
    auto int total = 0; /* auto: temporary score variable */
    register int i;     /* register: question iteration */

    for (i = 0; i < count; i++) {
        scores[i] = evaluateAnswer(&questions[i], answers[i]);
        total += scores[i];
    }
    return total;
}

/* Assigns a grade based on the calculated percentage. */
void determineGrade(ExamResult *result)
{
    if (result->percentage >= 90.0f) {
        strcpy(result->grade, "A");
    } else if (result->percentage >= 75.0f) {
        strcpy(result->grade, "B");
    } else if (result->percentage >= 60.0f) {
        strcpy(result->grade, "C");
    } else if (result->percentage >= examPassPercentage) {
        strcpy(result->grade, "D");
    } else {
        strcpy(result->grade, "Needs practice");
    }
}

/* Student examination workflow: load, display, evaluate and save. */
void conductExam(void)
{
    Question questions[MAX_QUESTIONS];
    Student student;
    StudentResponse response;
    ExamResult result;
    char answers[MAX_QUESTIONS][ANSWER_LEN] = {{0}};
    int scores[MAX_QUESTIONS] = {0};
    int count, i;
    static int attemptCount = 0; /* static: retains value between calls */

    count = loadQuestions(questions);
    if (count == 0) {
        printf("No questions available. Ask the admin to add questions first.\n");
        return;
    }

    readLine("Enter student name: ", student.name, sizeof(student.name));
    student.studentId = readInteger("Enter student ID: ", 1, 999999999);

    attemptCount++;
    printf("\nExam started. Session attempt number: %d\n", attemptCount);

    memset(&response, 0, sizeof(response));
    response.studentId = student.studentId;
    snprintf(response.studentName, sizeof(response.studentName), "%s", student.name);
    response.answerCount = count;

    for (i = 0; i < count; i++) {
        displayQuestion(&questions[i], i + 1);

        while (1) {
            readLine("", answers[i], sizeof(answers[i]));
            if (strlen(answers[i]) == 1) {
                answers[i][0] = (char)toupper((unsigned char)answers[i][0]);

                if ((questions[i].type == QUESTION_MCQ &&
                     answers[i][0] >= 'A' && answers[i][0] <= 'D') ||
                    (questions[i].type == QUESTION_TRUE_FALSE &&
                     (answers[i][0] == 'T' || answers[i][0] == 'F'))) {
                    break;
                }
            }

            if (questions[i].type == QUESTION_MCQ) {
                printf("Enter A, B, C or D: ");
            } else {
                printf("Enter T or F: ");
            }
        }

        snprintf(response.answers[i], ANSWER_LEN, "%s", answers[i]);
    }

    result.score = calculateScore(questions, count, answers, scores);
    result.studentId = student.studentId;
    snprintf(result.studentName, sizeof(result.studentName), "%s", student.name);
    result.totalQuestions = count;
    result.percentage = (count > 0) ?
        (100.0f * (float)result.score / (float)count) : 0.0f;

    determineGrade(&result);
    saveResponse(&response);
    saveResult(&result);
    displayResult(&student, &result);
}
