/*
Project Title: Employee Time Log
Student Name: Marriane Demple Cagape
Section: BSIT 1A
Date: December 4, 2026
Phase 1: Parallel Arrays and Strings
*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_EMP 100
#define NAME_LEN 50
#define TIME_LEN 6

char employee[MAX_EMP][NAME_LEN];
char timeIn[MAX_EMP][TIME_LEN];
char timeOut[MAX_EMP][TIME_LEN];
float hoursWorked[MAX_EMP];
int n = 5;

void loadSamples(void);
void displayAll(void);
void addEmployee(void);
void updateEmployee(void);
void deleteEmployee(void);
void searchEmployee(void);
void sortByName(void);
void sortByHours(void);
void calculateHours(int i);
int validTime(const char time[]);
int getTimeMinutes(const char time[]);
void readLine(char text[], int size);
int readChoice(void);
void swapRecords(int a, int b);
void showMenu(void);

/* Reads one line of text and removes the newline character. */
void readLine(char text[], int size) {
    if (fgets(text, size, stdin) != NULL) {
        text[strcspn(text, "\n")] = '\0';
    } else {
        text[0] = '\0';
    }
}

/* Reads a menu choice and rejects non-numeric input. */
int readChoice(void) {
    char input[20];
    char *end;
    long value;

    readLine(input, sizeof(input));
    value = strtol(input, &end, 10);

    if (input[0] == '\0' || *end != '\0') {
        return -1;
    }
    if (value < 0 || value > 1000000) {
        return -1;
    }
    return (int)value;
}

/* Checks whether a time is written in valid 24-hour HH:MM format. */
int validTime(const char time[]) {
    int hour, minute;

    if (strlen(time) != 5 || time[2] != ':') {
        return 0;
    }
    if (!isdigit((unsigned char)time[0]) ||
        !isdigit((unsigned char)time[1]) ||
        !isdigit((unsigned char)time[3]) ||
        !isdigit((unsigned char)time[4])) {
        return 0;
    }

    hour = (time[0] - '0') * 10 + (time[1] - '0');
    minute = (time[3] - '0') * 10 + (time[4] - '0');

    return hour >= 0 && hour <= 23 && minute >= 0 && minute <= 59;
}

/* Converts HH:MM into the number of minutes after midnight. */
int getTimeMinutes(const char time[]) {
    int hour = (time[0] - '0') * 10 + (time[1] - '0');
    int minute = (time[3] - '0') * 10 + (time[4] - '0');
    return hour * 60 + minute;
}

/* Computes the hours between time in and time out. */
void calculateHours(int i) {
    int inMinutes = getTimeMinutes(timeIn[i]);
    int outMinutes = getTimeMinutes(timeOut[i]);

    if (outMinutes < inMinutes) {
        outMinutes += 24 * 60;
    }
    hoursWorked[i] = (float)(outMinutes - inMinutes) / 60.0f;
}

/* Loads five example employee records when the program starts. */
void loadSamples(void) {
    strcpy(employee[0], "Juan Dela Cruz");
    strcpy(timeIn[0], "08:00");
    strcpy(timeOut[0], "17:00");

    strcpy(employee[1], "Maria Santos");
    strcpy(timeIn[1], "09:00");
    strcpy(timeOut[1], "18:00");

    strcpy(employee[2], "Pedro Garcia");
    strcpy(timeIn[2], "07:30");
    strcpy(timeOut[2], "16:30");

    strcpy(employee[3], "Ana Reyes");
    strcpy(timeIn[3], "08:30");
    strcpy(timeOut[3], "17:30");

    strcpy(employee[4], "Mark Flores");
    strcpy(timeIn[4], "10:00");
    strcpy(timeOut[4], "19:00");

    for (int i = 0; i < n; i++) {
        calculateHours(i);
    }
}

