# Smart Quiz & Learning Analytics System using C

**Mini-project title:** Quiz Application using Arrays, Strings and File Handling (List Topic No. 15)

## Overview
A menu-driven C application that lets a player choose a subject category and difficulty, answer shuffled multiple-choice questions, view explanations, and save results in a text-file leaderboard.

## Features
- Three categories: C Programming, Science and Aptitude
- Two difficulty levels: Easy and Intermediate
- Shuffled question order for each attempt
- Standard scoring or negative marking (-0.25 for an incorrect answer)
- Immediate answer feedback and explanations
- Score, percentage and performance message
- Persistent leaderboard stored in `leaderboard.txt`

## Concepts used
Arrays, strings, structures, functions, loops, conditional statements, random number generation and text-file handling.

## Requirements
- C compiler (GCC recommended)
- Windows, Linux or macOS terminal
- C99-compatible compiler

## Compile and run

### Linux / macOS
```bash
gcc -std=c99 -Wall -Wextra -pedantic smart_quiz.c -o smart_quiz
./smart_quiz
```

### Windows (MinGW GCC)
```bash
gcc -std=c99 -Wall -Wextra -pedantic smart_quiz.c -o smart_quiz.exe
smart_quiz.exe
```

The program creates `leaderboard.txt` in the same folder after the first completed quiz. Keep this file in the project folder to retain saved results.

## How to use
1. Select **Start a new quiz**.
2. Select a category and difficulty.
3. Enter a player name without spaces.
4. Choose standard scoring or negative marking.
5. Answer each question using A, B, C or D.
6. Read the result and answer review.
7. Select **View leaderboard** from the main menu to see saved results.

## Team members
Replace the placeholders before submission:
- Student 1: [Name] – [Register Number]
- Student 2: [Name] – [Register Number]
- Student 3: [Name] – [Register Number]

**Department / College:** [Fill in]  
**Course:** 26GE005 – Problem Solving Using C

## Repository contents
- `smart_quiz.c` – complete source code
- `README.md` – project description and run instructions
- `TeamNo_SmartQuiz_Report.pdf` – project report (rename using your actual team number)
- `sample_output.txt` – sample terminal run
- `flowchart.png` – project flowchart
- `screenshots/` – sample output screenshots

## Notes before submission
- Confirm the project title with your faculty before development/submission.
- Replace all team and institution placeholders.
- Compile and run the program on your own computer and capture genuine screenshots.
- Review the code so every team member can explain it.
- Upload the source, README and screenshots to a **public GitHub repository**.
- Submit the GitHub link and PDF through the faculty's Google Form by **26 December 2026**.
