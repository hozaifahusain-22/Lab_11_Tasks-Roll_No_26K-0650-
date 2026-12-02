#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define N 3

typedef struct
{
    char name[30];
    char classType;
    int health;
    int attack;
    int defense;
    int speed;
    float powerScore;
} Character;

void printRoster(Character *arr, int n)
{
    int i;
    printf("\nName\tClass\tHP\tATK\tDEF\tSPD\tPower\n");
    for (i = 0; i < n; i++)
    {
        printf("%s\t%c\t%d\t%d\t%d\t%d\t%.2f\n", arr[i].name, arr[i].classType,
               arr[i].health, arr[i].attack, arr[i].defense,
               arr[i].speed, arr[i].powerScore);
    }
}

void printCharacterCard(Character *c)
{
    printf("\n--- CHARACTER CARD ---\n");
    printf("Name   : %s\n", c->name);
    printf("Class  : %c\n", c->classType);
    printf("Health : %d\n", c->health);
    printf("Attack : %d\n", c->attack);
    printf("Defense: %d\n", c->defense);
    printf("Speed  : %d\n", c->speed);
    printf("Power  : %.2f\n", c->powerScore);
}

int main()
{
    Character chars[N];
    int i, j, k;
    int duplicate;
    int best,w,m,a;

    for (i = 0; i < N; i++)
    {
        printf("\nCharacter %d\n", i + 1);

        do
        {
            duplicate = 0;
            printf("Name: ");
            scanf("%s", chars[i].name);

            // change name to small letters
            for (k = 0; chars[i].name[k] != '\0'; k++)
            {
                chars[i].name[k] = tolower(chars[i].name[k]);
            }

            // check old names
            for (j = 0; j < i; j++)
            {
                if (strcmp(chars[i].name, chars[j].name) == 0)
                {
                    duplicate = 1;
                    printf("Name already used. Try again.\n");
                }
            }
        } while (duplicate == 1);

        printf("Class (W/M/A): ");
        scanf(" %c", &chars[i].classType);

        printf("Health (100-1000): ");
        scanf("%d", &chars[i].health);
        while (chars[i].health < 100 || chars[i].health > 1000)
        {
            printf("Wrong. Enter again: ");
            scanf("%d", &chars[i].health);
        }

        printf("Attack (10-100): ");
        scanf("%d", &chars[i].attack);
        while (chars[i].attack < 10 || chars[i].attack > 100)
        {
            printf("Wrong. Enter again: ");
            scanf("%d", &chars[i].attack);
        }

        printf("Defense (10-100): ");
        scanf("%d", &chars[i].defense);
        while (chars[i].defense < 10 || chars[i].defense > 100)
        {
            printf("Wrong. Enter again: ");
            scanf("%d", &chars[i].defense);
        }

        printf("Speed (10-100): ");
        scanf("%d", &chars[i].speed);
        while (chars[i].speed < 10 || chars[i].speed > 100)
        {
            printf("Wrong. Enter again: ");
            scanf("%d", &chars[i].speed);
        }
    }

    for (i = 0; i < N; i++)
    {
        chars[i].powerScore = chars[i].health * 0.3 + chars[i].attack * 0.3
                            + chars[i].defense * 0.2 + chars[i].speed * 0.2;
    }

    best = 0;
    i = 1;
    while (i < N)
    {
        if (chars[i].powerScore > chars[best].powerScore)
        {
            best = i;
        }
        i++;
    }
    printf("\nStrongest: %s (%.2f)\n", chars[best].name, chars[best].powerScore);

    w = 0, m = 0, a = 0;
    for (i = 0; i < N; i++)
    {
        if (chars[i].classType == 'W' || chars[i].classType == 'w')
        {
            w++;
        }
        else if (chars[i].classType == 'M' || chars[i].classType == 'm')
        {
            m++;
        }
        else
        {
            a++;
        }
    }
    printf("Warriors: %d, Mages: %d, Archers: %d\n", w, m, a);

    for (i = 0; i < N; i++)
    {
        if (chars[i].powerScore > 700 && chars[i].attack > 80)
        {
            printf("WARNING: %s is overpowered!\n", chars[i].name);
        }
    }

    printRoster(chars, N);
    printCharacterCard(&chars[best]);

}