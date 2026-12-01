#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *studentName;
    char rollNumber[15];
    char seatNumber[12];
    int hallNumber;
} Seat;

int isValidRoll(const char *roll) {
    int len = (int)strlen(roll);
    if (len < 6 || len > 12) return 0;

    for (int i = 0; i < len; i++) {
        if (!isalnum((unsigned char)roll[i])) {
            return 0;
        }
    }
    return 1;
}

int rollsEqualIgnoreCase(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) {
            return 0;
        }
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

int compareRollsIgnoreCase(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        char ca = (char)tolower((unsigned char)a[i]);
        char cb = (char)tolower((unsigned char)b[i]);
        if (ca != cb) return (ca < cb) ? -1 : 1;
        i++;
    }
    if (a[i] == '\0' && b[i] == '\0') return 0;
    return (a[i] == '\0') ? -1 : 1;
}

void sortSeatsByRoll(Seat *seats, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (compareRollsIgnoreCase(seats[j].rollNumber, seats[j + 1].rollNumber) > 0) {
                Seat temp = seats[j];
                seats[j] = seats[j + 1];
                seats[j + 1] = temp;
            }
        }
    }
}

void assignSeats(Seat *seats, int count, int hallCapacity) {
    for (int i = 0; i < count; i++) {
        int hall = (i / hallCapacity) + 1;
        int seatInHall = (i % hallCapacity) + 1;
        seats[i].hallNumber = hall;
        sprintf(seats[i].seatNumber, "H%d-S%02d", hall, seatInHall);
    }
}

void displayByHall(Seat *seats, int count) {
    if (count == 0) {
        printf("\nNo students registered.\n");
        return;
    }
    int currentHall = -1;
    for (int i = 0; i < count; i++) {
        if (seats[i].hallNumber != currentHall) {
            currentHall = seats[i].hallNumber;
            printf("\n=== Hall %d ===\n", currentHall);
        }
        printf("Seat: %-8s | Roll: %-12s | Name: %s\n",
               seats[i].seatNumber, seats[i].rollNumber, seats[i].studentName);
    }
}

int main() {
    int capacity = 2;
    int count = 0;
    int hallCapacity;

    printf("Enter exam hall capacity: ");
    scanf("%d", &hallCapacity);

    // 1. Dynamically allocate initial array
    Seat *seats = (Seat *)malloc(capacity * sizeof(Seat));
    if (!seats) return 1;

    int choice;
    do {
        printf("\n1. Add Student\n2. Remove Student\n3. Search by Roll\n4. Sort & Display Seating Plan\n0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            char nameBuf[100];
            char rollBuf[15];

            printf("Enter Student Name: ");
            scanf(" %99[^\n]", nameBuf);

            printf("Enter Roll Number (6-12 alphanumeric chars): ");
            scanf(" %14s", rollBuf);

            // 2 & 6. Validate roll & reject duplicates
            if (!isValidRoll(rollBuf)) {
                printf("Invalid roll number!\n");
                continue;
            }

            int dup = 0;
            for (int i = 0; i < count; i++) {
                if (rollsEqualIgnoreCase(seats[i].rollNumber, rollBuf)) {
                    dup = 1;
                    break;
                }
            }
            if (dup) {
                printf("Duplicate roll number rejected!\n");
                continue;
            }

            // 5. Expand with realloc if needed
            if (count == capacity) {
                capacity *= 2;
                Seat *temp = (Seat *)realloc(seats, capacity * sizeof(Seat));
                if (!temp) {
                    printf("Memory reallocation failed.\n");
                    break;
                }
                seats = temp;
            }

            // 3. Allocate exact length for studentName
            seats[count].studentName = (char *)malloc(strlen(nameBuf) + 1);
            strcpy(seats[count].studentName, nameBuf);
            strcpy(seats[count].rollNumber, rollBuf);
            count++;

            // 9 & 4. Sort and assign seats
            sortSeatsByRoll(seats, count);
            assignSeats(seats, count, hallCapacity);
            printf("Student added and seats updated.\n");

        } else if (choice == 2) {
            // 7. Remove student, free name, shift left, shrink with realloc, regenerate seats
            char targetRoll[15];
            printf("Enter Roll Number to remove: ");
            scanf(" %14s", targetRoll);

            int found = -1;
            for (int i = 0; i < count; i++) {
                if (rollsEqualIgnoreCase(seats[i].rollNumber, targetRoll)) {
                    found = i;
                    break;
                }
            }

            if (found == -1) {
                printf("Roll number not found.\n");
            } else {
                free(seats[found].studentName);
                for (int i = found; i < count - 1; i++) {
                    seats[i] = seats[i + 1];
                }
                count--;

                if (count > 0) {
                    Seat *temp = (Seat *)realloc(seats, count * sizeof(Seat));
                    if (temp) {
                        seats = temp;
                        capacity = count;
                    }
                    assignSeats(seats, count, hallCapacity);
                }
                printf("Student removed and seats regenerated.\n");
            }

        } else if (choice == 3) {
            // 8. Search by roll number
            char searchRoll[15];
            printf("Enter Roll Number to search: ");
            scanf(" %14s", searchRoll);

            int found = 0;
            for (int i = 0; i < count; i++) {
                if (rollsEqualIgnoreCase(seats[i].rollNumber, searchRoll)) {
                    printf("Found -> Name: %s | Hall: %d | Seat: %s\n",
                           seats[i].studentName, seats[i].hallNumber, seats[i].seatNumber);
                    found = 1;
                    break;
                }
            }
            if (!found) printf("Student not found.\n");

        } else if (choice == 4) {
            // 9, 4, 10. Sort, assign, display by hall
            sortSeatsByRoll(seats, count);
            assignSeats(seats, count, hallCapacity);
            displayByHall(seats, count);
        }
    } while (choice != 0);

    // 11. Free every studentName then the array
    for (int i = 0; i < count; i++) {
        free(seats[i].studentName);
    }
    free(seats);

    return 0;
}