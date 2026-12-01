#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct {
    int month;
    int year;
} Date;

typedef struct {
    char medicineName[40];
    int quantityAvailable;
    float unitPrice;
    int reorderLevel;
    Date expiry;
} Medicine;

int namesEqualIgnoreCase(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) return 0;
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

int findMedicineIndex(Medicine *inv, int count, const char *name) {
    for (int i = 0; i < count; i++) {
        if (namesEqualIgnoreCase(inv[i].medicineName, name)) return i;
    }
    return -1;
}

void displayInventory(Medicine *inv, int count) {
    if (count == 0) {
        printf("\nInventory is empty.\n");
        return;
    }
    printf("\n%-22s | %-6s | %-10s | %-8s | %-7s | %-11s\n",
           "Medicine Name", "Qty", "Unit Price", "Reorder", "Expiry", "Stock Value");
    printf("-----------------------+--------+------------+----------+---------+-------------\n");
    for (int i = 0; i < count; i++) {
        float val = inv[i].quantityAvailable * inv[i].unitPrice;
        printf("%-22s | %-6d | Rs. %-6.2f | %-8d | %02d/%04d | Rs. %-7.2f\n",
               inv[i].medicineName, inv[i].quantityAvailable, inv[i].unitPrice,
               inv[i].reorderLevel, inv[i].expiry.month, inv[i].expiry.year, val);
    }
}

