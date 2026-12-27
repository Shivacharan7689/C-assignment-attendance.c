#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

struct Attendance
{
    int rollNo;
    char name[50];
    int present;
};

int loadStudents(struct Attendance *a)
{
    FILE *fp;
    int n = 0;

    fp = fopen("roster.txt", "r");

    if (fp == NULL)
    {
        printf("Roster file not found!\n");
        return 0;
    }

    while (n < MAX &&
           fscanf(fp, "%d %49s", &a[n].rollNo, a[n].name) == 2)
    {
        a[n].present = 0;
        n++;
    }

    fclose(fp);
    return n;
}

void markAttendance(struct Attendance *a, int n)
{
    int i, choice;

    printf("\n--- Mark Attendance ---\n");

    for (i = 0; i < n; i++)
    {
        printf("\nRoll No: %d  Name: %s\n",
               a[i].rollNo, a[i].name);

        printf("Enter 1 for Present, 0 for Absent: ");
        scanf("%d", &choice);

        if (choice == 1)
            a[i].present = 1;
        else
            a[i].present = 0;
    }
}

float calculatePercentage(struct Attendance *a, int n)
{
    int i, count = 0;

    for (i = 0; i < n; i++)
    {
        if (a[i].present == 1)
            count++;
    }

    return (float)count / n * 100;
}

void saveReport(struct Attendance *a, int n)
{
    FILE *fp;
    char date[20];
    int i, count = 0;

    printf("\nEnter date (DD-MM-YYYY): ");
    scanf("%19s", date);

    fp = fopen("attendance_report.txt", "a");

    if (fp == NULL)
    {
        printf("Unable to create report file!\n");
        return;
    }

    fprintf(fp, "\nAttendance Report\n");
    fprintf(fp, "Date: %s\n", date);
    fprintf(fp, "--------------------------------\n");
    fprintf(fp, "Roll No\tName\tStatus\n");

    for (i = 0; i < n; i++)
    {
        fprintf(fp, "%d\t%s\t%s\n",
                a[i].rollNo,
                a[i].name,
                a[i].present ? "Present" : "Absent");

        if (a[i].present == 1)
            count++;
    }

    fprintf(fp, "--------------------------------\n");
    fprintf(fp, "Total Students: %d\n", n);
    fprintf(fp, "Present: %d\n", count);
    fprintf(fp, "Absent: %d\n", n - count);
    fprintf(fp, "Attendance Percentage: %.2f%%\n",
            calculatePercentage(a, n));

    fprintf(fp, "\n");

    fclose(fp);

    printf("\nAttendance report saved successfully!\n");
}

int main()
{
    struct Attendance students[MAX];
    int n;

    n = loadStudents(students);

    if (n == 0)
    {
        printf("No student records found.\n");
        return 0;
    }

    printf("=================================\n");
    printf(" STUDENT ATTENDANCE FILE LOGGER\n");
    printf("=================================\n");

    printf("\nTotal Students: %d\n", n);

    markAttendance(students, n);

    printf("\nAttendance Percentage: %.2f%%\n",
           calculatePercentage(students, n));

    saveReport(students, n);

    return 0;
}
