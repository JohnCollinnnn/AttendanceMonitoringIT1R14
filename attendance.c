/*==========================================================================
  PROJECT   : Attendance Monitoring System (Sequential File Handling in C)
  COURSE    : IT112 - Computer Programming 1
  INSTRUCTOR: Ralph Angelo E. Baguio
  GROUP     : Jefson Macarayan
              Errol Sevilla
              James Kyle Claridad
              Hadji Kim Macasarte
              Carlyn Dagamac
              John Collin Ebajay

  DESCRIPTION:
  Records student attendance in a plain text file. New records are APPENDED
  to the end of the file, and records are always READ from the top to the
  bottom, so they appear in the order they were added (sequential access).

  FILE FORMAT (one record per line):   Name|YYYY-MM-DD|Status
  STATUS CODES: P = Present, L = Late, A = Absent
==========================================================================*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>

/*------------------------------ CONSTANTS --------------------------------*/
#define FILE_NAME   "attendance.txt"  /* name of the sequential text file   */
#define MAX_RECORDS 500               /* maximum records the program holds  */
#define NAME_LEN    50                /* max characters in a name (with \0) */
#define DATE_LEN    11                /* "YYYY-MM-DD" + \0                  */
#define LINE_LEN    128               /* buffer size for one line of file   */

/*-------------------------- FUNCTION PROTOTYPES --------------------------*/
void displayMenu(void);
int  getMenuChoice(void);
void clearBuffer(void);
void readLine(char *buffer, int size);

int  isLeapYear(int year);
int  isValidDate(const char *date);
int  isValidName(const char *name);
int  equalsIgnoreCase(const char *a, const char *b);
int  containsIgnoreCase(const char *text, const char *key);
const char *getStatusText(char status);

int  loadRecords(char names[][NAME_LEN], char dates[][DATE_LEN],
                 char statuses[], int max);
int  isDuplicate(char names[][NAME_LEN], char dates[][DATE_LEN],
                 int total, const char *name, const char *date);
void printTableHeader(void);
void printRecordRow(int no, const char *name, const char *date, char status);

void addRecords(void);
void viewRecords(void);
void searchByName(void);
void viewByDate(void);
void showSummary(void);

/*==========================================================================
  FUNCTION : main
  PURPOSE  : Shows the menu repeatedly (do-while) and calls the function
             chosen by the user (switch) until the user selects Exit.
==========================================================================*/
int main(void)
{
    int choice;   /* stores the menu option entered by the user */

/*=========================JEFSON==============================*/
    printf("==========================================\n");
    printf("   ATTENDANCE MONITORING SYSTEM  (C)      \n");
    printf("==========================================\n");

    do {
        displayMenu();
        choice = getMenuChoice();

        switch (choice) {
            case 1: addRecords();    break;
            case 2: viewRecords();   break;
            case 3: searchByName();  break;
            case 4: viewByDate();    break;
            case 5: showSummary();   break;
            case 6: printf("\nThank you for using the system. Goodbye!\n");
                    break;
            default: printf("\nInvalid choice. Please enter 1 to 6.\n");
        }
    } while (choice != 6);

    return 0;
}

/*==========================================================================
  FUNCTION : displayMenu
  PURPOSE  : Prints the list of options.
  INPUT    : none
  OUTPUT   : menu text on screen
==========================================================================*/
void displayMenu(void)
{
    printf("\n---------------- MAIN MENU ----------------\n");
    printf("  1. Add attendance records\n");
    printf("  2. View all records\n");
    printf("  3. Search records by student name\n");
    printf("  4. View records by date\n");
    printf("  5. View attendance summary\n");
    printf("  6. Exit\n");
    printf("-------------------------------------------\n");
}

/*==========================================================================
  FUNCTION : getMenuChoice
  PURPOSE  : Reads the menu option. Returns -1 if the user typed a non-number.
  INPUT    : an integer from the keyboard
  OUTPUT   : the chosen number (or -1 if invalid)
==========================================================================*/
int getMenuChoice(void)
{
    int choice;

    printf("Enter your choice (1-6): ");
    if (scanf("%d", &choice) != 1) {
        choice = -1;
    }
    clearBuffer();
    return choice;
}

