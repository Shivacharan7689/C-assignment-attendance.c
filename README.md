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

101 Rahul (1-Present, 0-Absent): 1
102 Arjun (1-Present, 0-Absent): 0
103 Karthik (1-Present, 0-Absent): 1

Enter date: 27-12-2026

Roll No  Name     Status   Percentage
101      Rahul    Present  100.00%
102      Arjun    Absent   0.00%
103      Karthik  Present  100.00%

Overall Attendance: 66.67%

Report saved successfully!
