#include <stdio.h>

struct Address
{
    char street[40];
    char city[30];
    char postalCode[10];
};

struct TimeStamp
{
    int hour;
    int minute;
    int second;
};

struct PizzaOrder
{
    int orderID;
    char customerName[30];
    struct Address address;
    struct TimeStamp orderTime;
    struct TimeStamp deliveryTime;
    char pizzaSize;
    float price;
};

void swapOrders(struct PizzaOrder *a, struct PizzaOrder *b)
{
    struct PizzaOrder temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

void printComparison(struct PizzaOrder *a, struct PizzaOrder *b)
{
    printf("\nField\t\tOrder 1\t\tOrder 2\n");
    printf("------------------------------------------\n");
    printf("ID\t\t%d\t\t%d\n", a->orderID, b->orderID);
    printf("Name\t\t%s\t\t%s\n", a->customerName, b->customerName);
    printf("Street\t\t%s\t\t%s\n", a->address.street, b->address.street);
    printf("City\t\t%s\t\t%s\n", a->address.city, b->address.city);
    printf("Postal code\t%s\t\t%s\n", a->address.postalCode, b->address.postalCode);
    printf("Order time\t%d:%d:%d\t%d:%d:%d\n",a->orderTime.hour, a->orderTime.minute, a->orderTime.second,b->orderTime.hour, b->orderTime.minute, b->orderTime.second);
    printf("Delivery time\t%d:%d:%d\t%d:%d:%d\n", a->deliveryTime.hour, a->deliveryTime.minute, a->deliveryTime.second,b->deliveryTime.hour, b->deliveryTime.minute, b->deliveryTime.second);
    printf("Size\t\t%c\t\t%c\n", a->pizzaSize, b->pizzaSize);
    printf("Price\t\t%.2f\t\t%.2f\n", a->price, b->price);
}

int main()
{
    struct PizzaOrder order1, order2;
    int i,result,seconds1,seconds2,minutes,highest;
    float difference,prices[2];

    printf("--- Enter order 1 ---\n");
    printf("Order ID: ");
    scanf("%d", &order1.orderID);
    printf("Customer name: ");
    scanf("%s", order1.customerName);
    printf("Street: ");
    scanf("%s", order1.address.street);
    printf("City: ");
    scanf("%s", order1.address.city);
    printf("Postal code: ");
    scanf("%s", order1.address.postalCode);
    printf("Order time (hour minute second): ");
    scanf("%d %d %d", &order1.orderTime.hour, &order1.orderTime.minute, &order1.orderTime.second);
    printf("Pizza size (S/M/L): ");
    scanf(" %c", &order1.pizzaSize);
    printf("Price: ");
    scanf("%f", &order1.price);

    printf("\n--- Enter order 2 ---\n");
    printf("Order ID: ");
    scanf("%d", &order2.orderID);
    printf("Customer name: ");
    scanf("%s", order2.customerName);
    printf("Street: ");
    scanf("%s", order2.address.street);
    printf("City: ");
    scanf("%s", order2.address.city);
    printf("Postal code: ");
    scanf("%s", order2.address.postalCode);
    printf("Order time (hour minute second): ");
    scanf("%d %d %d", &order2.orderTime.hour, &order2.orderTime.minute, &order2.orderTime.second);
    printf("Pizza size (S/M/L): ");
    scanf(" %c", &order2.pizzaSize);
    printf("Price: ");
    scanf("%f", &order2.price);

    result = 0;   
    for (i = 0; i < 30; i++)
    {
        if (order1.address.city[i] < order2.address.city[i])
        {
            result = 1;
            break;
        }
        if (order1.address.city[i] > order2.address.city[i])
        {
            result = 2;
            break;
        }
        if (order1.address.city[i] == '\0')
        {
            break;
        }
    }

    if (result == 1)
    {
        printf("\n%s comes first alphabetically.\n", order1.address.city);
    }
    else if (result == 2)
    {
        printf("\n%s comes first alphabetically.\n", order2.address.city);
    }
    else
    {
        printf("\nBoth cities are the same.\n");
    }

    i = 0;
    while (order1.address.postalCode[i] != '\0')
    {
        if (order1.address.postalCode[i] < '0' || order1.address.postalCode[i] > '9')
        {
            printf("Order 1 postal code: Invalid\n");
            break;
        }
        i++;
    }

    i = 0;
    while (order2.address.postalCode[i] != '\0')
    {
        if (order2.address.postalCode[i] < '0' || order2.address.postalCode[i] > '9')
        {
            printf("Order 2 postal code: Invalid\n");
            break;
        }
        i++;
    }


    seconds1 = order1.orderTime.hour * 3600 + order1.orderTime.minute * 60 + order1.orderTime.second;
    seconds2 = order2.orderTime.hour * 3600 + order2.orderTime.minute * 60 + order2.orderTime.second;

    if (seconds1 < seconds2)
    {
        printf("Order 1 was placed earlier.\n");
    }
    else if (seconds2 < seconds1)
    {
        printf("Order 2 was placed earlier.\n");
    }
    else
    {
        printf("Both orders were placed at the same time.\n");
    }

    printf("\nBefore swap: %s and %s\n", order1.customerName, order2.customerName);
    swapOrders(&order1, &order2);
    printf("After swap:  %s and %s\n", order1.customerName, order2.customerName);

    minutes;
    do
    {
        printf("\nMinutes to add (1-120): ");
        scanf("%d", &minutes);
    } while (minutes < 1 || minutes > 120);

    order1.deliveryTime = order1.orderTime;
    order1.deliveryTime.minute = order1.deliveryTime.minute + minutes;
    while (order1.deliveryTime.minute >= 60)
    {
        order1.deliveryTime.minute = order1.deliveryTime.minute - 60;
        order1.deliveryTime.hour = order1.deliveryTime.hour + 1;
    }
    if (order1.deliveryTime.hour >= 24)
    {
        order1.deliveryTime.hour = order1.deliveryTime.hour - 24;
        printf("Order 1: Next day delivery\n");
    }

    order2.deliveryTime = order2.orderTime;
    order2.deliveryTime.minute = order2.deliveryTime.minute + minutes;
    while (order2.deliveryTime.minute >= 60)
    {
        order2.deliveryTime.minute = order2.deliveryTime.minute - 60;
        order2.deliveryTime.hour = order2.deliveryTime.hour + 1;
    }
    if (order2.deliveryTime.hour >= 24)
    {
        order2.deliveryTime.hour = order2.deliveryTime.hour - 24;
        printf("Order 2: Next day delivery\n");
    }

    printComparison(&order1, &order2);

    
    prices[0] = order1.price;
    prices[1] = order2.price;

    highest = 0;
    for (i = 1; i < 2; i++)
    {
        if (prices[i] > prices[highest])
    {
            highest = i;
    }
    }

    difference = prices[highest] - prices[1 - highest];
    printf("\nOrder %d has the higher price.\n", highest + 1);
    printf("Difference: %.2f\n", difference);

    return 0;
}