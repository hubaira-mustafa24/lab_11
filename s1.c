#include <stdio.h>

typedef struct {
    char customerName[30];
    int cardNumber;
    int cupsBought;
    float totalSpent;
} LoyaltyCard;

void printCard(LoyaltyCard c) {
    printf("============================\n");
    printf("BREW HAVEN LOYALTY CARD\n");
    printf("============================\n");
    printf("Name   : %s\n", c.customerName);
    printf("Card # : %d\n", c.cardNumber);
    printf("Cups   : %d\n", c.cupsBought);
    printf("Spent  : Rs. %.2f\n", c.totalSpent);
    printf("============================\n");
}

void addCups(LoyaltyCard *c, int cups, float pricePerCup) {
    c->cupsBought += cups;
    c->totalSpent += cups * pricePerCup;
}

int main() {
    LoyaltyCard card1, card2;

    // 1. Read details for both cards
    printf("Enter details for Customer 1 (Name Card# Cups TotalSpent): ");
    scanf(" %29[^\n] %d %d %f", card1.customerName, &card1.cardNumber, &card1.cupsBought, &card1.totalSpent);

    printf("Enter details for Customer 2 (Name Card# Cups TotalSpent): ");
    scanf(" %29[^\n] %d %d %f", card2.customerName, &card2.cardNumber, &card2.cupsBought, &card2.totalSpent);

    // 2. Compare cups bought directly in main()
    if (card1.cupsBought > card2.cupsBought) {
        printf("\n%s has bought more cups.\n", card1.customerName);
    } else if (card2.cupsBought > card1.cupsBought) {
        printf("\n%s has bought more cups.\n", card2.customerName);
    } else {
        printf("\nBoth customers have bought the same number of cups.\n");
    }

    // 3. Print formatted cards by value
    printf("\n");
    printCard(card1);
    printf("\n");
    printCard(card2);

    // 4. Average spent per cup for each card
    if (card1.cupsBought > 0)
        printf("\n%s average spent per cup: Rs. %.2f\n", card1.customerName, card1.totalSpent / card1.cupsBought);
    else
        printf("\n%s average spent per cup: Rs. 0.00\n", card1.customerName);

    if (card2.cupsBought > 0)
        printf("%s average spent per cup: Rs. %.2f\n", card2.customerName, card2.totalSpent / card2.cupsBought);
    else
        printf("%s average spent per cup: Rs. 0.00\n", card2.customerName);

    // 5 & 6. Assign tier via switch statement on cupsBought
    int tierKey1 = (card1.cupsBought < 10) ? 1 :
                 (card1.cupsBought <= 24) ? 2 :
                 (card1.cupsBought <= 49) ? 3 : 4;

    printf("%s Tier: ", card1.customerName);
    switch (tierKey1) {
        case 1: printf("Bronze\n"); break;
        case 2: printf("Silver\n"); break;
        case 3: printf("Gold\n"); break;
        case 4: printf("Platinum\n"); break;
    }

    int tierKey2 = (card2.cupsBought < 10) ? 1 :
                 (card2.cupsBought <= 24) ? 2 :
                 (card2.cupsBought <= 49) ? 3 : 4;

    printf("%s Tier: ", card2.customerName);
    switch (tierKey2) {
        case 1: printf("Bronze\n"); break;
        case 2: printf("Silver\n"); break;
        case 3: printf("Gold\n"); break;
        case 4: printf("Platinum\n"); break;
    }

    // 7. Add cups via pointer function + bonus cups via while loop (1 free per 10 cups)
    int extraCups1, extraCups2;
    float price1, price2;

    printf("\nEnter extra cups and price per cup for %s: ", card1.customerName);
    scanf("%d %f", &extraCups1, &price1);
    addCups(&card1, extraCups1, price1);

    int bonus1 = card1.cupsBought / 10;
    while (bonus1 > 0) {
        card1.cupsBought += bonus1;
        bonus1 = (card1.cupsBought / 10) - ((card1.cupsBought - bonus1) / 10);
    }

    printf("Enter extra cups and price per cup for %s: ", card2.customerName);
    scanf("%d %f", &extraCups2, &price2);
    addCups(&card2, extraCups2, price2);

    int bonus2 = card2.cupsBought / 10;
    while (bonus2 > 0) {
        card2.cupsBought += bonus2;
        bonus2 = (card2.cupsBought / 10) - ((card2.cupsBought - bonus2) / 10);
    }

    // 8. Print both cards again after updates
    printf("\n--- After Updates ---\n");
    printCard(card1);
    printf("\n");
    printCard(card2);

    return 0;
}