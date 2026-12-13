#include <stdio.h>
#include "common.h"

/* Stores one student's submitted answers in a binary file. */
void saveResponse(const StudentResponse *response)
{
    FILE *fp = fopen(RESPONSE_FILE, "ab");

    if (fp == NULL) {
        printf("Warning: student responses could not be saved.\n");
        return;
    }

    if (fwrite(response, sizeof(StudentResponse), 1, fp) != 1) {
        printf("Warning: error while saving responses.\n");
    }
    fclose(fp);
}

/* Stores one examination result in a binary file. */
void saveResult(const ExamResult *result)
{
    FILE *fp = fopen(RESULT_FILE, "ab");

    if (fp == NULL) {
        printf("Warning: examination result could not be saved.\n");
        return;
    }

    if (fwrite(result, sizeof(ExamResult), 1, fp) != 1) {
        printf("Warning: error while saving result.\n");
    }
    fclose(fp);
}

/* Displays the result immediately after an examination. */
void displayResult(const Student *student, const ExamResult *result)
{
    printf("\n========== EXAMINATION RESULT ==========\n");
    printf("Student name : %s\n", student->name);
    printf("Student ID   : %d\n", student->studentId);
    printf("Score        : %d / %d\n", result->score, result->totalQuestions);
    printf("Percentage   : %.2f%%\n", result->percentage);
    printf("Grade        : %s\n", result->grade);
    printf("Status       : %s\n",
           result->percentage >= examPassPercentage ? "PASS" : "NEEDS IMPROVEMENT");
    printf("========================================\n");
}

/* Reads and displays all saved performance reports. */
void viewSavedResults(void)
{
    FILE *fp = fopen(RESULT_FILE, "rb");
    ExamResult result;
    int found = 0;

    if (fp == NULL) {
        printf("No saved reports are available yet.\n");
        return;
    }

    printf("\n=============== PERFORMANCE REPORTS ===============\n");
    while (fread(&result, sizeof(ExamResult), 1, fp) == 1) {
        found = 1;
        printf("Name: %-20s ID: %-8d Score: %d/%d  "
               "Percentage: %.2f%%  Grade: %s\n",
               result.studentName, result.studentId, result.score,
               result.totalQuestions, result.percentage, result.grade);
    }

    if (!found) {
        printf("No examination reports found.\n");
    }

    printf("====================================================\n");
    fclose(fp);
}
