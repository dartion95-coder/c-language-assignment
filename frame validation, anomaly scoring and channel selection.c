#include <stdio.h>

typedef struct
{
    double temperature;
    double voltage;
    int watchdog;
    int channelIndex;
} Frame;

/* Status values */
#define INVALID  -1
#define NOMINAL   0
#define AMBER     1
#define CRITICAL  2
#define MISSING   3

/* Function 1: Validate frame */
int validateFrame(Frame f)
{
    if (f.temperature < -100 ||
        f.temperature > 200)
        return 0;

    if (f.voltage != -1 &&
        (f.voltage < 0 || f.voltage > 10))
        return 0;

    if (f.watchdog != 0 && f.watchdog != 1)
        return 0;

    if (f.channelIndex < 0 ||
        f.channelIndex > 7)
        return 0;

    return 1;
}

/* Function 2: Calculate anomaly score */
int anomalyScore(Frame f)
{
    if (f.temperature >= 80 ||
        (f.voltage != -1 && f.voltage < 3.0) ||
        f.watchdog == 1)
        return CRITICAL;

    if (f.temperature >= 70 ||
        (f.voltage != -1 && f.voltage < 3.3))
        return AMBER;

    if (f.voltage == -1)
        return MISSING;

    return NOMINAL;
}

/* Function 3: Select channel */
int selectChannel(Frame f)
{
    return f.channelIndex;
}

/* Process one frame */
void processFrame(Frame f, int *status,
                  int *selectedIndex)
{
    int score;

    if (status == NULL || selectedIndex == NULL)
        return;

    if (!validateFrame(f))
    {
        *status = INVALID;

        /* Previous selected index is unchanged */
        return;
    }

    score = anomalyScore(f);

    *status = score;

    *selectedIndex = selectChannel(f);
}

int main()
{
    Frame f1, f2;

    int status1, status2;
    int selectedIndex = 5;

    printf("Enter first frame:\n");
    printf("Temperature Voltage Watchdog ChannelIndex: ");

    scanf("%lf %lf %d %d",
          &f1.temperature,
          &f1.voltage,
          &f1.watchdog,
          &f1.channelIndex);

    processFrame(f1, &status1, &selectedIndex);

    printf("\nFirst frame status = %d\n", status1);
    printf("Selected index = %d\n", selectedIndex);

    printf("\nEnter second frame:\n");
    printf("Temperature Voltage Watchdog ChannelIndex: ");

    scanf("%lf %lf %d %d",
          &f2.temperature,
          &f2.voltage,
          &f2.watchdog,
          &f2.channelIndex);

    processFrame(f2, &status2, &selectedIndex);

    printf("\nSecond frame status = %d\n", status2);
    printf("Selected index = %d\n", selectedIndex);

    return 0;
}
