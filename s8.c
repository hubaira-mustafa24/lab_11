#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct {
    char customerName[50];
    char carType; // 'E' = Economy, 'S' = Sedan, 'L' = Luxury
    int duration;
    char unit;    // 'H' = hours, 'D' = days
    float totalCost;
} Rental;

int toHours(const Rental *r) {
    return (r->unit == 'D') ? (r->duration * 24) : r->duration;
}

void getRates(char carType, float *hourlyRate, float *dailyRate) {
    if (carType == 'E') {
        *hourlyRate = 500.0f;
        *dailyRate = 8000.0f;
    } else if (carType == 'S') {
        *hourlyRate = 900.0f;
        *dailyRate = 14000.0f;
    } else {
        *hourlyRate = 1600.0f;
        *dailyRate = 25000.0f;
    }
}

void printInvoice(const Rental *r) {
    float hourlyRate, dailyRate;
    getRates(r->carType, &hourlyRate, &dailyRate);

    float rateApplied = (r->unit == 'D') ? dailyRate : hourlyRate;
    float baseCost = rateApplied * r->duration;
    int hours = toHours(r);

    float discountRate = 0.0f;
    if (hours > 7 * 24) {
        discountRate = 0.10f;
    } else if (hours > 3 * 24) {
        discountRate = 0.05f;
    }

    float discountAmount = baseCost * discountRate;
    float subtotal = baseCost - discountAmount;
    float taxAmount = subtotal * 0.16f;
    float finalTotal = subtotal + taxAmount;

    printf("\n==============================\n");
    printf("       RENTAL INVOICE\n");
    printf("==============================\n");
    printf("Customer   : %s\n", r->customerName);
    printf("Car Type   : %c\n", r->carType);
    printf("Duration   : %d %s (%d hrs)\n", r->duration, (r->unit == 'D') ? "Days" : "Hours", hours);
    printf("Rate       : Rs. %.2f / %s\n", rateApplied, (r->unit == 'D') ? "day" : "hr");
    printf("Base Cost  : Rs. %.2f\n", baseCost);
    printf("Discount   : -Rs. %.2f (%.0f%%)\n", discountAmount, discountRate * 100);
    printf("Sales Tax  : +Rs. %.2f (16%%)\n", taxAmount);
    printf("Total Due  : Rs. %.2f\n", finalTotal);
    printf("==============================\n");
}

int main() {
    // 1. Start with an empty array
    Rental *rentals = NULL;
    int count = 0;

    // 8. Fixed fleet size for each car type
    int fleetE = 3, fleetS = 2, fleetL = 2;

    int choice;
    do {
        printf("\n1. Rent a Car\n2. End of Day Summary & Invoices\n0. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            Rental r;
            printf("Customer Name: ");
            scanf(" %49[^\n]", r.customerName);

            printf("Car Type ('E'=Economy, 'S'=Sedan, 'L'=Luxury): ");
            scanf(" %c", &r.carType);
            r.carType = (char)toupper((unsigned char)r.carType);

            // 8. Check fleet availability
            if (r.carType == 'E') {
                if (fleetE <= 0) { printf("No Economy cars available!\n"); continue; }
                fleetE--;
            } else if (r.carType == 'S') {
                if (fleetS <= 0) { printf("No Sedan cars available!\n"); continue; }
                fleetS--;
            } else if (r.carType == 'L') {
                if (fleetL <= 0) { printf("No Luxury cars available!\n"); continue; }
                fleetL--;
            } else {
                printf("Invalid car type.\n");
                continue;
            }

            printf("Unit ('H'=Hours, 'D'=Days