#include <stdio.h>

#define STOP_LIMIT 2

int main()
{
    int groups, length;
    int i, j;

    int temp, watchdog;
    float voltage;

    int criticalTotal = 0;
    int amberTotal = 0;
    int missingTotal = 0;

    int consecutiveCritical;
    int stopped = 0;

    printf("Enter number of groups: ");
    scanf("%d", &groups);

    for (i = 0; i < groups && !stopped; i++)
    {
        printf("\nEnter frames in group %d: ", i + 1);
        scanf("%d", &length);

        consecutiveCritical = 0;

        for (j = 0; j < length; j++)
        {
            printf("\nEnter temperature voltage watchdog: ");
            scanf("%d %f %d", &temp, &voltage, &watchdog);

            if (temp >= 80 || watchdog == 1 ||
                (voltage != -1 && voltage < 3.0))
            {
                printf("CRITICAL FRAME\n");

                criticalTotal++;
                consecutiveCritical++;
            }
            else
            {
                consecutiveCritical = 0;

                if (voltage == -1)
                {
                    printf("MISSING VOLTAGE\n");
                    missingTotal++;
                }
                else if (temp >= 70 || voltage < 3.3)
                {
                    printf("AMBER FRAME\n");
                    amberTotal++;
                }
                else
                {
                    printf("NOMINAL FRAME\n");
                }
            }

            if (consecutiveCritical >= STOP_LIMIT)
            {
                printf("\nRepeated critical frames detected.\n");
                printf("Acquisition stopped.\n");

                stopped = 1;
                break;
            }
        }
    }

    printf("\n----- FINAL REPORT -----\n");
    printf("Critical frames = %d\n", criticalTotal);
    printf("Amber frames = %d\n", amberTotal);
    printf("Missing voltage frames = %d\n", missingTotal);

    return 0;
}