int main() {
    // 1. Dynamic array of Medicine structures
    Medicine *inv = NULL;
    int count = 0;

    int choice;
    do {
        printf("\n1. Add Medicine\n2. Remove Medicine\n3. Sell Medicine\n4. Restock Medicine\n"
               "5. Stock Value, Low-Stock & Highest Value\n6. Check Expiry Alerts\n7. Search Medicine\n0. Exit & Print Inventory\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            Medicine m;
            printf("Medicine Name: ");
            scanf(" %39[^\n]", m.medicineName);

            // 6. Prevent duplicate medicine names (case-insensitive)
            if (findMedicineIndex(inv, count, m.medicineName) != -1) {
                printf("Error: '%s' already exists in inventory!\n", m.medicineName);
                continue;
            }

            printf("Quantity, Unit Price, Reorder Level, Expiry (MM YYYY): ");
            scanf("%d %f %d %d %d",
                  &m.quantityAvailable, &m.unitPrice, &m.reorderLevel,
                  &m.expiry.month, &m.expiry.year);

            // 2. Grow array with realloc
            Medicine *temp = (Medicine *)realloc(inv, (count + 1) * sizeof(Medicine));
            if (!temp) {
                printf("Memory allocation failed.\n");
                break;
            }
            inv = temp;
            inv[count++] = m;
            printf("Medicine added.\n");

        } else if (choice == 2) {
            // 3. Remove medicine, shift left, shrink with realloc
            char name[40];
            printf("Enter Medicine Name to remove: ");
            scanf(" %39[^\n]", name);

            int idx = findMedicineIndex(inv, count, name);
            if (idx == -1) {
                printf("Medicine not found.\n");
            } else {
                for (int i = idx; i < count - 1; i++) {
                    inv[i] = inv[i + 1];
                }
                count--;
                if (count > 0) {
                    Medicine *temp = (Medicine *)realloc(inv, count * sizeof(Medicine));
                    if (temp) inv = temp;
                } else {
                    free(inv);
                    inv = NULL;
                }
                printf("Medicine removed.\n");
            }

        } else if (choice == 3) {
            // 7. Sell option
            char name[40];
            int qty;
            printf("Enter Medicine Name to sell: ");
            scanf(" %39[^\n]", name);

            int idx = findMedicineIndex(inv, count, name);
            if (idx == -1) {
                printf("Medicine not found.\n");
            } else {
                printf("Quantity to sell (Available: %d): ", inv[idx].quantityAvailable);
                scanf("%d", &qty);

                if (qty <= 0 || qty > inv[idx].quantityAvailable) {
                    printf("Rejected: Insufficient stock!\n");
                } else {
                    inv[idx].quantityAvailable -= qty;
                    printf("Sold %d unit(s). Bill Amount: Rs. %.2f\n", qty, qty * inv[idx].unitPrice);
                }
            }

        } else if (choice == 4) {
            // 8. Restock option
            char name[40];
            int qty;
            printf("Enter Medicine Name to restock: ");
            scanf(" %39[^\n]", name);

            int idx = findMedicineIndex(inv, count, name);
            if (idx == -1) {
                printf("Medicine not found.\n");
            } else {
                printf("Quantity to add: ");
                scanf("%d", &qty);
                if (qty > 0) {
                    inv[idx].quantityAvailable += qty;
                    printf("Updated stock for %s: %d units.\n", inv[idx].medicineName, inv[idx].quantityAvailable);
                }
            }

        } else if (choice == 5) {
            // 4, 5, 10. Total inventory value, low-stock alerts, highest stock value
            if (count == 0) {
                printf("Inventory is empty.\n");
                continue;
            }
            float totalVal = 0.0f;
            int maxIdx = 0;
            float maxVal = inv[0].quantityAvailable * inv[0].unitPrice;

            printf("\n--- Low-Stock Alerts ---\n");
            int lowCount = 0;
            for (int i = 0; i < count; i++) {
                float val = inv[i].quantityAvailable * inv[i].unitPrice;
                totalVal += val;
                if (val > maxVal) {
                    maxVal = val;
                    maxIdx = i;
                }
                if (inv[i].quantityAvailable < inv[i].reorderLevel) {
                    printf("LOW STOCK: %s (Qty: %d, Reorder Level: %d)\n",
                           inv[i].medicineName, inv[i].quantityAvailable, inv[i].reorderLevel);
                    lowCount++;
                }
            }
            if (lowCount == 0) printf("None.\n");

            printf("\nTotal Inventory Value : Rs. %.2f\n", totalVal);
            printf("Highest Stock Value   : %s (Rs. %.2f)\n", inv[maxIdx].medicineName, maxVal);

        } else if (choice == 6) {
            // 9. Expired & expiring within next 3 months
            int curMonth, curYear;
            printf("Enter Current Month (1-12) and Year: ");
            scanf("%d %d", &curMonth, &curYear);

            int curTotalMonths = curYear * 12 + curMonth;

            printf("\n--- Expiry Report ---\n");
            for (int i = 0; i < count; i++) {
                int expTotalMonths = inv[i].expiry.year * 12 + inv[i].expiry.month;
                int diff = expTotalMonths - curTotalMonths;

                if (diff < 0) {
                    printf("EXPIRED          : %s (Expired %02d/%04d)\n",
                           inv[i].medicineName, inv[i].expiry.month, inv[i].expiry.year);
                } else if (diff <= 3) {
                    printf("EXPIRING SOON    : %s (Expires %02d/%04d)\n",
                           inv[i].medicineName, inv[i].expiry.month, inv[i].expiry.year);
                }
            }

        } else if (choice == 7) {
            // 11. Search medicine by name
            char name[40];
            printf("Enter Medicine Name to search: ");
            scanf(" %39[^\n]", name);

            int idx = findMedicineIndex(inv, count, name);
            if (idx == -1) {
                printf("Medicine not found.\n");
            } else {
                printf("Name: %s | Qty: %d | Price: Rs. %.2f | Reorder: %d | Expiry: %02d/%04d\n",
                       inv[idx].medicineName, inv[idx].quantityAvailable, inv[idx].unitPrice,
                       inv[idx].reorderLevel, inv[idx].expiry.month, inv[idx].expiry.year);
            }
        }
    } while (choice != 0);

    // 12. Display complete inventory before exiting
    printf("\n=== Final Inventory Before Exit ===");
    displayInventory(inv, count);

    free(inv);
    return 0;
}