/* Displays all employee records in aligned columns. */
void displayAll(void) {
    if (n == 0) {
        printf("\nNo employee records found.\n");
        return;
    }

    printf("\n================ EMPLOYEE TIME LOG ================\n");
    printf("%-5s %-25s %-12s %-12s %-12s\n",
           "No.", "Employee Name", "Time In", "Time Out", "Hours");
    printf("-----------------------------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("%-5d %-25s %-12s %-12s %-12.2f\n",
               i + 1, employee[i], timeIn[i], timeOut[i], hoursWorked[i]);
    }

    printf("-----------------------------------------------------------------------\n");
    printf("Total Employees: %d\n", n);
}

/* Adds a new employee record at the end of the arrays. */
void addEmployee(void) {
    char name[NAME_LEN];
    char tin[TIME_LEN];
    char tout[TIME_LEN];

    if (n >= MAX_EMP) {
        printf("\nEmployee list is full.\n");
        return;
    }

    printf("\nEnter employee name: ");
    readLine(name, NAME_LEN);
    if (name[0] == '\0') {
        printf("Name cannot be empty.\n");
        return;
    }

    printf("Enter time in (HH:MM): ");
    readLine(tin, TIME_LEN);
    if (!validTime(tin)) {
        printf("Invalid time. Use 24-hour HH:MM format.\n");
        return;
    }

    printf("Enter time out (HH:MM): ");
    readLine(tout, TIME_LEN);
    if (!validTime(tout)) {
        printf("Invalid time. Use 24-hour HH:MM format.\n");
        return;
    }

    strcpy(employee[n], name);
    strcpy(timeIn[n], tin);
    strcpy(timeOut[n], tout);
    calculateHours(n);
    n++;

    printf("Employee record added successfully.\n");
}

/* Updates one selected field of an existing employee record. */
void updateEmployee(void) {
    int index, choice;
    char temp[NAME_LEN];

    if (n == 0) {
        printf("\nNo records to update.\n");
        return;
    }

    displayAll();
    printf("\nEnter record number to update: ");
    index = readChoice() - 1;

    if (index < 0 || index >= n) {
        printf("Invalid record number.\n");
        return;
    }

    printf("\n1. Employee Name\n2. Time In\n3. Time Out\nChoose field: ");
    choice = readChoice();

    if (choice == 1) {
        printf("Enter new employee name: ");
        readLine(temp, NAME_LEN);
        if (temp[0] == '\0') {
            printf("Name cannot be empty.\n");
            return;
        }
        strcpy(employee[index], temp);
    } else if (choice == 2) {
        printf("Enter new time in (HH:MM): ");
        readLine(temp, TIME_LEN);
        if (!validTime(temp)) {
            printf("Invalid time format.\n");
            return;
        }
        strcpy(timeIn[index], temp);
        calculateHours(index);
    } else if (choice == 3) {
        printf("Enter new time out (HH:MM): ");
        readLine(temp, TIME_LEN);
        if (!validTime(temp)) {
            printf("Invalid time format.\n");
            return;
        }
        strcpy(timeOut[index], temp);
        calculateHours(index);
    } else {
        printf("Invalid field choice.\n");
        return;
    }

    printf("Record updated successfully.\n");
}

/* Deletes a record and shifts later array elements one position left. */
void deleteEmployee(void) {
    int index;

    if (n == 0) {
        printf("\nNo records to delete.\n");
        return;
    }

    displayAll();
    printf("\nEnter record number to delete: ");
    index = readChoice() - 1;

    if (index < 0 || index >= n) {
        printf("Invalid record number.\n");
        return;
    }

    for (int i = index; i < n - 1; i++) {
        strcpy(employee[i], employee[i + 1]);
        strcpy(timeIn[i], timeIn[i + 1]);
        strcpy(timeOut[i], timeOut[i + 1]);
        hoursWorked[i] = hoursWorked[i + 1];
    }

    n--;
    printf("Employee record deleted successfully.\n");
}

