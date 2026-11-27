#include <stdio.h>

#define MAX 8

int countAnomalies(int samples[MAX][MAX],
                   int channel, int n, int threshold)
{
    int j, count = 0;

    for (j = 0; j < n; j++)
    {
        if (samples[channel][j] != -1 &&
            samples[channel][j] > threshold)
        {
            count++;
        }
    }

    return count;
}

int main()
{
    int id[MAX];
    int samples[MAX][MAX];
    int index[MAX];

    int channels, n, threshold;
    int i, j, key, k;

    printf("Enter number of channels (max 8): ");
    scanf("%d", &channels);

    if (channels < 1 || channels > MAX)
        return 0;

    printf("Enter samples per channel (max 8): ");
    scanf("%d", &n);

    if (n < 1 || n > MAX)
        return 0;

    printf("Enter anomaly threshold: ");
    scanf("%d", &threshold);

    for (i = 0; i < channels; i++)
    {
        printf("\nEnter channel ID: ");
        scanf("%d", &id[i]);

        printf("Enter %d samples: ", n);

        for (j = 0; j < n; j++)
        {
            scanf("%d", &samples[i][j]);
        }

        index[i] = i;
    }

    /* Insertion sort using only index array */

    for (i = 1; i < channels; i++)
    {
        key = index[i];
        j = i - 1;

        while (j >= 0 &&
          countAnomalies(samples, index[j], n, threshold) <
          countAnomalies(samples, key, n, threshold))
        {
            index[j + 1] = index[j];
            j--;
        }

        index[j + 1] = key;
    }

    printf("\n----- CHANNEL RANKING -----\n");

    for (i = 0; i < channels; i++)
    {
        k = index[i];

        printf("Rank %d: Channel ID = %d, Anomalies = %d\n",
               i + 1, id[k],
               countAnomalies(samples, k, n, threshold));
    }

    return 0;
}