/*==========================================================================
  FUNCTION : clearBuffer
  PURPOSE  : Throws away leftover characters (like Enter) in the input buffer
             so the next read is not skipped.
==========================================================================*/
void clearBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* keep discarding characters */
    }
}

/*==========================================================================
  FUNCTION : readLine
  PURPOSE  : Safely reads a whole line (spaces allowed) and removes '\n'.
  INPUT    : buffer to fill, size of the buffer
  OUTPUT   : the text stored in buffer
==========================================================================*/
void readLine(char *buffer, int size)
{
    int len;

    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }

    len = (int)strcspn(buffer, "\n");
    if (buffer[len] == '\n') {
        buffer[len] = '\0';      /* remove the newline */
    } else {
        clearBuffer();           /* input was too long: discard the rest */
    }
}

/*==========================================================================
  FUNCTION : isLeapYear
  PURPOSE  : Uses arithmetic (modulus) to check if a year is a leap year.
  OUTPUT   : 1 if leap year, 0 if not
==========================================================================*/
int isLeapYear(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

/*==========================================================================
  FUNCTION : isValidDate
  PURPOSE  : Checks that the text is a real date in the form YYYY-MM-DD.
  INPUT    : date string
  OUTPUT   : 1 if valid, 0 if invalid
==========================================================================*/

/*=========================KYLE==============================*/

int isValidDate(const char *date)
{
    int year, month, day, i;
    int daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (strlen(date) != 10) {
        return 0;
    }

    /* positions 4 and 7 must be '-', all others must be digits */
    for (i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            if (date[i] != '-') {
                return 0;
            }
        } else if (!isdigit((unsigned char)date[i])) {
            return 0;
        }
    }

    sscanf(date, "%d-%d-%d", &year, &month, &day);

    if (year < 2000 || year > 2100 || month < 1 || month > 12) {
        return 0;
    }
    if (month == 2 && isLeapYear(year)) {
        daysInMonth[1] = 29;
    }
    return (day >= 1 && day <= daysInMonth[month - 1]);
}

/*==========================================================================
  FUNCTION : isValidName
  PURPOSE  : A name must not be empty or blank and must not contain '|'
             (because '|' separates the fields in the file).
  OUTPUT   : 1 if valid, 0 if invalid
==========================================================================*/
int isValidName(const char *name)
{
    int i, hasLetter = 0;

    for (i = 0; name[i] != '\0'; i++) {
        if (name[i] == '|') {
            return 0;
        }
        if (!isspace((unsigned char)name[i])) {
            hasLetter = 1;
        }
    }
    return hasLetter;
}

/*==========================================================================
  FUNCTION : equalsIgnoreCase
  PURPOSE  : Compares two strings without caring about upper/lower case.
  OUTPUT   : 1 if equal, 0 if different
==========================================================================*/
int equalsIgnoreCase(const char *a, const char *b)
{
    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == *b;
}

/*==========================================================================
  FUNCTION : containsIgnoreCase
  PURPOSE  : Checks if 'key' appears inside 'text' (ignores letter case).
  OUTPUT   : 1 if found, 0 if not found
==========================================================================*/
int containsIgnoreCase(const char *text, const char *key)
{
    char lowerText[NAME_LEN], lowerKey[NAME_LEN];
    int i;

    for (i = 0; text[i] != '\0' && i < NAME_LEN - 1; i++) {
        lowerText[i] = (char)tolower((unsigned char)text[i]);
    }
    lowerText[i] = '\0';

    for (i = 0; key[i] != '\0' && i < NAME_LEN - 1; i++) {
        lowerKey[i] = (char)tolower((unsigned char)key[i]);
    }
    lowerKey[i] = '\0';

    return strstr(lowerText, lowerKey) != NULL;
}

