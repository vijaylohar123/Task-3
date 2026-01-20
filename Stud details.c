#include <stdio.h>
#include <string.h>

#define STUDENTS 10
#define SUBJECTS 5

struct Student {
    int roll;
    char name[30];
    int marks[SUBJECTS];
    int total;
    float avg;
};

int main() {
    struct Student s[STUDENTS], temp;
    int i, j;
    int topMarks[SUBJECTS];
    char topName[SUBJECTS][30];

    // Input
    for (i = 0; i < STUDENTS; i++) {
        s[i].total = 0;

        printf("\nEnter details of Student %d\n", i + 1);
        printf("Roll No: ");
        scanf("%d", &s[i].roll);

        printf("Name: ");
        scanf("%s", s[i].name);

        for (j = 0; j < SUBJECTS; j++) {
            printf("Marks of Subject %d: ", j + 1);
            scanf("%d", &s[i].marks[j]);
            s[i].total += s[i].marks[j];
        }

        s[i].avg = s[i].total / (float)SUBJECTS;
    }

    // Display Table
    printf("\n\n================ STUDENT RESULT SYSTEM ================\n");
    printf("Roll\tName\tSub1 Sub2 Sub3 Sub4 Sub5\tTotal\tAverage\n");

    for (i = 0; i < STUDENTS; i++) {
        printf("%d\t%s\t", s[i].roll, s[i].name);
        for (j = 0; j < SUBJECTS; j++) {
            printf("%d   ", s[i].marks[j]);
        }
        printf("\t%d\t%.2f\n", s[i].total, s[i].avg);
    }

    // Sorting for Ranking (Descending Average)
    for (i = 0; i < STUDENTS - 1; i++) {
        for (j = i + 1; j < STUDENTS; j++) {
            if (s[i].avg < s[j].avg) {
                temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }

    // Top 3 Rankers
    printf("\n\n=========== TOP 3 RANK STUDENTS ===========\n");
    printf("Rank\tName\tAverage\n");

    for (i = 0; i < 3; i++) {
        printf("%d\t%s\t%.2f\n", i + 1, s[i].name, s[i].avg);
    }

    // Highest Marks in Each Subject
    for (j = 0; j < SUBJECTS; j++) {
        topMarks[j] = s[0].marks[j];
        strcpy(topName[j], s[0].name);

        for (i = 1; i < STUDENTS; i++) {
            if (s[i].marks[j] > topMarks[j]) {
                topMarks[j] = s[i].marks[j];
                strcpy(topName[j], s[i].name);
            }
        }
    }

    printf("\n\n====== HIGHEST MARKS IN EACH SUBJECT ======\n");
    for (j = 0; j < SUBJECTS; j++) {
        printf("Subject %d: %d by %s\n", j + 1, topMarks[j], topName[j]);
    }

    return 0;
}