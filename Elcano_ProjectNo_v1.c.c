#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STUDENTS   50     /* maximum records the program can hold   */
#define NAME_LEN       40     /* max characters in a name (incl. '\0')  */
#define REMARK_LEN     8      /* "Passed" / "Failed" + '\0'             */
#define INPUT_LEN      100    /* size of the general input buffer       */
#define SAMPLE_COUNT   6      /* number of preloaded sample records     */
#define QUIZ_WEIGHT    0.40f  /* quizzes are 40% of the grade           */
#define EXAM_WEIGHT    0.60f  /* exam is 60% of the grade               */
#define PASSING_GRADE  75.0f  /* minimum weighted average to pass       */
#define MIN_SCORE      0.0f
#define MAX_SCORE      100.0f

void  readLine(char buffer[], int size);
void  trimSpaces(char text[]);
void  toProperCase(char text[]);
void  toLowerCase(char text[]);
int   hasLetter(const char text[]);
int   containsIgnoreCase(const char text[], const char keyword[]);
void  readName(const char prompt[], char dest[]);
float readScore(const char prompt[]);
int   readIntInRange(const char prompt[], int min, int max);
int   readMenuChoice(void);

void  computeGrade(float quiz1[], float quiz2[], float quiz3[], float exam[],
                   float average[], char remarks[][REMARK_LEN], int i);
int   loadSamples(char names[][NAME_LEN], float quiz1[], float quiz2[],
                  float quiz3[], float exam[], float average[],
                  char remarks[][REMARK_LEN]);
void  showMenu(void);
void  printHeader(void);
void  printRow(int pos, const char name[], float q1, float q2, float q3,
               float exam, float avg, const char remark[]);
int   addRecord(char names[][NAME_LEN], float quiz1[], float quiz2[],
                float quiz3[], float exam[], float average[],
                char remarks[][REMARK_LEN], int n);
void  displayAll(char names[][NAME_LEN], float quiz1[], float quiz2[],
                 float quiz3[], float exam[], float average[],
                 char remarks[][REMARK_LEN], int n);
void  updateRecord(char names[][NAME_LEN], float quiz1[], float quiz2[],
                   float quiz3[], float exam[], float average[],
                   char remarks[][REMARK_LEN], int n);
int   deleteRecord(char names[][NAME_LEN], float quiz1[], float quiz2[],
                   float quiz3[], float exam[], float average[],
                   char remarks[][REMARK_LEN], int n);
void  searchByName(char names[][NAME_LEN], float quiz1[], float quiz2[],
                   float quiz3[], float exam[], float average[],
                   char remarks[][REMARK_LEN], int n);
void  swapRecords(char names[][NAME_LEN], float quiz1[], float quiz2[],
                  float quiz3[], float exam[], float average[],
                  char remarks[][REMARK_LEN], int i, int j);
void  sortByName(char names[][NAME_LEN], float quiz1[], float quiz2[],
                 float quiz3[], float exam[], float average[],
                 char remarks[][REMARK_LEN], int n);
void  sortByAverage(char names[][NAME_LEN], float quiz1[], float quiz2[],
                    float quiz3[], float exam[], float average[],
                    char remarks[][REMARK_LEN], int n);
void  showStatistics(char names[][NAME_LEN], float average[],
                     char remarks[][REMARK_LEN], int n);

int main(void)
{
    /* Parallel arrays: index i in every array belongs to the SAME student */
    char  names[MAX_STUDENTS][NAME_LEN];
    float quiz1[MAX_STUDENTS];
    float quiz2[MAX_STUDENTS];
    float quiz3[MAX_STUDENTS];
    float exam[MAX_STUDENTS];
    float average[MAX_STUDENTS];
    char  remarks[MAX_STUDENTS][REMARK_LEN];
    int   n;        
    int   choice;

    n = loadSamples(names, quiz1, quiz2, quiz3, exam, average, remarks);

    do {
        showMenu();
        choice = readMenuChoice();

        switch (choice) {
            case 1:
                n = addRecord(names, quiz1, quiz2, quiz3, exam, average, remarks, n);
                break;
            case 2:
                displayAll(names, quiz1, quiz2, quiz3, exam, average, remarks, n);
                break;
            case 3:
                updateRecord(names, quiz1, quiz2, quiz3, exam, average, remarks, n);
                break;
            case 4:
                n = deleteRecord(names, quiz1, quiz2, quiz3, exam, average, remarks, n);
                break;
            case 5:
                searchByName(names, quiz1, quiz2, quiz3, exam, average, remarks, n);
                break;
            case 6:
                sortByName(names, quiz1, quiz2, quiz3, exam, average, remarks, n);
                break;
            case 7:
                sortByAverage(names, quiz1, quiz2, quiz3, exam, average, remarks, n);
                break;
            case 8:
                showStatistics(names, average, remarks, n);
                break;
            case 0:
                printf("\nGoodbye!\n");
                break;
            default:
                printf("\nInvalid choice! Please enter a number from 0 to 8.\n");
        }
    } while (choice != 0);

    return 0;
}


