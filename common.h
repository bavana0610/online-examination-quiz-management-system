#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>

#define MAX_QUESTIONS 50
#define MAX_TEXT 256
#define MAX_OPTION 120
#define MAX_NAME 100
#define ANSWER_LEN 10

#define QUESTION_FILE "questions.dat"
#define RESPONSE_FILE "responses.dat"
#define RESULT_FILE "results.dat"

#define QUESTION_MCQ 1
#define QUESTION_TRUE_FALSE 2

/* Shared examination settings: defined in main.c and declared with extern. */
extern int totalQuestionsLimit;
extern int examPassPercentage;

/* Union stores one of two alternative answer formats. */
typedef union {
    int mcqAnswer;       /* 0 = A, 1 = B, 2 = C, 3 = D */
    int trueFalseAnswer; /* 1 = True, 0 = False */
} CorrectAnswer;

typedef struct {
    int type;
    char text[MAX_TEXT];
    char options[4][MAX_OPTION];
    CorrectAnswer correct;
} Question;

typedef struct {
    char name[MAX_NAME];
    int studentId;
} Student;

typedef struct {
    int studentId;
    char studentName[MAX_NAME];
    int totalQuestions;
    int score;
    float percentage;
    char grade[24];
} ExamResult;

typedef struct {
    int studentId;
    char studentName[MAX_NAME];
    int answerCount;
    char answers[MAX_QUESTIONS][ANSWER_LEN];
} StudentResponse;

/* main.c: input and menu module */
void readLine(const char *prompt, char *buffer, size_t size);
int readInteger(const char *prompt, int min, int max);
void showMenu(void);

/* question.c: question management module */
void addQuestion(void);
int loadQuestions(Question questions[]);
void displayQuestion(const Question *question, int number);
int saveQuestion(const Question *question);

/* exam.c: examination module */
int evaluateAnswer(const Question *question, const char *answer);
int calculateScore(const Question questions[], int count,
                   char answers[][ANSWER_LEN], int scores[]);
void determineGrade(ExamResult *result);
void conductExam(void);

/* report.c: response and report module */
void saveResponse(const StudentResponse *response);
void saveResult(const ExamResult *result);
void displayResult(const Student *student, const ExamResult *result);
void viewSavedResults(void);

#endif
