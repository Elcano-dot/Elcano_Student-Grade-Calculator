#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STUDENTS   50
#define NAME_LEN       40
#define REMARK_LEN     8
#define INPUT_LEN      100
#define SAMPLE_COUNT   6
#define QUIZ_WEIGHT    0.40f
#define EXAM_WEIGHT    0.60f
#define PASSING_GRADE  75.0f
#define MIN_SCORE      0.0f
#define MAX_SCORE      100.0f

/* One struct = one complete student record. All fields travel together. */
struct Student {
    char  name[NAME_LEN];
    float quiz1;
    float quiz2;
    float quiz3;
    float exam;
    float average;           
    char  remarks[REMARK_LEN];
};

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

void  computeGrade(struct Student *p);
int   loadSamples(struct Student list[]);
void  showMenu(void);
void  printHeader(void);
void  printRow(int pos, const struct Student *p);
void  addStudent(struct Student list[], int *n);
void  displayAll(const struct Student list[], int n);
void  updateStudent(struct Student *p);
void  chooseAndUpdate(struct Student list[], int n);
void  deleteStudent(struct Student list[], int *n);
void  searchByName(const struct Student list[], int n);
void  sortByName(struct Student list[], int n);
void  sortByAverage(struct Student list[], int n);
void  showStatistics(const struct Student list[], int n);

int main(void)
{
    struct Student students[MAX_STUDENTS];   /* ONE array replaces 7 arrays */
    int n;                                   
    int choice;

    n = loadSamples(students);

    do {
        showMenu();
        choice = readMenuChoice();

        switch (choice) {
            case 1: addStudent(students, &n);        break;  /* &n: function changes n */
            case 2: displayAll(students, n);         break;
            case 3: chooseAndUpdate(students, n);    break;
            case 4: deleteStudent(students, &n);     break;
            case 5: searchByName(students, n);       break;
            case 6: sortByName(students, n);         break;
            case 7: sortByAverage(students, n);      break;
            case 8: showStatistics(students, n);     break;
            case 0: printf("\nGoodbye!\n");          break;
            default:
                printf("\nInvalid choice! Please enter a number from 0 to 8.\n");
        }
    } while (choice != 0);

    return 0;
}

/* Reads one line safely with fgets, removes the newline, and throws away
   any extra characters that did not fit. Exits if the input has ended. */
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
            ;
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

/* Returns 1 if keyword appears inside text (ignoring letter case). */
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

/* Keeps asking until a valid name is typed, then stores it in Proper Case. */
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

