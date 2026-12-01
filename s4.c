#include <stdio.h>
#include <ctype.h>

typedef struct {
    char deviceName[30];
    char deviceType; // 'L' = Light, 'F' = Fan, 'C' = AC
    float powerRating;
    int isOn;        // 1 = ON, 0 = OFF
    int level;       // 0 - 5
    float hoursUsed;
} Device;

void toggleDevice(Device *d) {
    if (d->isOn == 1) {
        d->isOn = 0;
        d->level = 0;
    } else {
        d->isOn = 1;
        d->level = 3;
    }
}

void setLevel(Device *d, int newLevel) {
    if (newLevel < 0 || newLevel > 5) {
        printf("Error: Level must be between 0 and 5.\n");
        return;
    }
    if (d->isOn == 0) {
        printf("Error: %s is OFF. Turn it ON first.\n", d->deviceName);
        return;
    }
    d->level = newLevel;
}

float calculatePowerUsage(Device *d, float hours) {
    if (d->isOn == 1) {
        return d->powerRating * hours * (d->level / 5.0f);
    }
    return 0.0f;
}

void updateHours(Device *d, float hours) {
    if (d->isOn == 1 && hours > 0) {
        d->hoursUsed += hours;
    }
}

void printDeviceStatus(Device *d) {
    const char *typeStr = "Unknown";
    if (d->deviceType == 'L') typeStr = "Light";
    else if (d->deviceType == 'F') typeStr = "Fan";
    else if (d->deviceType == 'C') typeStr = "AC";

    printf("%s [%s] : %s (Level %d) : %.0fW : %.1f hrs\n",
           d->deviceName,
           typeStr,
           d->isOn ? "ON" : "OFF",
           d->level,
           d->powerRating,
           d->hoursUsed);
}

void masterOff(Device *devices, int n) {
    for (int i = 0; i < n; i++) {
        Device *ptr = devices + i;
        ptr->isOn = 0;
        ptr->level = 0;
    }
}

int main() {
    int n;
    printf("Enter number of devices (N): ");
    scanf("%d", &n);

    Device devices[n];

    // 1. Read details for N devices
    for (int i = 0; i < n; i++) {
        Device *ptr = &devices[i];
        printf("\nDevice %d Name: ", i + 1);
        scanf(" %29[^\n]", ptr->deviceName);

        printf("Type ('L'=Light, 'F'=Fan, 'C'=AC): ");
        scanf(" %c", &ptr->deviceType);
        ptr->deviceType = (char)toupper((unsigned char)ptr->deviceType);

        printf("Power Rating (Watts), Initial State (1=ON, 0=OFF), Level (0-5), Hours Used: ");
        scanf("%f %d %d %f", &ptr->powerRating, &ptr->isOn, &ptr->level, &ptr->hoursUsed);
        if (!ptr->isOn) ptr->level = 0;
    }

    // Demonstrate toggle, setLevel, and updateHours on first device if available
    if (n > 0) {
        toggleDevice(&devices[0]);
        setLevel(&devices[0], 4);
        updateHours(&devices[0], 1.5f);
    }

    // 6. Pointer-only traversal: count ON devices, find max power consumer, sum total power
    int onCount = 0;
    float totalWh = 0.0f;
    float maxPower = -1.0f;
    Device *maxPowerDev = NULL;

    for (int i = 0; i < n; i++) {
        Device *ptr = &devices[i];
        if (ptr->isOn == 1) {
            onCount++;
        }
        float devWh = calculatePowerUsage(ptr, ptr->hoursUsed);
        totalWh += devWh;

        if (devWh > maxPower) {
            maxPower = devWh;
            maxPowerDev = ptr;
        }
    }

    printf("\n--- Device Statuses ---\n");
    for (int i = 0; i < n; i++) {
        printDeviceStatus(&devices[i]);
    }

    printf("\nDevices currently ON: %d\n", onCount);
    if (maxPowerDev != NULL) {
        printf("Highest power consumption: %s (%.2f Wh)\n", maxPowerDev->deviceName, maxPower);
    }
    printf("Total power consumption: %.2f Wh\n", totalWh);

    // 8. Device with highest hoursUsed & > 8 hrs warning
    if (n > 0) {
        Device *maxHoursDev = &devices[0];
        for (int i = 1; i < n; i++) {
            Device *ptr = &devices[i];
            if (ptr->hoursUsed > maxHoursDev->