/* Reads one line safely with fgets, removes the newline, and throws away
   any extra characters that did not fit so they can't spill into the
   next input. Exits the program if the input stream has ended. */
void readLine(char buffer[], int size)
{
    size_t len;
    int c;

    if (fgets(buffer, size, stdin) == NULL) {
        printf("\nInput ended. Goodbye!\n");
        exit(0);
    }
    len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';             
    } else {
        while ((c = getchar()) != '\n' && c != EOF)
            ;                                /* flush leftover characters */
    }
}

/* Removes spaces at the start and end of a string. */
void trimSpaces(char text[])
{
    int start = 0;
    int end = (int)strlen(text) - 1;
    int i;

    while (text[start] != '\0' && isspace((unsigned char)text[start]))
        start++;
    while (end >= start && isspace((unsigned char)text[end]))
        end--;
    for (i = 0; i <= end - start; i++)
        text[i] = text[start + i];
    text[end - start + 1] = '\0';
}

/* Converts text to Proper Case: "jUAN dela cRUZ" -> "Juan Dela Cruz". */
void toProperCase(char text[])
{
    int i;
    int newWord = 1;

    for (i = 0; text[i] != '\0'; i++) {
        if (isspace((unsigned char)text[i])) {
            newWord = 1;
        } else if (newWord) {
            text[i] = (char)toupper((unsigned char)text[i]);
            newWord = 0;
        } else {
            text[i] = (char)tolower((unsigned char)text[i]);
        }
    }
}

/* Converts every letter in the text to lowercase. */
void toLowerCase(char text[])
{
    int i;
    for (i = 0; text[i] != '\0'; i++)
        text[i] = (char)tolower((unsigned char)text[i]);
}

/* Returns 1 if the text has at least one letter, otherwise 0. */
int hasLetter(const char text[])
{
    int i;
    for (i = 0; text[i] != '\0'; i++)
        if (isalpha((unsigned char)text[i]))
            return 1;
    return 0;
}

/* Returns 1 if keyword appears anywhere inside text (ignoring upper/lower
   case), otherwise 0. Works on lowercase copies so the originals stay safe. */
int containsIgnoreCase(const char text[], const char keyword[])
{
    char textCopy[NAME_LEN];
    char keyCopy[NAME_LEN];

    strcpy(textCopy, text);
    strcpy(keyCopy, keyword);
    toLowerCase(textCopy);
    toLowerCase(keyCopy);
    return strstr(textCopy, keyCopy) != NULL;
}

/* Keeps asking until the user types a valid name (has a letter in it),
   then stores it in dest using Proper Case. */
void readName(const char prompt[], char dest[])
{
    char buffer[NAME_LEN];

    while (1) {
        printf("%s", prompt);
        readLine(buffer, NAME_LEN);
        trimSpaces(buffer);
        if (!hasLetter(buffer)) {
            printf("  Invalid name. It must contain at least one letter.\n");
            continue;
        }
        toProperCase(buffer);
        strcpy(dest, buffer);
        return;
    }
}

/* Keeps asking until the user types a number between MIN_SCORE and
   MAX_SCORE. Rejects letters, empty input and out-of-range values. */
float readScore(const char prompt[])
{
    char  buffer[INPUT_LEN];
    float value;
    char  extra;

    while (1) {
        printf("%s", prompt);
        readLine(buffer, INPUT_LEN);
        /* the %c catches junk after the number, like "12abc" */
        if (sscanf(buffer, "%f %c", &value, &extra) != 1) {
            printf("  Please enter a valid number.\n");
        } else if (value < MIN_SCORE || value > MAX_SCORE) {
            printf("  Score must be from %.0f to %.0f.\n", MIN_SCORE, MAX_SCORE);
        } else {
            return value;
        }
    }
}

