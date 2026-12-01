#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    char bookTitle[60];
    char memberID[10];
    Date checkoutTime;
    int returnDueDays;
    Date dueDate;
} Checkout;

int isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int daysInMonth(int month, int year) {
    int days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year)) return 29;
    return days[month];
}

// 3 & 4. Add returnDueDays day-by-day handling month lengths and leap years
void calculateDueDate(Checkout *c) {
    Date d = c->checkoutTime;
    for (int i = 0; i < c->returnDueDays; i++) {
        d.day++;
        if (d.day > daysInMonth(d.month, d.year)) {
            d.day = 1;
            d.month++;
            if (d.month > 12) {
                d.month = 1;
                d.year++;
            }
        }
    }
    c->dueDate = d;
}

// Helper: calculate days late (returns > 0 if today > dueDate)
int daysOverdue(Date due, Date today) {
    int late = 0;
    while (due.year < today.year ||
          (due.year == today.year && due.month < today.month) ||
          (due.year == today.year && due.month == today.month && due.day < today.day)) {
        due.day++;
        if (due.day > daysInMonth(due.month, due.year)) {
            due.day = 1;
            due.month++;
            if (due.month > 12) {
                due.month = 1;
                due.year++;
            }
        }
        late++;
    }
    return late;
}

int main() {
    int capacity = 2;
    int count = 0;
    Checkout *records = (Checkout *)malloc(capacity * sizeof(Checkout));
    if (!records) return 1;

    int choice;
    do {
        printf("\n1. Checkout Book\n2. Return Book\n3. Check Overdue & Fines\n4. Books per Member\n5. Display All Records\n0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            Checkout c;
            printf("Enter Member ID: ");
            scanf(" %9s", c.memberID);

            // 5. Enforce max 3 books per member
            int memberBooks = 0;
            for (int i = 0; i < count; i++) {
                if (strcmp(records[i].memberID, c.memberID) == 0) {
                    memberBooks++;
                }
            }
            if (memberBooks >= 3) {
                printf("Error: Member %s already has 3 books checked out.\n", c.memberID);
                continue;
            }

            printf("Enter Book Title: ");
            scanf(" %59[^\n]", c.bookTitle);
            printf("Enter Checkout Date (DD MM YYYY): ");
            scanf("%d %d %d", &c.checkoutTime.day, &c.checkoutTime.month, &c.checkoutTime.year);
            printf("Enter Return Period (days): ");
            scanf("%d", &c.returnDueDays);

            calculateDueDate(&c);

            // 2. Expand dynamically with realloc
            if (count == capacity) {
                capacity *= 2;
                Checkout *temp = (Checkout *)realloc(records, capacity * sizeof(Checkout));
                if (!temp) {
                    printf("Memory allocation failed.\n");
                    break;
                }
                records = temp;
            }
            records[count++] = c;
            printf("Checked out! Due Date: %02d/%02d/%04d\n", c.dueDate.day, c.dueDate.month, c.dueDate.year);

        } else if (choice == 2) {
            // 6. Remove returned record & shrink array with realloc
            char title[60], mID[10];
            printf("Enter Member ID: ");
            scanf(" %9s", mID);
            printf("Enter Book Title to return: ");
            scanf(" %59[^\n]", title);

            int found = -1;
            for (int i = 0; i < count; i++) {
                if (strcmp(records[i].memberID, mID) == 0 &&
                    strcmp(records[i].bookTitle, title) == 0) {
                    found = i;
                    break;
                }
            }

            if (found == -1) {
                printf("Checkout record not found.\n");
            } else {
                for (int i = found; i < count - 1; i++) {
                    records[i] = records[i + 1];
                }
                count--;
                if (count > 0) {
                    Checkout *temp = (Checkout *)realloc(records, count * sizeof(Checkout));
                    if (temp) {
                        records = temp;
                        capacity = count;
                    }
                }
                printf("Book returned and record removed.\n");
            }

        } else if (choice == 3) {
            // 7. Accept today's date, list overdue books, calculate Rs. 20/day fine
            Date today;
            printf("Enter Today's Date (DD MM YYYY): ");
            scanf("%d %d %d", &today.day, &today.month, &today.year);

            int overdueCount = 0;
            printf("\n--- Overdue Books ---\n");
            for (int i = 0; i < count; i++) {
                int lateDays = daysOverdue(records[i].dueDate, today);
                if (lateDays > 0) {
                    printf("Member: %-9s | Book: %-25s | Due: %02d/%02d/%04d | Late: %d days | Fine: Rs. %d\n",
                           records[i].memberID, records[i].bookTitle,
                           records[i].dueDate.day, records[i].dueDate.month, records[i].dueDate.year,
                           lateDays, lateDays * 20);
                    overdueCount++;
                }
            }
            if (overdueCount == 0) printf("No overdue books.\n");

        } else if (choice == 4) {
            // 8. Display number of books currently checked out by each member
            int counted[count];
            for (int i = 0; i < count; i++) counted[i] = 0;

            printf("\n--- Books Checked Out Per Member ---\n");
            for (int i = 0; i < count; i++) {
                if (counted[i]) continue;
                int books = 1;
                for (int j = i + 1; j < count; j++) {
                    if (strcmp(records[i].memberID, records[j].memberID) == 0) {
                        books++;
                        counted[j] = 1;
                    }
                }
                printf("Member %-10s : %d book(s)\n", records[i].memberID, books);
            }

        } else if (choice == 5) {
            // 9. Table of all checkout records with due dates
            printf("\n%-10s | %-28s | %-12s | %-12s\n",
                   "Member ID", "Book Title", "Checkout", "Due Date");
            printf("-----------+------------------------------+--------------+--------------\n");
            for (int i = 0; i < count; i++) {
                printf("%-10s | %-28s | %02d/%02d/%04d   | %02d/%02d/%04d\n",
                       records[i].memberID, records[i].bookTitle,
                       records[i].checkoutTime.day, records[i].checkoutTime.month, records[i].checkoutTime.year,
                       records[i].dueDate.day, records[i].dueDate.month, records[i].dueDate.year);
            }
        }
    } while (choice != 0);

    free(records);
    return 0;
}