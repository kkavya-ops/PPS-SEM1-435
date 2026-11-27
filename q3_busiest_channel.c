/* Q3: busiest valid channel, then packet-size searches.
   Duplicate rule: return the FIRST original index holding the key.
   Traffic tie rule: list all tied channels, lowest ID first. */
#include <stdio.h>
#include <stdlib.h>

#define MAX_PACKETS 40
#define CHANNELS 8
#define WINDOWS 10
#define INVALID_SIZE (-1)
#define MAX_SIZE 65535

typedef struct {
    int size;
    int index;      /* original position (identity mapping) */
} Item;

int sequentialSearch(const int a[], int n, int key)
{
    int i;
    for (i = 0; i < n; i++)
        if (a[i] == key)
            return i;
    return -1;
}

/* Order by size, then original index, so duplicates stay stable */
int compareItems(const void *x, const void *y)
{
    const Item *a = x, *b = y;
    if (a->size != b->size)
        return (a->size > b->size) - (a->size < b->size);
    return a->index - b->index;
}

/* Lower-bound binary search on the sorted copy */
int binarySearch(const Item s[], int n, int key)
{
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (s[mid].size < key)
            lo = mid + 1;
        else
            hi = mid;
    }
    return (lo < n && s[lo].size == key) ? s[lo].index : -1;
}

int main(void)
{
    int size[MAX_PACKETS], channel[MAX_PACKETS], window;
    long traffic[CHANNELS][WINDOWS] = {{0}};
    long total[CHANNELS] = {0}, best = 0;
    int valid[CHANNELS] = {0};
    Item sorted[MAX_PACKETS];
    int n, q, i, c, w, key, pos, logn, useBinary;

    printf("Number of packets (0-%d): ", MAX_PACKETS);
    if (scanf("%d", &n) != 1 || n < 0 || n > MAX_PACKETS) {
        printf("INVALID packet count\n");
        return 1;
    }
    for (i = 0; i < n; i++) {
        printf("Packet %d - size channel(0-%d) window(0-%d): ",
               i, CHANNELS - 1, WINDOWS - 1);
        if (scanf("%d %d %d", &size[i], &channel[i], &window) != 3) {
            printf("INVALID input\n");
            return 1;
        }
        if (channel[i] < 0 || channel[i] >= CHANNELS ||
            window < 0 || window >= WINDOWS ||
            size[i] == 0 || size[i] < INVALID_SIZE || size[i] > MAX_SIZE) {
            printf("  Rejected: field out of range\n");
            size[i] = INVALID_SIZE;
        }
        if (size[i] != INVALID_SIZE) {
            traffic[channel[i]][window] += size[i];
            valid[channel[i]]++;
        }
    }

    printf("\nTraffic matrix (rows = channels, columns = windows)\n");
    for (c = 0; c < CHANNELS; c++) {
        printf("CH%d:", c);
        for (w = 0; w < WINDOWS; w++) {
            printf(" %6ld", traffic[c][w]);
            total[c] += traffic[c][w];
        }
        printf(" | total %ld\n", total[c]);
        if (total[c] > best)
            best = total[c];
    }
    if (best == 0)
        printf("No valid traffic\n");
    else {
        printf("Busiest channel(s), %ld bytes:", best);
        for (c = 0; c < CHANNELS; c++)
            if (valid[c] > 0 && total[c] == best)
                printf(" CH%d", c);
        printf("\n");
    }

    printf("\nNumber of size queries: ");
    if (scanf("%d", &q) != 1 || q < 0) {
        printf("INVALID query count\n");
        return 1;
    }
    /* Compare estimated costs: q*n against sort + q binary searches */
    for (logn = 0; (1 << logn) < n + 1; logn++)
        ;
    useBinary = (long long)q * n > (long long)n * logn + (long long)q * logn;
    if (useBinary) {
        for (i = 0; i < n; i++) {       /* original stays unsorted */
            sorted[i].size = size[i];
            sorted[i].index = i;
        }
        qsort(sorted, n, sizeof sorted[0], compareItems);
    }
    printf("Strategy: %s\n",
           useBinary ? "binary search on sorted copy" : "sequential search");

    for (i = 0; i < q; i++) {
        printf("Size to find: ");
        if (scanf("%d", &key) != 1) {
            printf("INVALID query\n");
            return 1;
        }
        if (key <= 0) {
            printf("  INVALID key\n");
            continue;
        }
        pos = useBinary ? binarySearch(sorted, n, key)
                        : sequentialSearch(size, n, key);
        if (pos < 0)
            printf("  %d not found\n", key);
        else
            printf("  %d first at index %d (CH%d)\n", key, pos, channel[pos]);
    }
    return 0;
}