/* Keeps asking until the user types a whole number from min to max. */
int readIntInRange(const char prompt[], int min, int max)
{
    char buffer[INPUT_LEN];
    int  value;
    char extra;

    while (1) {
        printf("%s", prompt);
        readLine(buffer, INPUT_LEN);
        if (sscanf(buffer, "%d %c", &value, &extra) != 1) {
            printf("  Please enter a whole number.\n");
        } else if (value < min || value > max) {
            printf("  Number must be from %d to %d.\n", min, max);
        } else {
            return value;
        }
    }
}

/* Reads the menu choice. Returns the digit (0-9), or -1 if the input
   is not a single digit, so main() can show "Invalid choice". */
int readMenuChoice(void)
{
    char buffer[INPUT_LEN];

    printf("Enter your choice: ");
    readLine(buffer, INPUT_LEN);
    trimSpaces(buffer);
    if (strlen(buffer) == 1 && isdigit((unsigned char)buffer[0]))
        return buffer[0] - '0';
    return -1;
}

/* Computes the weighted average and Passed/Failed remark for record i. */
void computeGrade(float quiz1[], float quiz2[], float quiz3[], float exam[],
                  float average[], char remarks[][REMARK_LEN], int i)
{
    float quizAverage = (quiz1[i] + quiz2[i] + quiz3[i]) / 3.0f;

    average[i] = quizAverage * QUIZ_WEIGHT + exam[i] * EXAM_WEIGHT;
    if (average[i] >= PASSING_GRADE)
        strcpy(remarks[i], "Passed");
    else
        strcpy(remarks[i], "Failed");
}

/* Fills the arrays with SAMPLE_COUNT starting students.
   Returns how many records were loaded (this becomes n). */
int loadSamples(char names[][NAME_LEN], float quiz1[], float quiz2[],
                float quiz3[], float exam[], float average[],
                char remarks[][REMARK_LEN])
{
    const char *sampleNames[SAMPLE_COUNT] = {
        "James Elcano", "Karyll Galendez", "Eunessa Giva",
        "Maylan Caderao", "Ic Mae Lagaylay", "James Carl Cabunag"
    };
    float q1[SAMPLE_COUNT] = {85, 70, 80, 95, 60, 78};
    float q2[SAMPLE_COUNT] = {90, 65, 75, 98, 55, 82};
    float q3[SAMPLE_COUNT] = {88, 72, 78, 92, 65, 80};
    float ex[SAMPLE_COUNT] = {92, 68, 82, 96, 70, 75};
    int i;

    for (i = 0; i < SAMPLE_COUNT; i++) {
        strcpy(names[i], sampleNames[i]);
        quiz1[i] = q1[i];
        quiz2[i] = q2[i];
        quiz3[i] = q3[i];
        exam[i]  = ex[i];
        computeGrade(quiz1, quiz2, quiz3, exam, average, remarks, i);
    }
    return SAMPLE_COUNT;
}

/* Prints the main menu. */
void showMenu(void)
{
    printf("\n===== STUDENT GRADE CALCULATOR =====\n");
    printf("1. Add student\n");
    printf("2. Display all students\n");
    printf("3. Update a student\n");
    printf("4. Delete a student\n");
    printf("5. Search by name\n");
    printf("6. Sort by name (A-Z)\n");
    printf("7. Sort by weighted average (highest first)\n");
    printf("8. Class statistics\n");
    printf("0. Exit\n");
}

/* Prints the column headings of the table. */
void printHeader(void)
{
    printf("\n%-4s %-20s %7s %7s %7s %7s %9s  %-7s\n",
           "No.", "Name", "Quiz 1", "Quiz 2", "Quiz 3", "Exam", "Average", "Remarks");
    printf("---------------------------------------------------------------------------\n");
}

/* Prints one student as one aligned row. */
void printRow(int pos, const char name[], float q1, float q2, float q3,
              float exam, float avg, const char remark[])
{
    printf("%-4d %-20s %7.1f %7.1f %7.1f %7.1f %9.2f  %-7s\n",
           pos, name, q1, q2, q3, exam, avg, remark);
}

/* Adds a new student at the end of the list (refuses if the list is full).
   Returns the new record count. */
