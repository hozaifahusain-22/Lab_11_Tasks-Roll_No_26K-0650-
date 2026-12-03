#include <stdio.h>

typedef struct
{
    char deviceName[30];
    char deviceType;
    float powerRating;
    int isOn, level;
    float hoursUsed;
} Device;

void toggleDevice(Device *d)
{
    d->isOn = !d->isOn;
    d->level = d->isOn * 3;
}

void setLevel(Device *d, int newLevel)
{
    if (d->isOn == 1 && newLevel >= 0 && newLevel <= 5)
    {
        d->level = newLevel;
    }
    else
    {
        printf("Not allowed\n");
    }
}

float calculatePowerUsage(Device *d, float hours)
{
    return d->isOn * d->powerRating * hours * (d->level / 5.0);
}

void updateHours(Device *d, float hours)
{
    if (d->isOn == 1)
    {
        d->hoursUsed += hours;
    }
}

void printDeviceStatus(Device *d)
{
    char *type = "AC";
    if (d->deviceType == 'L')
    {
        type = "Light";
    }
    else if (d->deviceType == 'F')
    {
        type = "Fan";
    }
    printf("%s [%s] : %s (Level %d) : %.0fW : %.1f hrs\n", d->deviceName, type,
           d->isOn ? "ON" : "OFF", d->level, d->powerRating, d->hoursUsed);
}

void masterOff(Device *devices, int n)
{
    for (int i = 0; i < n; i++)
    {
        (devices + i)->isOn = 0;
        (devices + i)->level = 0;
    }
}

int main()
{
    Device devices[10], *p, *maxP = devices, *maxH = devices;
    int n, count = 0;
    float total = 0;

    printf("How many devices (1-10): ");
    scanf("%d", &n);

    for (p = devices; p < devices + n; p++)
    {
        printf("Name, Type(L/F/C), Watts, ON(1/0), Level, Hours (press Enter after each):\n");
        scanf(" %[^\n] %c %f %d %d %f", p->deviceName, &p->deviceType,
              &p->powerRating, &p->isOn, &p->level, &p->hoursUsed);
    }

    // testing functions on first device
    toggleDevice(devices);
    setLevel(devices, 4);
    updateHours(devices, 1);

    for (p = devices; p < devices + n; p++)
    {
        printDeviceStatus(p);
        count += p->isOn;
        total += calculatePowerUsage(p, p->hoursUsed);
        if (calculatePowerUsage(p, p->hoursUsed) > calculatePowerUsage(maxP, maxP->hoursUsed))
        {
            maxP = p;
        }
        if (p->hoursUsed > maxH->hoursUsed)
        {
            maxH = p;
        }
    }

    printf("Devices ON: %d\n", count);
    if (total > 0)
    {
        printf("Most power: %s\n", maxP->deviceName);
    }
    printf("Total: %.2f Wh, Cost: Rs. %.2f\n", total, total / 1000 * 15);
    printf("Most used: %s\n", maxH->deviceName);
    if (maxH->hoursUsed > 8)
    {
        printf("Warning! More than 8 hours\n");
    }

    masterOff(devices, n);
    printf("All devices OFF\n");
}