/*==========================================================================
  FUNCTION : getStatusText
  PURPOSE  : Converts a status code (P/L/A) to a readable word.
==========================================================================*/
const char *getStatusText(char status)
{
    switch (status) {
        case 'P': return "Present";
        case 'L': return "Late";
        case 'A': return "Absent";
        default:  return "Unknown";
    }
}

/*==========================================================================
  FUNCTION : loadRecords
  PURPOSE  : Opens the file in READ mode and reads it from top to bottom
             (sequentially), storing each record in parallel arrays.
             Records stay in the same order they were saved.
  INPUT    : arrays to fill and the maximum number of records
  OUTPUT   : number of records loaded (0 if file does not exist yet)
==========================================================================*/
int loadRecords(char names[][NAME_LEN], char dates[][DATE_LEN],
                char statuses[], int max)
{
    /*=========================HADJI==============================*/
    FILE *fp = fopen(FILE_NAME, "r");   /* "r" = read mode */
    char line[LINE_LEN];
    int total = 0;

    if (fp == NULL) {
        return 0;                       /* file not created yet */
    }

    while (total < max && fgets(line, sizeof(line), fp) != NULL) {
        /* split "Name|Date|Status" into three parts */
        if (sscanf(line, "%49[^|]|%10[^|]|%c",
                   names[total], dates[total], &statuses[total]) == 3) {
            total++;
        }
    }

    fclose(fp);
    return total;
}

/*==========================================================================
  FUNCTION : isDuplicate
  PURPOSE  : Checks whether a student already has a record for that date.
  OUTPUT   : 1 if a duplicate exists, 0 if not
==========================================================================*/
int isDuplicate(char names[][NAME_LEN], char dates[][DATE_LEN],
                int total, const char *name, const char *date)
{
    int i;

    for (i = 0; i < total; i++) {
        if (equalsIgnoreCase(names[i], name) && strcmp(dates[i], date) == 0) {
            return 1;
        }
    }
    return 0;
}

/*==========================================================================
  FUNCTION : printTableHeader / printRecordRow
  PURPOSE  : Prints the column titles and one formatted row of a record.
==========================================================================*/
void printTableHeader(void)
{
    printf("\n%-5s %-30s %-12s %s\n", "No.", "Student Name", "Date", "Status");
    printf("---------------------------------------------------------\n");
}

void printRecordRow(int no, const char *name, const char *date, char status)
{
    printf("%-5d %-30s %-12s %s\n", no, name, date, getStatusText(status));
}

