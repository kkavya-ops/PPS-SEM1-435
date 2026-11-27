/* Q1: smallest prime sampling interval in [low, high] not above 250.
   Both ends are inclusive and must lie in [2, 1000]. */
#include <stdio.h>

#define MIN_VAL 2
#define MAX_VAL 1000
#define LATENCY_BOUND 250

int isPrime(int n)
{
    int d;
    if (n < 2)
        return 0;
    for (d = 2; d * d <= n; d++)
        if (n % d == 0)
            return 0;
    return 1;
}

int main(void)
{
    int low, high, n;

    printf("Enter low and high: ");
    if (scanf("%d %d", &low, &high) != 2) {
        printf("INVALID: two integers required\n");
        return 1;
    }
    if (low < MIN_VAL || low > MAX_VAL || high < MIN_VAL || high > MAX_VAL) {
        printf("INVALID: values must be in [%d, %d]\n", MIN_VAL, MAX_VAL);
        return 1;
    }
    if (low > high) {
        printf("EMPTY: search interval has no values\n");
        return 0;
    }
    /* Ascending order: the first prime found is the smallest */
    for (n = low; n <= high && n <= LATENCY_BOUND; n++) {
        if (isPrime(n)) {
            printf("SELECTED: %d\n", n);
            return 0;
        }
    }
    printf("NONE: no acceptable interval\n");
    return 0;
}
