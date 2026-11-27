/* Q2: count retry bursts within a window of feedback codes.
   1 = success, 0 = failure (4 failures exhaust a burst), -1 = malformed.
   Any other code is also treated as malformed (most restrictive). */
#include <stdio.h>

#define MAX_WINDOW 100
#define MAX_FAILURES 4

int main(void)
{
    int code[MAX_WINDOW];
    int n, i;
    int failures = 0;
    int success = 0, exhausted = 0, malformed = 0;

    printf("Enter window size (0-%d): ", MAX_WINDOW);
    if (scanf("%d", &n) != 1 || n < 0 || n > MAX_WINDOW) {
        printf("INVALID window size\n");
        return 1;
    }
    /* Read the whole window first, so bad input commits nothing */
    printf("Enter %d feedback codes: ", n);
    for (i = 0; i < n; i++) {
        if (scanf("%d", &code[i]) != 1) {
            printf("INVALID input: no counts committed\n");
            return 1;
        }
    }

    /* Mutually exclusive branches, most restrictive first */
    for (i = 0; i < n; i++) {
        if (code[i] != 0 && code[i] != 1) {     /* malformed */
            malformed++;
            failures = 0;
        } else if (code[i] == 1) {              /* success */
            success++;
            failures = 0;
        } else if (failures + 1 == MAX_FAILURES) { /* exhaustion */
            exhausted++;
            failures = 0;
        } else {                                /* burst continues */
            failures++;
        }
    }

    printf("Success bursts   : %d\n", success);
    printf("Exhausted bursts : %d\n", exhausted);
    printf("Malformed bursts : %d\n", malformed);
    printf("Completed bursts : %d\n", success + exhausted + malformed);
    if (failures > 0)
        printf("Pending burst    : %d failure(s), not counted\n", failures);
    return 0;
}
