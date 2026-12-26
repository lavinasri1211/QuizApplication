#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_QUESTIONS 15
#define NAME_SIZE 50
#define FILE_NAME "leaderboard.txt"

/* Structure for each quiz question and its learning explanation. */
typedef struct {
    char category[20];
    int level;
    char question[180];
    char options[4][90];
    char answer;
    char explanation[180];
} Question;

/* Structure for a player result saved in the leaderboard file. */
typedef struct {
    char name[NAME_SIZE];
    float score;
    int total;
    float percentage;
} Player;

void loadQuestions(Question q[]);
void showMenu(void);
int chooseCategory(void);
int chooseLevel(void);
void shuffleQuestions(int order[], int count);
void playQuiz(Question q[], int category, int level);
void saveScore(Player p);
void showLeaderboard(void);
void clearInput(void);

/* Main menu controls the complete application. */
int main(void) {
    Question questions[MAX_QUESTIONS];
    int choice;
    srand((unsigned int)time(NULL));
    loadQuestions(questions);

    do {
        showMenu();
        if (scanf("%d", &choice) != 1) {
            if (feof(stdin)) break;
            clearInput();
            printf("Invalid input. Please enter a number.\n");
            continue;
        }
        switch (choice) {
            case 1: {
                int category = chooseCategory();
                int level = chooseLevel();
                if (category != 0 && level != 0)
                    playQuiz(questions, category, level);
                break;
            }
            case 2: showLeaderboard(); break;
            case 3: printf("\nThank you for using Smart Quiz! Keep learning.\n"); break;
            default: printf("\nPlease choose 1, 2 or 3.\n");
        }
    } while (choice != 3);
    return 0;
}

void showMenu(void) {
    printf("\n========================================\n");
    printf("       SMART QUIZ & LEARNING SYSTEM\n");
    printf("========================================\n");
    printf("1. Start a new quiz\n2. View leaderboard\n3. Exit\n");
    printf("Enter your choice: ");
}

/* Stores the built-in question bank. */
void loadQuestions(Question q[]) {
    Question data[MAX_QUESTIONS] = {
        {"C",1,"Which symbol ends most C statements?",{";",":","#","."},'A',"A semicolon terminates most C statements."},
        {"C",1,"Which function displays output in C?",{"scanf()","printf()","main()","gets()"},'B',"printf() displays formatted output."},
        {"C",1,"Which data type stores a whole number?",{"float","char","int","double"},'C',"The int type stores integer values."},
        {"C",2,"Which operator checks equality?",{"=","==","!=","<="},'B',"The == operator compares two values."},
        {"C",2,"Which loop executes its body at least once?",{"for","while","do-while","nested for"},'C',"A do-while loop checks its condition after the body."},
        {"C",2,"What is the first index of a C array?",{"0","1","-1","Depends on size"},'A',"C array indexing begins at zero."},
        {"Science",1,"Which planet is known as the Red Planet?",{"Venus","Mars","Jupiter","Mercury"},'B',"Iron-rich dust gives Mars its reddish appearance."},
        {"Science",1,"What is the chemical symbol for water?",{"CO2","O2","H2O","NaCl"},'C',"A water molecule contains two hydrogen atoms and one oxygen atom."},
        {"Science",2,"Which gas do plants absorb during photosynthesis?",{"Oxygen","Nitrogen","Carbon dioxide","Hydrogen"},'C',"Plants use carbon dioxide during photosynthesis."},
        {"Science",2,"What is the SI unit of electric current?",{"Volt","Ampere","Ohm","Watt"},'B',"Electric current is measured in amperes."},
        {"Aptitude",1,"What is 15 percent of 200?",{"15","20","30","35"},'C',"15/100 multiplied by 200 equals 30."},
        {"Aptitude",1,"Find the next number: 2, 4, 6, 8, __",{"9","10","11","12"},'B',"The sequence increases by 2 each time."},
        {"Aptitude",2,"A number multiplied by 5 is 45. What is the number?",{"8","9","10","11"},'B',"45 divided by 5 equals 9."},
        {"Aptitude",2,"Find the average of 10, 20 and 30.",{"15","20","25","30"},'B',"(10 + 20 + 30) divided by 3 equals 20."},
        {"Aptitude",2,"If today is Monday, what day will it be after 10 days?",{"Wednesday","Thursday","Friday","Saturday"},'B',"Ten days after Monday is Thursday."}
    };
    int i;
    for (i = 0; i < MAX_QUESTIONS; i++) q[i] = data[i];
}

int chooseCategory(void) {
    int c;
    printf("\nChoose category:\n1. C Programming\n2. Science\n3. Aptitude\n0. Back\nChoice: ");
    if (scanf("%d", &c) != 1) { clearInput(); return 0; }
    if (c < 0 || c > 3) { printf("Invalid category.\n"); return 0; }
    return c;
}

