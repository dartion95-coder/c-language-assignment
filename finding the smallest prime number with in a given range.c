#include <stdio.h>
#include <limits.h>

#define MAX_TESTS 1000

int isPrime(int n, int *tests)
{
    int d;

    if (n < 2)
        return 0;

    for (d = 2; d <= n / d; d++)
    {
        if (*tests >= MAX_TESTS)
            return -1;

        (*tests)++;

        if (n % d == 0)
            return 0;
    }

    return 1;
}

int main()
{
    int lo, hi, n;
    int tests = 0;
    int result;

    printf("Enter lower and upper limits: ");
    scanf("%d %d", &lo, &hi);

    if (lo > hi)
    {
        printf("Invalid range\n");
        return 0;
    }

    for (n = lo; ; )
    {
        if (n > hi)
            break;

        result = isPrime(n, &tests);

        if (result == -1)
        {
            printf("Test budget exceeded\n");
            return 0;
        }

        if (result == 1)
        {
            printf("Smallest prime = %d\n", n);
            printf("Divisor tests = %d\n", tests);
            return 0;
        }

        if (n == hi || n == INT_MAX)
            break;

        n++;
    }

    printf("No prime number found\n");
    printf("Divisor tests = %d\n", tests);

    return 0;
}
