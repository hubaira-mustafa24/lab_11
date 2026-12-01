#include <stdio.h>
#include <ctype.h>

typedef struct {
    char street[40];
    char city[30];
    char postalCode[10];
} Address;

typedef struct {
    int hour;
    int minute;
    int second;
} TimeStamp;

struct PizzaOrder {
    int orderID;
    char customerName[30];
    Address address;
    TimeStamp orderTime;
    TimeStamp deliveryTime;
    char pizzaSize;
    float price;
};

void swapOrders(struct PizzaOrder *a, struct PizzaOrder *b) {
    struct PizzaOrder temp = *a;
    *a = *b;
    *b = temp;
}

void printComparison(struct PizzaOrder *a, struct PizzaOrder *b) {
    printf("\n%-18s | %-22s | %-22s\n", "Field", "Order 1", "Order 2");
    printf("-------------------+------------------------+------------------------\n");
    printf("%-18s | %-22d | %-22d\n", "Order ID", a->orderID, b->orderID);
    printf("%-18s | %-22s | %-22s\n", "Customer", a->customerName, b->customerName);
    printf("%-18s | %-22s | %-22s\n", "Street", a->address.street, b->address.street);
    printf("%-18s | %-22s | %-22s\n", "City", a->address.city, b->address.city);
    printf("%-18s | %-22s | %-22s\n", "Postal Code", a->address.postalCode, b->address.postalCode);
    printf("%-18s | %02d:%02d:%02d             | %02d:%02d:%02d\n",
           "Order Time",
           a->orderTime.hour, a->orderTime.minute, a->orderTime.second,
           b->orderTime.hour, b->orderTime.minute, b->orderTime.second);
    printf("%-18s | %02d:%02d:%02d             | %02d:%02d:%02d\n",
           "Delivery Time",
           a->deliveryTime.hour, a->deliveryTime.minute, a->deliveryTime.second,
           b->deliveryTime.hour, b->deliveryTime.minute, b->deliveryTime.second);
    printf("%-18s | %-22c | %-22c\n", "Size", a->pizzaSize, b->pizzaSize);
    printf("%-18s | Rs. %-18.2f | Rs. %-18.2f\n", "Price", a->price, b->price);
}

int main() {
    struct PizzaOrder o1, o2;

    // 1. Read two orders
    printf("Order 1 ID, Customer Name, Size (S/M/L), Price: ");
    scanf("%d %29s %c %f", &o1.orderID, o1.customerName, &o1.pizzaSize, &o1.price);
    printf("Order 1 Street, City, Postal Code: ");
    scanf(" %39[^\n] %29s %9s", o1.address.street, o1.address.city, o1.address.postalCode);
    printf("Order 1 Order Time (HH MM SS): ");
    scanf("%d %d %d", &o1.orderTime.hour, &o1.orderTime.minute, &o1.orderTime.second);

    printf("\nOrder 2 ID, Customer Name, Size (S/M/L), Price: ");
    scanf("%d %29s %c %f", &o2.orderID, o2.customerName, &o2.pizzaSize, &o2.price);
    printf("Order 2 Street, City, Postal Code: ");
    scanf(" %39[^\n] %29s %9s", o2.address.street, o2.address.city, o2.address.postalCode);
    printf("Order 2 Order Time (HH MM SS): ");
    scanf("%d %d %d", &o2.orderTime.hour, &o2.orderTime.minute, &o2.orderTime.second);

    // 1b. Compare city names letter by letter using a for loop
    int cityCmp = 0;
    for (int i = 0; o1.address.city[i] != '\0' || o2.address.city[i] != '\0'; i++) {
        char c1 = (char)tolower((unsigned char)o1.address.city[i]);
        char c2 = (char)tolower((unsigned char)o2.address.city[i]);
        if (c1 != c2) {
            cityCmp = (c1 < c2) ? -1 : 1;
            break;
        }
    }

    if (cityCmp < 0)
        printf("\nCity coming first alphabetically: %s\n", o1.address.city);
    else if (cityCmp > 0)
        printf("\nCity coming first alphabetically: %s\n", o2.address.city);
    else
        printf("\nBoth orders have the same city name.\n");

    // 2. Validate postal codes with while loop & compare total seconds from midnight
    int idx = 0, valid1 = 1;
    while (o1.address.postalCode[idx] != '\0') {
        if (!isdigit((unsigned char)o1.address.postalCode[idx])) {
            valid1 = 0;
            break;
        }
        idx++;
    }
    if (!valid1) printf("Order 1 postal code: Invalid\n");

    idx = 0;
    int valid2 = 1;
    while (o2.address.postalCode[idx] != '\0') {
        if (!isdigit((unsigned char)o2.address.postalCode[idx])) {
            valid2 = 0;
            break;
        }
        idx++;
    }
    if (!valid2) printf("Order 2 postal code: Invalid\n");

    long sec1 = o1.orderTime.hour * 3600L + o1.orderTime.minute * 60L + o1.orderTime.second;
    long sec2 = o2.orderTime.hour * 3600L + o2.orderTime.minute * 60L + o2.orderTime.second;

    if (sec1 < sec2)
        printf("Order #%d was placed earlier.\n", o1.orderID);
    else if (sec2 < sec1)
        printf("Order #%d was placed earlier.\n", o2.orderID);
    else
        printf("Both orders were placed at the exact same time.\n");

    // 3. Swap orders and show names before & after
    printf("\nBefore swap -> Order 1: %s, Order 2: %s\n", o1.customerName, o2.customerName);
    swapOrders(&o1, &o2);
    printf("After swap  -> Order 1: %s, Order 2: %s\n", o1.customerName, o2.customerName);

    // 4. Add minutes (1-120) via do-while loop into deliveryTime
    int minsToAdd;
    do {
        printf("\nEnter minutes to add for delivery (1-120): ");
        scanf("%d", &minsToAdd);
    } while (minsToAdd < 1 || minsToAdd > 120);

    struct PizzaOrder *orders[2] = {&o1, &o2};
    for (int i = 0; i < 2; i++) {
        orders[i]->deliveryTime = orders[i]->orderTime;
        orders[i]->deliveryTime.minute += minsToAdd;

        while (orders[i]->deliveryTime.minute >= 60) {
            orders[i]->deliveryTime.minute -= 60;
            orders[i]->deliveryTime.hour += 1;
        }

        if (orders[i]->deliveryTime.hour >= 24) {
            orders[i]->deliveryTime.hour %= 24;
            printf("Next day delivery (Order #%d)\n", orders[i]->orderID);
        }
    }

    // 5. Side-by-side comparison table & higher price check
    printComparison(&o1, &o2);

    float higherPrice = o1.price;
    int higherOrderID = o1.orderID;
    float lowerPrice = o2.price;

    for (int i = 1; i < 2; i++) {
        if (orders[i]->price > higherPrice) {
            higherPrice = orders[i]->price;
            higherOrderID = orders[i]->orderID;
            lowerPrice = o1.price;
        }
    }

    if (o1.price != o2.price) {
        printf("\nOrder #%d has the higher price (difference: Rs. %.2f).\n",
               higherOrderID, higherPrice - lowerPrice);
    } else {
        printf("\nBoth orders have the same price.\n");
    }

    return 0;
}