int chooseLevel(void) {
    int l;
    printf("\nChoose difficulty:\n1. Easy\n2. Intermediate\n0. Back\nChoice: ");
    if (scanf("%d", &l) != 1) { clearInput(); return 0; }
    if (l < 0 || l > 2) { printf("Invalid difficulty.\n"); return 0; }
    return l;
}

/* Randomizes the order of selected questions. */
void shuffleQuestions(int order[], int count) {
    int i;
    for (i = count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = order[i]; order[i] = order[j]; order[j] = temp;
    }
}

/* Runs a quiz, calculates the result and displays answer explanations. */
void playQuiz(Question q[], int category, int level) {
    int order[MAX_QUESTIONS], count = 0, i, mode;
    float score = 0.0f;
    char answers[MAX_QUESTIONS];
    char name[NAME_SIZE];
    const char *categoryName[] = {"", "C", "Science", "Aptitude"};

    for (i = 0; i < MAX_QUESTIONS; i++) {
        if (strcmp(q[i].category, categoryName[category]) == 0 && q[i].level == level)
            order[count++] = i;
    }
    if (count == 0) { printf("No questions available for this selection.\n"); return; }
    shuffleQuestions(order, count);
    printf("\nEnter your name (no spaces): ");
    scanf("%49s", name);
    printf("Scoring mode: 1. Standard (no penalty)  2. Negative marking (-0.25 for wrong answer)\nChoice: ");
    if (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2)) {
        clearInput();
        printf("Invalid scoring mode. Standard scoring will be used.\n");
        mode = 1;
    }
    printf("\n--- %s QUIZ | %s LEVEL ---\n", categoryName[category], level == 1 ? "EASY" : "INTERMEDIATE");

    for (i = 0; i < count; i++) {
        int index = order[i];
        printf("\nQ%d. %s\n", i + 1, q[index].question);
        printf("A) %s\nB) %s\nC) %s\nD) %s\n", q[index].options[0], q[index].options[1], q[index].options[2], q[index].options[3]);
        printf("Your answer (A/B/C/D): ");
        scanf(" %c", &answers[i]);
        if (answers[i] >= 'a' && answers[i] <= 'd') answers[i] = (char)(answers[i] - 'a' + 'A');
        while (answers[i] < 'A' || answers[i] > 'D') {
            printf("Please enter A, B, C or D: ");
            scanf(" %c", &answers[i]);
            if (answers[i] >= 'a' && answers[i] <= 'd') answers[i] = (char)(answers[i] - 'a' + 'A');
        }
        if (answers[i] == q[index].answer) { score += 1.0f; printf("Correct!\n"); }
        else {
            if (mode == 2) score -= 0.25f;
            printf("Not quite. Correct answer: %c\n", q[index].answer);
        }
    }

    {
        Player p;
        strcpy(p.name, name);
        p.score = score;
        p.total = count;
        p.percentage = (float)score * 100.0f / count;
        printf("\n========== QUIZ RESULT ==========\n");
        printf("Player: %s\nScore: %.2f/%d\nPercentage: %.2f%%\n", p.name, p.score, p.total, p.percentage);
        if (p.percentage >= 80) printf("Performance: Excellent\n");
        else if (p.percentage >= 60) printf("Performance: Good\n");
        else if (p.percentage >= 40) printf("Performance: Keep practising\n");
        else printf("Performance: More practice needed\n");
        printf("\n--- ANSWER REVIEW ---\n");
        for (i = 0; i < count; i++) {
            int index = order[i];
            printf("Q%d: Your answer %c | Correct answer %c\nWhy: %s\n", i + 1, answers[i], q[index].answer, q[index].explanation);
        }
        saveScore(p);
    }
}

/* Appends each completed quiz result to a text file. */
void saveScore(Player p) {
    FILE *fp = fopen(FILE_NAME, "a");
    if (fp == NULL) { printf("Unable to save score. Check folder permissions.\n"); return; }
    fprintf(fp, "%s %.2f %d %.2f\n", p.name, p.score, p.total, p.percentage);
    fclose(fp);
    printf("Your result has been saved to %s.\n", FILE_NAME);
}

/* Reads and displays all previously saved player results. */
void showLeaderboard(void) {
    FILE *fp = fopen(FILE_NAME, "r");
    Player p;
    if (fp == NULL) { printf("\nNo saved scores yet. Play a quiz first.\n"); return; }
    printf("\n=========== SAVED RESULTS ===========\n");
    printf("%-15s %-8s %-10s %-12s\n", "Player", "Score", "Total", "Percentage");
    while (fscanf(fp, "%49s %f %d %f", p.name, &p.score, &p.total, &p.percentage) == 4)
        printf("%-15s %-8.2f %-10d %6.2f%%\n", p.name, p.score, p.total, p.percentage);
    fclose(fp);
}

void clearInput(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) { }
}
