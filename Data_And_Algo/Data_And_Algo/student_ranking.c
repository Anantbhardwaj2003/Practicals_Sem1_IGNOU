#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define NAME_SIZE 100

typedef struct {
    char enrolment[30];
    char name[NAME_SIZE];
    float marks;
    int rank;
} Student;

int compare_descending_marks(const void *a, const void *b) {
    const Student *student_a = a;
    const Student *student_b = b;

    if (student_a->marks < student_b->marks) {
        return 1;
    }
    if (student_a->marks > student_b->marks) {
        return -1;
    }
    return 0;
}

int main(void) {
    Student students[MAX_STUDENTS];
    int count;

    printf("Enter number of students: ");
    if (scanf("%d", &count) != 1 || count < 1 || count > MAX_STUDENTS) {
        printf("Invalid number of students.\n");
        return 0;
    }

    for (int i = 0; i < count; i++) {
        printf("Student %d enrolment number: ", i + 1);
        scanf("%29s", students[i].enrolment);
        printf("Student %d name: ", i + 1);
        scanf(" %99[^\n]", students[i].name);
        printf("Student %d aggregate marks: ", i + 1);
        scanf("%f", &students[i].marks);
    }

    qsort(students, (size_t)count, sizeof(Student), compare_descending_marks);

    for (int i = 0; i < count; i++) {
        if (i > 0 && students[i].marks == students[i - 1].marks) {
            students[i].rank = students[i - 1].rank;
        } else {
            students[i].rank = i + 1;
        }
    }

    printf("\nEnrolment\tName\t\tRank\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t\t%s\t\t%d\n",
               students[i].enrolment,
               students[i].name,
               students[i].rank);
    }

    return 0;
}
