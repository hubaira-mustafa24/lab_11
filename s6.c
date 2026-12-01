#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int hour;
    int minute;
    float temperature;
} Reading;

int isValidTime(int h, int m) {
    return (h >= 0 && h <= 23 && m >= 0 && m <= 59);
}

int toMinutes(Reading r) {
    return r.hour * 60 + r.minute;
}

void generateSummary(Reading *arr, int count, float highThresh, float lowThresh) {
    if (count == 0) {
        printf("\nNo readings recorded.\n");
        return;
    }

    int maxIdx = 0, minIdx = 0;
    int highAlerts = 0, lowAlerts = 0;
    float sum = 0.0f;
    int currentStreak = 0, maxStreak = 0;

    printf("\n--- All Readings ---\n");
    for (int i = 0; i < count; i++) {
        printf("[%d] %02d:%02d -> %.2f C\n", i, arr[i].hour, arr[i].minute, arr[i].temperature);

        sum += arr[i].temperature;

        if (arr[i].temperature > arr[maxIdx].temperature) maxIdx = i;
        if (arr[i].temperature < arr[minIdx].temperature) minIdx = i;

        if (arr[i].temperature > highThresh) {
            highAlerts++;
            currentStreak++;
            if (currentStreak > maxStreak) maxStreak = currentStreak;
        } else {
            currentStreak = 0;
        }

        if (arr[i].temperature < lowThresh) {
            lowAlerts++;
        }

        // 6. Sudden change > 5 C between consecutive readings
        if (i > 0 && fabsf(arr[i].temperature - arr[i - 1].temperature) > 5.0f) {
            printf("  >> Sudden change detected between %02d:%02d and %02d:%02d (delta: %.2f C)\n",
                   arr[i - 1].hour, arr[i - 1].minute,
                   arr[i].hour, arr[i].minute,
                   arr[i].temperature - arr[i - 1].temperature);
        }
    }

    float avg = sum / count;
    float range = arr[maxIdx].temperature - arr[minIdx].temperature;

    printf("\n--- Daily Summary ---\n");
    printf("Highest Temp : %.2f C at %02d:%02d\n", arr[maxIdx].temperature, arr[maxIdx].hour, arr[maxIdx].minute);
    printf("Lowest Temp  : %.2f C at %02d:%02d\n", arr[minIdx].temperature, arr[minIdx].hour, arr[minIdx].minute);
    printf("Average Temp : %.2f C\n", avg);
    printf("Temp Range   : %.2f C\n", range);
    printf("High Alerts  : %d\n", highAlerts);
    printf("Low Alerts   : %d\n", lowAlerts);
    printf("Longest Continuous High Alert Streak: %d consecutive reading(s)\n", maxStreak);
}

int main() {
    float highThresh, lowThresh;
    printf("Enter High Alert Threshold (C) and Low Alert Threshold (C): ");
    scanf("%f %f", &highThresh, &lowThresh);

    // 1. Dynamically allocate initial array
    int capacity = 2;
    int count = 0;
    Reading *readings = (Reading *)malloc(capacity * sizeof(Reading));
    if (!readings) return 1;

    int choice;
    do {
        printf("\n1. Append Reading\n2. Delete Reading by Index\n3. Display Summary Report\n0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            Reading r;
            printf("Enter Hour (0-23), Minute (0-59), Temperature (C): ");
            scanf("%d %d %f", &r.hour, &r.minute, &r.temperature);

            // 4. Validate time and ensure chronological order
            if (!isValidTime(r.hour, r.minute)) {
                printf("Invalid time! Must be 00:00 to 23:59.\n");
                continue;
            }
            if (count > 0 && toMinutes(r) < toMinutes(readings[count - 1])) {
                printf("Rejected: Reading time is earlier than previous reading (%02d:%02d).\n",
                       readings[count - 1].hour, readings[count - 1].minute);
                continue;
            }

            // 2. Append using realloc
            if (count == capacity) {
                capacity *= 2;
                Reading *temp = (Reading *)realloc(readings, capacity * sizeof(Reading));
                if (!temp) {
                    printf("Memory reallocation failed.\n");
                    break;
                }
                readings = temp;
            }
            readings[count++] = r;
            printf("Reading recorded.\n");

        } else if (choice == 2) {
            // 8. Delete incorrect reading & shrink array with realloc
            if (count == 0) {
                printf("No readings to delete.\n");
                continue;
            }
            int idx;
            printf("Enter index to delete (0 to %d): ", count - 1);
            scanf("%d", &idx);

            if (idx < 0 || idx >= count) {
                printf("Invalid index.\n");
            } else {
                for (int i = idx; i < count - 1; i++) {
                    readings[i] = readings[i + 1];
                }
                count--;
                if (count > 0) {
                    Reading *temp = (Reading *)realloc(readings, count * sizeof(Reading));
                    if (temp) {
                        readings = temp;
                        capacity = count;
                    }
                }
                printf("Reading deleted.\n");
            }

        } else if (choice == 3) {
            // 3, 5, 6, 7, 9. Full summary
            generateSummary(readings, count, highThresh, lowThresh);
        }
    } while (choice != 0);

    free(readings);
    return 0;
}