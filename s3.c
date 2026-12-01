#include <stdio.h>
#include <ctype.h>

typedef struct {
    char name[30];
    char classType; // 'W', 'M', or 'A'
    int health;     // 100 - 1000
    int attack;     // 10 - 100
    int defense;    // 10 - 100
    int speed;      // 10 - 100
    float powerScore;
} Character;

int stringsEqualIgnoreCase(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) {
            return 0;
        }
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

void printRoster(Character *arr, int n) {
    printf("\n%-18s | %-6s | %-5s | %-4s | %-4s | %-4s | %-11s\n",
           "Name", "Class", "HP", "ATK", "DEF", "SPD", "Power Score");
    printf("-------------------+--------+-------+------+------+------+-------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-18s | %-6c | %-5d | %-4d | %-4d | %-4d | %-11.2f\n",
               arr[i].name, arr[i].classType, arr[i].health,
               arr[i].attack, arr[i].defense, arr[i].speed, arr[i].powerScore);
    }
}

void printCharacterCard(Character *c) {
    printf("\n*********************************\n");
    printf("       CHARACTER STAT CARD       \n");
    printf("*********************************\n");
    printf("Name        : %s\n", c->name);
    printf("Class       : %c\n", c->classType);
    printf("Health      : %d\n", c->health);
    printf("Attack      : %d\n", c->attack);
    printf("Defense     : %d\n", c->defense);
    printf("Speed       : %d\n", c->speed);
    printf("Power Score : %.2f\n", c->powerScore);
    printf("*********************************\n");
}

int main() {
    int n;
    printf("Enter number of characters (N): ");
    scanf("%d", &n);

    Character roster[n];

    // 1. Read details and reject duplicate names (case-insensitive)
    for (int i = 0; i < n; i++) {
        int duplicate;
        do {
            duplicate = 0;
            printf("\nEnter character %d name: ", i + 1);
            scanf(" %29[^\n]", roster[i].name);

            for (int j = 0; j < i; j++) {
                if (stringsEqualIgnoreCase(roster[i].name, roster[j].name)) {
                    printf("Duplicate name! Enter a different name.\n");
                    duplicate = 1;
                    break;
                }
            }
        } while (duplicate);

        printf("Enter class (W/M/A): ");
        scanf(" %c", &roster[i].classType);
        roster[i].classType = (char)toupper((unsigned char)roster[i].classType);

        // 2. Validate stats using for + while loops
        for (int s = 0; s < 1; s++) {
            while (roster[i].health < 100 || roster[i].health > 1000) {
                printf("Enter Health (100-1000): ");
                scanf("%d", &roster[i].health);
            }
            while (roster[i].attack < 10 || roster[i].attack > 100) {
                printf("Enter Attack (10-100): ");
                scanf("%d", &roster[i].attack);
            }
            while (roster[i].defense < 10 || roster[i].defense > 100) {
                printf("Enter Defense (10-100): ");
                scanf("%d", &roster[i].defense);
            }
            while (roster[i].speed < 10 || roster[i].speed > 100) {
                printf("Enter Speed (10-100): ");
                scanf("%d", &roster[i].speed);
            }
        }
    }

    // 3. Calculate powerScore & find highest index using while loop
    for (int i = 0; i < n; i++) {
        roster[i].powerScore = (roster[i].health * 0.3f) +
                               (roster[i].attack * 0.3f) +
                               (roster[i].defense * 0.2f) +
                               (roster[i].speed * 0.2f);
    }

    int topIndex = 0;
    int idx = 1;
    while (idx < n) {
        if (roster[idx].powerScore > roster[topIndex].powerScore) {
            topIndex = idx;
        }
        idx++;
    }

    if (n > 0) {
        printf("\nHighest Power Score: %s (%.2f)\n", roster[topIndex].name, roster[topIndex].powerScore);
    }

    // 4. Count classes & warn for overpowered characters
    int warriors = 0, mages = 0, archers = 0;
    for (int i = 0; i < n; i++) {
        if (roster[i].classType == 'W')
            warriors++;
        else if (roster[i].classType == 'M')
            mages++;
        else if (roster[i].classType == 'A')
            archers++;
    }

    printf("\nClass Counts -> Warriors: %d, Mages: %d, Archers: %d\n", warriors, mages, archers);

    for (int i = 0; i < n; i++) {
        if (roster[i].powerScore > 700.0f && roster[i].attack > 80) {
            printf("WARNING: %s is overpowered (Power Score: %.2f, Attack: %d)!\n",
                   roster[i].name, roster[i].powerScore, roster[i].attack);
        }
    }

    // 5. Print full roster & stat card for highest power score character
    printRoster(roster, n);
    if (n > 0) {
        printCharacterCard(&roster[topIndex]);
    }

    return 0;
}