/* Searches employee names without case sensitivity; partial matches are allowed. */
void searchEmployee(void) {
    char search[NAME_LEN];
    char nameCopy[NAME_LEN];
    char searchCopy[NAME_LEN];
    int found = 0;

    if (n == 0) {
        printf("\nNo records to search.\n");
        return;
    }

    printf("\nEnter employee name to search: ");
    readLine(search, NAME_LEN);
    if (search[0] == '\0') {
        printf("Search text cannot be empty.\n");
        return;
    }

    strcpy(searchCopy, search);
    for (int j = 0; searchCopy[j] != '\0'; j++) {
        searchCopy[j] = (char)tolower((unsigned char)searchCopy[j]);
    }

    printf("\nSearch Results:\n");
    for (int i = 0; i < n; i++) {
        strcpy(nameCopy, employee[i]);
        for (int j = 0; nameCopy[j] != '\0'; j++) {
            nameCopy[j] = (char)tolower((unsigned char)nameCopy[j]);
        }

        if (strstr(nameCopy, searchCopy) != NULL) {
            printf("%d. %s | In: %s | Out: %s | Hours: %.2f\n",
                   i + 1, employee[i], timeIn[i], timeOut[i], hoursWorked[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("Employee not found.\n");
    }
}

/* Swaps every parallel-array field so employee records stay paired. */
void swapRecords(int a, int b) {
    char tempName[NAME_LEN];
    char tempIn[TIME_LEN];
    char tempOut[TIME_LEN];
    float tempHours;

    strcpy(tempName, employee[a]);
    strcpy(employee[a], employee[b]);
    strcpy(employee[b], tempName);

    strcpy(tempIn, timeIn[a]);
    strcpy(timeIn[a], timeIn[b]);
    strcpy(timeIn[b], tempIn);

    strcpy(tempOut, timeOut[a]);
    strcpy(timeOut[a], timeOut[b]);
    strcpy(timeOut[b], tempOut);

    tempHours = hoursWorked[a];
    hoursWorked[a] = hoursWorked[b];
    hoursWorked[b] = tempHours;
}

/* Sorts employee records alphabetically from A to Z. */
void sortByName(void) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (strcmp(employee[j], employee[j + 1]) > 0) {
                swapRecords(j, j + 1);
            }
        }
    }
    printf("\nRecords sorted by employee name (A-Z).\n");
    displayAll();
}

/* Sorts employee records by hours worked, from lowest to highest. */
void sortByHours(void) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (hoursWorked[j] > hoursWorked[j + 1]) {
                swapRecords(j, j + 1);
            }
        }
    }
    printf("\nRecords sorted by hours worked (lowest first).\n");
    displayAll();
}

/* Prints the available program operations. */
void showMenu(void) {
    printf("\n========== EMPLOYEE TIME LOG SYSTEM ==========\n");
    printf("1. Add Employee Record\n");
    printf("2. Display All Records\n");
    printf("3. Update Employee Record\n");
    printf("4. Delete Employee Record\n");
    printf("5. Search Employee\n");
    printf("6. Sort by Employee Name (A-Z)\n");
    printf("7. Sort by Hours Worked\n");
    printf("8. Exit\n");
    printf("==============================================\n");
    printf("Enter your choice: ");
}

/* Starts Phase 1 and repeats the menu until Exit is selected. */
int main(void) {
    int choice;

    loadSamples();

    do {
        showMenu();
        choice = readChoice();

        switch (choice) {
            case 1: addEmployee(); break;
            case 2: displayAll(); break;
            case 3: updateEmployee(); break;
            case 4: deleteEmployee(); break;
            case 5: searchEmployee(); break;
            case 6: sortByName(); break;
            case 7: sortByHours(); break;
            case 8: printf("\nThank you for using Employee Time Log!\n"); break;
            default: printf("\nInvalid choice. Please select 1-8.\n"); break;
        }
    } while (choice != 8);

    return 0;
}