/* Keeps asking until the user types a number from MIN_SCORE to MAX_SCORE. */
float readScore(const char prompt[])
{
    char  buffer[INPUT_LEN];
    float value;
    char  extra;

    while (1) {
        printf("%s", prompt);
        readLine(buffer, INPUT_LEN);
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

/* Reads the menu choice. Returns 0-9, or -1 if the input is not one digit. */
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

/* POINTER FUNCTION: computes the weighted average and remark for ONE
   student. p points to the caller's real record, so the changes stay. */
void computeGrade(struct Student *p)
{
    float quizAverage = (p->quiz1 + p->quiz2 + p->quiz3) / 3.0f;

    p->average = quizAverage * QUIZ_WEIGHT + p->exam * EXAM_WEIGHT;
    if (p->average >= PASSING_GRADE)
        strcpy(p->remarks, "Passed");
    else
        strcpy(p->remarks, "Failed");
}

/* Fills the array with SAMPLE_COUNT starting students.
   Returns how many were loaded (this becomes n). */
int loadSamples(struct Student list[])
{
    const char *sampleNames[SAMPLE_COUNT] = {
        "Cabunag", "Cabunag", "Cabunag",
        "Cabunag", "Cabunag", "Cabunag"
    };
    float q1[SAMPLE_COUNT] = {85, 70, 80, 95, 60, 78};
    float q2[SAMPLE_COUNT] = {90, 65, 75, 98, 55, 82};
    float q3[SAMPLE_COUNT] = {88, 72, 78, 92, 65, 80};
    float ex[SAMPLE_COUNT] = {92, 68, 82, 96, 70, 75};
    int i;

    for (i = 0; i < SAMPLE_COUNT; i++) {
        strcpy(list[i].name, sampleNames[i]);
        list[i].quiz1 = q1[i];
        list[i].quiz2 = q2[i];
        list[i].quiz3 = q3[i];
        list[i].exam  = ex[i];
        computeGrade(&list[i]);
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

/* prints one student as one aligned row.
   const means this function only READS the record, never changes it. */
void printRow(int pos, const struct Student *p)
{
    printf("%-4d %-20s %7.1f %7.1f %7.1f %7.1f %9.2f  %-7s\n",
           pos, p->name, p->quiz1, p->quiz2, p->quiz3,
           p->exam, p->average, p->remarks);
}

/* adds a student at the end.
   n is passed as a pointer, so (*n)++ really increases the caller's count. */
void addStudent(struct Student list[], int *n)
{
    struct Student *p;

    if (*n >= MAX_STUDENTS) {
        printf("\nThe list is full (%d students). Cannot add more.\n", MAX_STUDENTS);
        return;
    }

    printf("\n--- Add Student ---\n");
    p = &list[*n];                          /* p points to the next free slot */
    readName("Student name: ", p->name);
    p->quiz1 = readScore("Quiz 1 (0-100): ");
    p->quiz2 = readScore("Quiz 2 (0-100): ");
    p->quiz3 = readScore("Quiz 3 (0-100): ");
    p->exam  = readScore("Exam   (0-100): ");
    computeGrade(p);

    printf("Added %s: average %.2f (%s)\n", p->name, p->average, p->remarks);
    (*n)++;
}

/* Shows every student in an aligned table. */
void displayAll(const struct Student list[], int n)
{
    int i;

    if (n == 0) {
        printf("\nNo records to display.\n");
        return;
    }
    printHeader();
    for (i = 0; i < n; i++)
        printRow(i + 1, &list[i]);
}

/* changes one field of ONE student, then recalculates. */
void updateStudent(struct Student *p)
{
    int field;

    printf("1. Name\n2. Quiz 1\n3. Quiz 2\n4. Quiz 3\n5. Exam\n");
    field = readIntInRange("Which field? ", 1, 5);

    switch (field) {
        case 1: readName("New name: ", p->name);        break;
        case 2: p->quiz1 = readScore("New Quiz 1: ");   break;
        case 3: p->quiz2 = readScore("New Quiz 2: ");   break;
        case 4: p->quiz3 = readScore("New Quiz 3: ");   break;
        case 5: p->exam  = readScore("New Exam: ");     break;
    }
    computeGrade(p);
    printf("Updated! %s now has an average of %.2f (%s)\n",
           p->name, p->average, p->remarks);
}

/* Lets the user choose which student to update (refuses if list is empty). */
void chooseAndUpdate(struct Student list[], int n)
{
    int pos;

    if (n == 0) {
        printf("\nNothing to update. The list is empty.\n");
        return;
    }
    displayAll(list, n);
    pos = readIntInRange("\nRecord number to update: ", 1, n);
    updateStudent(&list[pos - 1]);
}

/* Deletes one student and shifts the rest up. Whole structs are copied
   in one line. n is a pointer so the caller's count goes down by one. */
void deleteStudent(struct Student list[], int *n)
{
    int pos, i;

    if (*n == 0) {
        printf("\nNothing to delete. The list is empty.\n");
        return;
    }
    displayAll(list, *n);
    pos = readIntInRange("\nRecord number to delete: ", 1, *n);

    printf("Deleted %s.\n", list[pos - 1].name);
    for (i = pos - 1; i < *n - 1; i++)
        list[i] = list[i + 1];              /* one line moves ALL fields */
    (*n)--;
}

/* Finds students whose name contains the typed text (any letter case). */
void searchByName(const struct Student list[], int n)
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
        if (containsIgnoreCase(list[i].name, keyword)) {
            if (!found)
                printHeader();
            printRow(i + 1, &list[i]);
            found++;
        }
    }
    if (found == 0)
        printf("No student matches \"%s\".\n", keyword);
    else
        printf("%d match(es) found.\n", found);
}

/* Selection sort by name, A to Z. Swaps WHOLE structures, so a student's
   name and scores can never get separated. */
void sortByName(struct Student list[], int n)
{
    int i, j;
    struct Student temp;

    if (n == 0) {
        printf("\nNothing to sort. The list is empty.\n");
        return;
    }
    for (i = 0; i < n - 1; i++)
        for (j = i + 1; j < n; j++)
            if (strcmp(list[j].name, list[i].name) < 0) {
                temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }

    printf("\nSorted by name (A-Z).\n");
    displayAll(list, n);
}

/* Selection sort by weighted average, highest first (swaps whole structs). */
void sortByAverage(struct Student list[], int n)
{
    int i, j;
    struct Student temp;

    if (n == 0) {
        printf("\nNothing to sort. The list is empty.\n");
        return;
    }
    for (i = 0; i < n - 1; i++)
        for (j = i + 1; j < n; j++)
            if (list[j].average > list[i].average) {
                temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }

    printf("\nSorted by weighted average (highest first).\n");
    displayAll(list, n);
}

/* class statistics - class average, top and lowest
   student, and how many passed or failed. */
void showStatistics(const struct Student list[], int n)
{
    int   i, passed = 0;
    float sum = 0.0f;
    const struct Student *top;      /* pointers to the best and worst record */
    const struct Student *low;

    if (n == 0) {
        printf("\nNo records. Cannot compute statistics.\n");
        return;
    }
    top = &list[0];
    low = &list[0];
    for (i = 0; i < n; i++) {
        sum += list[i].average;
        if (list[i].average > top->average) top = &list[i];
        if (list[i].average < low->average) low = &list[i];
        if (strcmp(list[i].remarks, "Passed") == 0) passed++;
    }

    printf("\n--- Class Statistics ---\n");
    printf("Number of students : %d\n", n);
    printf("Class average      : %.2f\n", sum / n);
    printf("Highest            : %s (%.2f)\n", top->name, top->average);
    printf("Lowest             : %s (%.2f)\n", low->name, low->average);
    printf("Passed             : %d (%.1f%%)\n", passed, passed * 100.0f / n);
    printf("Failed             : %d (%.1f%%)\n", n - passed, (n - passed) * 100.0f / n);
}
