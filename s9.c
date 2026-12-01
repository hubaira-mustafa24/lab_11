#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int gateID;
    int entries;
    int exits;
    int isOpen; // 1 = open, 0 = closed
} Gate;

int findGateIndex(Gate *gates, int count, int id) {
    for (int i = 0; i < count; i++) {
        if (gates[i].gateID == id) return i;
    }
    return -1;
}

int totalEntriesAll(Gate *gates, int count) {
    int sum = 0;
    for (int i = 0; i < count; i++) sum += gates[i].entries;
    return sum;
}

int totalExitsAll(Gate *gates, int count) {
    int sum = 0;
    for (int i = 0; i < count; i++) sum += gates[i].exits;
    return sum;
}

int main() {
    int initialGates, maxCapacity;
    printf("Enter initial number of gates: ");
    scanf("%d", &initialGates);
    printf("Enter venue maximum safe capacity: ");
    scanf("%d", &maxCapacity);

    // 1. Dynamically allocate initial array
    int count = initialGates;
    Gate *gates = (Gate *)malloc(count * sizeof(Gate));
    if (!gates) return 1;

    for (int i = 0; i < count; i++) {
        gates[i].gateID = i + 1;
        gates[i].entries = 0;
        gates[i].exits = 0;
        gates[i].isOpen = 1;
    }

    int choice;
    do {
        printf("\n1. Record Entries\n2. Record Exits\n3. Open/Add New Gate\n4. Close a Gate\n5. Display Attendance Report\n0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            int id, num;
            printf("Gate ID and number of entries: ");
            scanf("%d %d", &id, &num);

            int idx = findGateIndex(gates, count, id);
            if (idx == -1) {
                printf("Gate not found.\n");
            } else if (!gates[idx].isOpen) {
                // 10. Closed gate cannot record entries
                printf("Gate %d is CLOSED. Cannot record entries.\n", id);
            } else {
                int inside = totalEntriesAll(gates, count) - totalExitsAll(gates, count);
                // 6. Reject if exceeding max capacity
                if (inside + num > maxCapacity) {
                    printf("Rejected: Entry exceeds maximum venue capacity (%d)!\n", maxCapacity);
                } else {
                    gates[idx].entries += num;
                    inside += num;
                    printf("Recorded %d entries at Gate %d. Currently inside: %d\n", num, id, inside);

                    // 7. Warning at 90% capacity
                    if (inside >= 0.90f * maxCapacity) {
                        printf("WARNING: Venue has reached >= 90%% capacity (%d / %d)!\n", inside, maxCapacity);
                    }
                }
            }

        } else if (choice == 2) {
            int id, num;
            printf("Gate ID and number of exits: ");
            scanf("%d %d", &id, &num);

            int idx = findGateIndex(gates, count, id);
            if (idx == -1) {
                printf("Gate not found.\n");
            } else {
                int inside = totalEntriesAll(gates, count) - totalExitsAll(gates, count);
                // 8. Reject if gate's exits would exceed people inside
                if (gates[idx].exits + num > inside || num > inside) {
                    printf("Rejected: Exits exceed people currently inside (%d).\n", inside);
                } else {
                    gates[idx].exits += num;
                    printf("Recorded %d exits at Gate %d.\n", num, id);
                }
            }

        } else if (choice == 3) {
            // 2. Add more gates with realloc
            int newID;
            printf("Enter new Gate ID: ");
            scanf("%d", &newID);

            if (findGateIndex(gates, count, newID) != -1) {
                printf("Gate ID already exists.\n");
                continue;
            }

            Gate *temp = (Gate *)realloc(gates, (count + 1) * sizeof(Gate));
            if (!temp) {
                printf("Memory reallocation failed.\n");
                break;
            }
            gates = temp;
            gates[count].gateID = newID;
            gates[count].entries = 0;
            gates[count].exits = 0;
            gates[count].isOpen = 1;
            count++;
            printf("Gate %d added and opened.\n", newID);

        } else if (choice == 4) {
            // 10. Close a gate
            int id;
            printf("Enter Gate ID to close: ");
            scanf("%d", &id);

            int idx = findGateIndex(gates, count, id);
            if (idx == -1) printf("Gate not found.\n");
            else {
                gates[idx].isOpen = 0;
                printf("Gate %d is now CLOSED.\n", id);
            }

        } else if (choice == 5) {
            // 4, 5, 9, 11, 12. Sort copy highest-to-lowest attendance & report
            Gate *sorted = (Gate *)malloc(count * sizeof(Gate));
            for (int i = 0; i < count; i++) sorted[i] = gates[i];

            for (int i = 0; i < count - 1; i++) {
                for (int j = 0; j < count - i - 1; j++) {
                    if (sorted[j].entries < sorted[j + 1].entries) {
                        Gate tmp = sorted[j];
                        sorted[j] = sorted[j + 1];
                        sorted[j + 1] = tmp;
                    }
                }
            }

            int totIn = totalEntriesAll(gates, count);
            int totOut = totalExitsAll(gates, count);
            int inside = totIn - totOut;

            printf("\n--- Gates Sorted by Attendance (Highest to Lowest) ---\n");
            printf("%-8s | %-8s | %-8s | %-7s | %-9s\n",
                   "Gate ID", "Status", "Entries", "Exits", "Share (%)");
            printf("---------+----------+----------+---------+----------\n");
            for (int i = 0; i < count; i++) {
                float share = (totIn > 0) ? (sorted[i].entries * 100.0f / totIn) : 0.0f;
                printf("%-8d | %-8s | %-8d | %-7d | %6.2f%%\n",
                       sorted[i].gateID,
                       sorted[i].isOpen ? "OPEN" : "CLOSED",
                       sorted[i].entries,
                       sorted[i].exits,
                       share);
            }

            printf("\nTotal Attendees (Entries) : %d\n", totIn);
            printf("Total Exits               : %d\n", totOut);
            printf("Currently Inside Venue    : %d / %d\n", inside, maxCapacity);
            if (count > 0) {
                printf("Highest Attendance Gate   : Gate %d (%d entries)\n",
                       sorted[0].gateID, sorted[0].entries);
            }

            free(sorted);
        }
    } while (choice != 0);

    free(gates);
    return 0;
}