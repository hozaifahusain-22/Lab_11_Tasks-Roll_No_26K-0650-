#include <stdio.h>

typedef struct
{
    char customerName[30];
    int cardNumber;
    int cupsBought;
    float totalSpent;
} LoyaltyCard;

void printCard(LoyaltyCard c)
{
    printf("============================\n");
    printf("  BREW HAVEN LOYALTY CARD\n");
    printf("============================\n");
    printf("Name   : %s\n", c.customerName);
    printf("Card # : %d\n", c.cardNumber);
    printf("Cups   : %d\n", c.cupsBought);
    printf("Spent  : Rs. %.2f\n", c.totalSpent);
    printf("============================\n");
}


void addCups(LoyaltyCard *c, int cups, float pricePerCup)
{
    c->cupsBought = c->cupsBought + cups;
    c->totalSpent = c->totalSpent + (cups * pricePerCup);
}

int main()
{
    LoyaltyCard card1, card2;
    float avg1, avg2;
    int newCups;
    float price;
    int count;

    printf("Enter details of customer 1\n");
    printf("Name: ");
    scanf(" %29[^\n]", card1.customerName);
    printf("Card number: ");
    scanf("%d", &card1.cardNumber);
    printf("Cups bought: ");
    scanf("%d", &card1.cupsBought);
    printf("Total spent: ");
    scanf("%f", &card1.totalSpent);

    printf("\nEnter details of customer 2\n");
    printf("Name: ");
    scanf(" %29[^\n]", card2.customerName);
    printf("Card number: ");
    scanf("%d", &card2.cardNumber);
    printf("Cups bought: ");
    scanf("%d", &card2.cupsBought);
    printf("Total spent: ");
    scanf("%f", &card2.totalSpent);
    printf("\n");

    if (card1.cupsBought > card2.cupsBought)
    {
        printf("%s has bought more cups.\n", card1.customerName);
    }
    else if (card2.cupsBought > card1.cupsBought)
    {
        printf("%s has bought more cups.\n", card2.customerName);
    }
    else
    {
        printf("Both customers have bought the same number of cups.\n");
    }

    printf("\n");
    printCard(card1);
    printf("\n");
    printCard(card2);

    printf("\n");
    if (card1.cupsBought > 0)
    {
        avg1 = card1.totalSpent / card1.cupsBought;
    }
    else
    {
        avg1 = 0;
    }

    if (card2.cupsBought > 0)
    {
        avg2 = card2.totalSpent / card2.cupsBought;
    }
    else
    {
        avg2 = 0;
    }

    printf("Average spent per cup by %s: Rs. %.2f\n", card1.customerName, avg1);
    printf("Average spent per cup by %s: Rs. %.2f\n", card2.customerName, avg2);
    printf("\n");

    switch (card1.cupsBought / 5)
    {
        case 0:
        case 1:
            printf("%s tier: Bronze\n", card1.customerName);
            break;
        case 2:
        case 3:
        case 4:
            printf("%s tier: Silver\n", card1.customerName);
            break;
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            printf("%s tier: Gold\n", card1.customerName);
            break;
        default:
            printf("%s tier: Platinum\n", card1.customerName);
    }

    switch (card2.cupsBought / 5)
    {
        case 0:
        case 1:
            printf("%s tier: Bronze\n", card2.customerName);
            break;
        case 2:
        case 3:
        case 4:
            printf("%s tier: Silver\n", card2.customerName);
            break;
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            printf("%s tier: Gold\n", card2.customerName);
            break;
        default:
            printf("%s tier: Platinum\n", card2.customerName);
    }

    printf("\nNew cups for %s: ", card1.customerName);
    scanf("%d", &newCups);
    printf("Price per cup: ");
    scanf("%f", &price);
    addCups(&card1, newCups, price);

    printf("New cups for %s: ", card2.customerName);
    scanf("%d", &newCups);
    printf("Price per cup: ");
    scanf("%f", &price);
    addCups(&card2, newCups, price);

    count = card1.cupsBought;   
    while (count >= 10)
    {
        count = count - 10;                      
        card1.cupsBought = card1.cupsBought + 1; 
        count = count + 1;                       
    }

    count = card2.cupsBought;
    while (count >= 10)
    {
        count = count - 10;
        card2.cupsBought = card2.cupsBought + 1;
        count = count + 1;
    }

    printf("\nCards after bonus update\n\n");
    printCard(card1);
    printf("\n");
    printCard(card2);

}