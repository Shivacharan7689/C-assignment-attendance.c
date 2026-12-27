#include <stdio.h>

struct Attendance
{
    int roll;
    char name[30];
    int present;
};
float calculatePercentage(struct Attendance *p)
{
    return p->present * 100.0;
}
int main()
{
    struct Attendance s[100];
    FILE *fp;
    int n = 0, i, count = 0;
    char date[20];

    fp = fopen("roster.txt", "r");

    if (fp == NULL)
    {
        printf("Roster file not found!");
        return 0;
    }

    while (fscanf(fp, "%d %s",
                  &s[n].roll, s[n].name) == 2)
    {
        n++;
    }

    fclose(fp);

    printf("Total Students: %d\n", n);

    for (i = 0; i < n; i++)
    {
        printf("%d %s (1-Present, 0-Absent): ",
               s[i].roll, s[i].name);

        scanf("%d", &s[i].present);

        if (s[i].present == 1)
            count++;
    }

    printf("Enter date: ");
    scanf("%19s", date);

    fp = fopen("attendance_report.txt", "a");

    if (fp == NULL)
    {
        printf("File error!");
        return 0;
    }

    fprintf(fp, "\nAttendance Report: %s\n", date);

    printf("\nRoll No\tName\tStatus\tPercentage\n");

    for (i = 0; i < n; i++)
    {
        float percentage = calculatePercentage(&s[i]);

        printf("%d\t%s\t%s\t%.2f%%\n",
               s[i].roll,
               s[i].name,
               s[i].present ? "Present" : "Absent",
               percentage);

        fprintf(fp, "%d %s %s %.2f%%\n",
                s[i].roll,
                s[i].name,
                s[i].present ? "Present" : "Absent",
                percentage);
    }

    printf("\nOverall Attendance: %.2f%%\n",
           (float)count / n * 100);

    fprintf(fp, "Overall Attendance: %.2f%%\n",
            (float)count / n * 100);

    fclose(fp);

    printf("\nReport saved successfully!");

    return 0;
}
