# Student Attendance File Logger

## What it does
Loads students from roster.txt, marks them present or absent,
calculates attendance percentages and saves a dated report.

## How to compile and run
   gcc main.c attendance.c -o attendance
   ./attendance

## Sample input
    1
    0
    1
    27-12-2026

## Sample output
    Total Students: 3

--- Mark Attendance ---

Roll No: 101  Name: Rahul
Enter 1 for Present or 0 for Absent: 1

Roll No: 102  Name: Arjun
Enter 1 for Present or 0 for Absent: 0

Roll No: 103  Name: Karthik
Enter 1 for Present or 0 for Absent: 1

Attendance Percentage: 66.67%

Enter date : 27-12-2026
Attendance report saved to attendance_report.txt