/*==========================================================================
  FUNCTION : addRecords
  PURPOSE  : Asks how many records to add, then validates and APPENDS each
             one to the end of the file (append mode keeps old records).
  INPUT    : number of records, then name, date and status per record
  OUTPUT   : records saved to attendance.txt
==========================================================================*/
void addRecords(void)
{
    char names[MAX_RECORDS][NAME_LEN];
    char dates[MAX_RECORDS][DATE_LEN];
    char statuses[MAX_RECORDS];
    char name[NAME_LEN], date[DATE_LEN], statusInput[8];
    char status = ' ';
    int total, count, added = 0, valid;
    FILE *fp;

    total = loadRecords(names, dates, statuses, MAX_RECORDS);

    printf("\nHow many records do you want to add? ");
    if (scanf("%d", &count) != 1 || count < 1) {
        clearBuffer();
        printf("Invalid number.\n");
        return;
    }
    clearBuffer();

    if (total + count > MAX_RECORDS) {
        printf("Not enough space. Only %d more record(s) can be stored.\n",
               MAX_RECORDS - total);
        return;
    }

    fp = fopen(FILE_NAME, "a");         /* "a" = append mode */
    if (fp == NULL) {
        printf("Error: cannot open the file.\n");
        return;
    }

    while (added < count) {
        printf("\n--- Record %d of %d ---\n", added + 1, count);

        /* Student name (repeat until valid) */
        do {
            printf("Student name: ");
            readLine(name, NAME_LEN);
            valid = isValidName(name);
            if (!valid) {
                printf("  Invalid name. Do not leave it blank or use '|'.\n");
            }
        } while (!valid);

        /* Date (repeat until valid) */
        do {
            printf("Date (YYYY-MM-DD): ");
            readLine(date, DATE_LEN);
            valid = isValidDate(date);
            if (!valid) {
                printf("  Invalid date. Example: 2026-12-15\n");
            }
        } while (!valid);

        /* Status (repeat until P, L or A) */
        do {
            printf("Status (P = Present, L = Late, A = Absent): ");
            readLine(statusInput, sizeof(statusInput));
            valid = 0;
            if (strlen(statusInput) == 1) {
                status = (char)toupper((unsigned char)statusInput[0]);
                valid = (status == 'P' || status == 'L' || status == 'A');
            }
            if (!valid) {
                printf("  Invalid status. Enter P, L or A only.\n");
            }
        } while (!valid);

        /* Do not allow the same student twice on the same date */
        if (isDuplicate(names, dates, total, name, date)) {
            printf("  Record already exists for %s on %s. Try another.\n",
                   name, date);
            continue;                   /* ask for this record again */
        }

        /* Write one line to the end of the file */
        fprintf(fp, "%s|%s|%c\n", name, date, status);

        /* Remember it so duplicates in this same session are detected */
        strcpy(names[total], name);
        strcpy(dates[total], date);
        statuses[total] = status;
        total++;
        added++;
    }

    fclose(fp);
    printf("\n%d record(s) saved successfully.\n", added);
}

/*==========================================================================
  FUNCTION : viewRecords
  PURPOSE  : Reads the file from top to bottom and displays every record
             in the order it was added.
==========================================================================*/
void viewRecords(void)
{
    char names[MAX_RECORDS][NAME_LEN];
    char dates[MAX_RECORDS][DATE_LEN];
    char statuses[MAX_RECORDS];
    int total, i;

    total = loadRecords(names, dates, statuses, MAX_RECORDS);

    if (total == 0) {
        printf("\nNo records found yet. Add some first (option 1).\n");
        return;
    }

    printTableHeader();
    for (i = 0; i < total; i++) {
        printRecordRow(i + 1, names[i], dates[i], statuses[i]);
    }
    printf("\nTotal records: %d\n", total);
}
/*=========================ERROL==============================*/
/*==========================================================================
  FUNCTION : searchByName
  PURPOSE  : Sequentially searches every record for a name (or part of a
             name) and shows the matches with a small attendance summary.
==========================================================================*/
void searchByName(void)
{
    char names[MAX_RECORDS][NAME_LEN];
    char dates[MAX_RECORDS][DATE_LEN];
    char statuses[MAX_RECORDS];
    char key[NAME_LEN];
    int total, i, matches = 0;
    int present = 0, late = 0, absent = 0;
    double rate;

    total = loadRecords(names, dates, statuses, MAX_RECORDS);
    if (total == 0) {
        printf("\nNo records found yet.\n");
        return;
    }

    printf("\nEnter name to search: ");
    readLine(key, NAME_LEN);
    if (strlen(key) == 0) {
        printf("Search text cannot be empty.\n");
        return;
    }

    for (i = 0; i < total; i++) {
        if (containsIgnoreCase(names[i], key)) {
            if (matches == 0) {
                printTableHeader();
            }
            matches++;
            printRecordRow(matches, names[i], dates[i], statuses[i]);

            if (statuses[i] == 'P')      present++;
            else if (statuses[i] == 'L') late++;
            else if (statuses[i] == 'A') absent++;
        }
    }

    if (matches == 0) {
        printf("\nNo record matches \"%s\".\n", key);
        return;
    }

    rate = (present + late) * 100.0 / matches;   /* late counts as attended */
    printf("\nMatches: %d | Present: %d | Late: %d | Absent: %d\n",
           matches, present, late, absent);
    printf("Attendance rate: %.2f%%\n", rate);
}

