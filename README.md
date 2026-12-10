# Entrance Test Rank Calculator

**Domain:** Examination Management
**Language:** C++ (console application)

## About

This project calculates ranks for an entrance test. Candidates attempt
different paper types, each paper has its own scoring rule, and the final
rank list combines the papers using weightage.

## OOP Concepts Used

**Primary**
- Inheritance
- Virtual functions

**Supporting**
- Function overriding
- Constructors (including base-class constructor call from derived classes)
- Array of objects
- Constant members

## Classes

| Class | Role |
|-------|------|
| `Paper` | Abstract base class with pure virtual `score()` and constant `maxMarks` |
| `ObjectivePaper` | Max 100 marks, +4 for correct, -1 for wrong, weightage 40% |
| `NumericalPaper` | Max 60 marks, +4 for correct, -2 for wrong, weightage 35% |
| `EssayPaper` | Max 50 marks, examiner marks minus 2 per rule violation, weightage 25% |
| `Candidate` | Holds name, roll number and an array of `Paper*` for the papers attempted |

## How Ranking Works

1. Each candidate's papers are scored through base-class pointers
   (runtime polymorphism).
2. Each paper score is converted to a percentage of its maximum marks.
3. The final score is the weighted average of the papers the candidate
   actually attempted.
4. Candidates are sorted by final score (highest first) and ranked.
   Equal scores get the same rank.

## How to Compile and Run

```
g++ main.cpp -o rank_calculator
./rank_calculator
```

## Output

```
==================== FINAL RANK LIST ====================
Rank  Roll    Name        Final Score(%)
---------------------------------------------------------
1     106     Sneha       88.67
2     102     Diya        72.92
3     104     Meera       68.40
4     101     Aarav       68.23
5     103     Kabir       64.44
6     105     Rohan       45.33
=========================================================
```

## Author

Ram Kishan Verma
B.Tech AI & Data Science, Arya College of Engineering