int addRecord(char names[][NAME_LEN], float quiz1[], float quiz2[],
              float quiz3[], float exam[], float average[],
              char remarks[][REMARK_LEN], int n)
{
    if (n >= MAX_STUDENTS) {
        printf("\nThe list is full (%d students). Cannot add more.\n", MAX_STUDENTS);
        return n;
    }

    printf("\n--- Add Student ---\n");
    readName("Student name: ", names[n]);
    quiz1[n] = readScore("Quiz 1 (0-100): ");
    quiz2[n] = readScore("Quiz 2 (0-100): ");
    quiz3[n] = readScore("Quiz 3 (0-100): ");
    exam[n]  = readScore("Exam   (0-100): ");
    computeGrade(quiz1, quiz2, quiz3, exam, average, remarks, n);

    printf("Added %s: average %.2f (%s)\n", names[n], average[n], remarks[n]);
    return n + 1;
}

/* Shows every student in an aligned table. */
void displayAll(char names[][NAME_LEN], float quiz1[], float quiz2[],
                float quiz3[], float exam[], float average[],
                char remarks[][REMARK_LEN], int n)
{
    int i;

    if (n == 0) {
        printf("\nNo records to display.\n");
        return;
    }
    printHeader();
    for (i = 0; i < n; i++)
        printRow(i + 1, names[i], quiz1[i], quiz2[i], quiz3[i],
                 exam[i], average[i], remarks[i]);
}

/* Lets the user choose a student and change one field.
   The average and remarks are recalculated afterwards. */
void updateRecord(char names[][NAME_LEN], float quiz1[], float quiz2[],
                  float quiz3[], float exam[], float average[],
                  char remarks[][REMARK_LEN], int n)
{
    int pos, field, i;

    if (n == 0) {
        printf("\nNothing to update. The list is empty.\n");
        return;
    }
    displayAll(names, quiz1, quiz2, quiz3, exam, average, remarks, n);
    pos = readIntInRange("\nRecord number to update: ", 1, n);
    i = pos - 1;

    printf("1. Name\n2. Quiz 1\n3. Quiz 2\n4. Quiz 3\n5. Exam\n");
    field = readIntInRange("Which field? ", 1, 5);

    switch (field) {
        case 1: readName("New name: ", names[i]);           break;
        case 2: quiz1[i] = readScore("New Quiz 1: ");       break;
        case 3: quiz2[i] = readScore("New Quiz 2: ");       break;
        case 4: quiz3[i] = readScore("New Quiz 3: ");       break;
        case 5: exam[i]  = readScore("New Exam: ");         break;
    }
    computeGrade(quiz1, quiz2, quiz3, exam, average, remarks, i);
    printf("Updated! %s now has an average of %.2f (%s)\n",
           names[i], average[i], remarks[i]);
}

/* Deletes one student and shifts everyone after them up by one spot.
   Returns the new record count. */
int deleteRecord(char names[][NAME_LEN], float quiz1[], float quiz2[],
                 float quiz3[], float exam[], float average[],
                 char remarks[][REMARK_LEN], int n)
{
    int pos, i;

    if (n == 0) {
        printf("\nNothing to delete. The list is empty.\n");
        return n;
    }
    displayAll(names, quiz1, quiz2, quiz3, exam, average, remarks, n);
    pos = readIntInRange("\nRecord number to delete: ", 1, n);

    printf("Deleted %s.\n", names[pos - 1]);
    for (i = pos - 1; i < n - 1; i++) {      /* shift left, one array at a time */
        strcpy(names[i], names[i + 1]);
        quiz1[i]   = quiz1[i + 1];
        quiz2[i]   = quiz2[i + 1];
        quiz3[i]   = quiz3[i + 1];
        exam[i]    = exam[i + 1];
        average[i] = average[i + 1];
        strcpy(remarks[i], remarks[i + 1]);
    }
    return n - 1;
}