/*==========================================================================
  FUNCTION : viewByDate
  PURPOSE  : Shows all records that match a date entered by the user.
==========================================================================*/
void viewByDate(void)
{
    char names[MAX_RECORDS][NAME_LEN];
    char dates[MAX_RECORDS][DATE_LEN];
    char statuses[MAX_RECORDS];
    char date[DATE_LEN];
    int total, i, matches = 0;

    total = loadRecords(names, dates, statuses, MAX_RECORDS);
    if (total == 0) {
        printf("\nNo records found yet.\n");
        return;
    }

    do {
        printf("\nEnter date (YYYY-MM-DD): ");
        readLine(date, DATE_LEN);
        if (!isValidDate(date)) {
            printf("  Invalid date. Example: 2026-12-15\n");
        }
    } while (!isValidDate(date));

    for (i = 0; i < total; i++) {
        if (strcmp(dates[i], date) == 0) {
            if (matches == 0) {
                printTableHeader();
            }
            matches++;
            printRecordRow(matches, names[i], dates[i], statuses[i]);
        }
    }

    if (matches == 0) {
        printf("\nNo records found for %s.\n", date);
    } else {
        printf("\nTotal records on %s: %d\n", date, matches);
    }
}
/*=========================CARLYN==============================*/
/*==========================================================================
  FUNCTION : showSummary
  PURPOSE  : Counts Present/Late/Absent overall and for each student, then
             computes attendance rates using arithmetic operations.
==========================================================================*/
void showSummary(void)
{
    char names[MAX_RECORDS][NAME_LEN];
    char dates[MAX_RECORDS][DATE_LEN];
    char statuses[MAX_RECORDS];

    char students[MAX_RECORDS][NAME_LEN];  /* list of unique students     */
    int presentCount[MAX_RECORDS] = {0};   /* per-student totals          */
    int lateCount[MAX_RECORDS]    = {0};
    int absentCount[MAX_RECORDS]  = {0};

    int total, studentCount = 0, i, j, index;
    int totalP = 0, totalL = 0, totalA = 0, days;
    double rate;

    total = loadRecords(names, dates, statuses, MAX_RECORDS);
    if (total == 0) {
        printf("\nNo records found yet.\n");
        return;
    }

    /* Go through every record and tally it for its student */
    for (i = 0; i < total; i++) {
        index = -1;
        for (j = 0; j < studentCount; j++) {
            if (equalsIgnoreCase(students[j], names[i])) {
                index = j;
                break;
            }
        }
        if (index == -1) {                 /* new student: add to the list */
            strcpy(students[studentCount], names[i]);
            index = studentCount;
            studentCount++;
        }

        switch (statuses[i]) {
            case 'P': presentCount[index]++; totalP++; break;
            case 'L': lateCount[index]++;    totalL++; break;
            case 'A': absentCount[index]++;  totalA++; break;
        }
    }

    /* Overall summary */
    rate = (totalP + totalL) * 100.0 / total;
    printf("\n=========== OVERALL SUMMARY ===========\n");
    printf("Total records  : %d\n", total);
    printf("Total students : %d\n", studentCount);
    printf("Present        : %d\n", totalP);
    printf("Late           : %d\n", totalL);
    printf("Absent         : %d\n", totalA);
    printf("Attendance rate: %.2f%%\n", rate);

    /* Per-student summary */
    printf("\n%-30s %5s %8s %5s %7s %8s\n",
           "Student", "Days", "Present", "Late", "Absent", "Rate");
    printf("----------------------------------------------------------------------\n");
    for (i = 0; i < studentCount; i++) {
        days = presentCount[i] + lateCount[i] + absentCount[i];
        rate = (presentCount[i] + lateCount[i]) * 100.0 / days;
        printf("%-30s %5d %8d %5d %7d %7.2f%%\n",
               students[i], days, presentCount[i],
               lateCount[i], absentCount[i], rate);
    }
}