/* Finds students whose name contains the typed text (any letter case). */
void searchByName(char names[][NAME_LEN], float quiz1[], float quiz2[],
                  float quiz3[], float exam[], float average[],
                  char remarks[][REMARK_LEN], int n)
{
    char keyword[NAME_LEN];
    int  i, found = 0;

    if (n == 0) {
        printf("\nNothing to search. The list is empty.\n");
        return;
    }
    printf("\nSearch name (partial is OK): ");
    readLine(keyword, NAME_LEN);
    trimSpaces(keyword);
    if (strlen(keyword) == 0) {
        printf("Search text cannot be empty.\n");
        return;
    }

    for (i = 0; i < n; i++) {
        if (containsIgnoreCase(names[i], keyword)) {
            if (!found)
                printHeader();
            printRow(i + 1, names[i], quiz1[i], quiz2[i], quiz3[i],
                     exam[i], average[i], remarks[i]);
            found++;
        }
    }
    if (found == 0)
        printf("No student matches \"%s\".\n", keyword);
    else
        printf("%d match(es) found.\n", found);
}

/* Swaps record i and record j in ALL parallel arrays so they stay paired. */
void swapRecords(char names[][NAME_LEN], float quiz1[], float quiz2[],
                 float quiz3[], float exam[], float average[],
                 char remarks[][REMARK_LEN], int i, int j)
{
    char  tempText[NAME_LEN];
    float tempNum;

    strcpy(tempText, names[i]);  strcpy(names[i], names[j]);  strcpy(names[j], tempText);
    tempNum = quiz1[i];   quiz1[i]   = quiz1[j];   quiz1[j]   = tempNum;
    tempNum = quiz2[i];   quiz2[i]   = quiz2[j];   quiz2[j]   = tempNum;
    tempNum = quiz3[i];   quiz3[i]   = quiz3[j];   quiz3[j]   = tempNum;
    tempNum = exam[i];    exam[i]    = exam[j];    exam[j]    = tempNum;
    tempNum = average[i]; average[i] = average[j]; average[j] = tempNum;
    strcpy(tempText, remarks[i]);  strcpy(remarks[i], remarks[j]);  strcpy(remarks[j], tempText);
}

/* Selection sort by name, A to Z. */
void sortByName(char names[][NAME_LEN], float quiz1[], float quiz2[],
                float quiz3[], float exam[], float average[],
                char remarks[][REMARK_LEN], int n)
{
    int i, j;

    if (n == 0) {
        printf("\nNothing to sort. The list is empty.\n");
        return;
    }
    for (i = 0; i < n - 1; i++)
        for (j = i + 1; j < n; j++)
            if (strcmp(names[j], names[i]) < 0)
                swapRecords(names, quiz1, quiz2, quiz3, exam, average, remarks, i, j);

    printf("\nSorted by name (A-Z).\n");
    displayAll(names, quiz1, quiz2, quiz3, exam, average, remarks, n);
}

/* Selection sort by weighted average, highest first. */
void sortByAverage(char names[][NAME_LEN], float quiz1[], float quiz2[],
                   float quiz3[], float exam[], float average[],
                   char remarks[][REMARK_LEN], int n)
{
    int i, j;

    if (n == 0) {
        printf("\nNothing to sort. The list is empty.\n");
        return;
    }
    for (i = 0; i < n - 1; i++)
        for (j = i + 1; j < n; j++)
            if (average[j] > average[i])
                swapRecords(names, quiz1, quiz2, quiz3, exam, average, remarks, i, j);

    printf("\nSorted by weighted average (highest first).\n");
    displayAll(names, quiz1, quiz2, quiz3, exam, average, remarks, n);
}

/* SPECIAL FEATURE: class statistics - class average, top and lowest
   student, and how many passed or failed. */
void showStatistics(char names[][NAME_LEN], float average[],
                    char remarks[][REMARK_LEN], int n)
{
    int   i, top = 0, low = 0, passed = 0;
    float sum = 0.0f;

    if (n == 0) {
        printf("\nNo records. Cannot compute statistics.\n");
        return;
    }
    for (i = 0; i < n; i++) {
        sum += average[i];
        if (average[i] > average[top]) top = i;
        if (average[i] < average[low]) low = i;
        if (strcmp(remarks[i], "Passed") == 0) passed++;
    }

    printf("\n--- Class Statistics ---\n");
    printf("Number of students : %d\n", n);
    printf("Class average      : %.2f\n", sum / n);
    printf("Highest            : %s (%.2f)\n", names[top], average[top]);
    printf("Lowest             : %s (%.2f)\n", names[low], average[low]);
    printf("Passed             : %d (%.1f%%)\n", passed, passed * 100.0f / n);
    printf("Failed             : %d (%.1f%%)\n", n - passed, (n - passed) * 100.0f / n);
}
