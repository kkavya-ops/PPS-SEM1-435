/* Q5: parse, classify and update counters separately.
   Contract of processPacket():
   - text, counters, error and delta must be non-NULL.
   - error and delta must be different objects, not inside *counters.
   - On a contract violation it returns -1 and writes NOTHING.
   - Otherwise it returns 0 and sets *error and *delta.
   - Counters change only when a packet is accepted. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#define CHANNELS 8
#define MAX_SIZE 1500

enum { ERR_NONE, ERR_MALFORMED, ERR_RANGE };

typedef struct { int channel; long size; } Packet;
typedef struct { int accepted; long bytes; } Counters;

/* Reads exactly "channel size"; returns 1 on success */
int parsePacket(const char *text, Packet *pkt)
{
    char *end1, *end2;
    long ch, size;

    errno = 0;
    ch = strtol(text, &end1, 10);
    if (end1 == text || !isspace((unsigned char)*end1))
        return 0;
    size = strtol(end1, &end2, 10);
    if (end2 == end1 || errno == ERANGE)
        return 0;
    while (isspace((unsigned char)*end2))
        end2++;
    if (*end2 != '\0' || ch < 0 || ch >= CHANNELS)
        return 0;
    pkt->channel = (int)ch;
    pkt->size = size;
    return 1;
}

int classifyPacket(const Packet *pkt)
{
    return (pkt->size >= 1 && pkt->size <= MAX_SIZE) ? ERR_NONE : ERR_RANGE;
}

void commitPacket(Counters *c, const Packet *pkt)
{
    c->accepted++;
    c->bytes += pkt->size;
}

int processPacket(const char *text, Counters *counters, int *error, int *delta)
{
    Packet pkt;
    int result, change = 0;

    /* Guard comes before any write */
    if (text == NULL || counters == NULL || error == NULL || delta == NULL)
        return -1;
    if (error == delta ||
        error == &counters->accepted || delta == &counters->accepted)
        return -1;

    result = parsePacket(text, &pkt) ? classifyPacket(&pkt) : ERR_MALFORMED;
    if (result == ERR_NONE) {
        commitPacket(counters, &pkt);
        change = 1;
    }
    *error = result;
    *delta = change;
    return 0;
}

int main(void)
{
    Counters c = {0, 0};
    char line[64];
    int error, delta, shared = 99;

    printf("Enter packets as: channel size (blank line to stop)\n");
    while (fgets(line, sizeof line, stdin) != NULL && line[0] != '\n') {
        if (strchr(line, '\n') == NULL && !feof(stdin)) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF)
                ;
            printf("Rejected: line too long\n");
            continue;
        }
        if (processPacket(line, &c, &error, &delta) != 0) {
            printf("Contract violation\n");
            continue;
        }
        printf("error=%d delta=%d accepted=%d bytes=%ld\n",
               error, delta, c.accepted, c.bytes);
    }

    /* Demonstration: the same address passed for both outputs */
    {
        Counters before = c;
        int status = processPacket("1 100", &c, &shared, &shared);
        printf("\nAlias test: status=%d shared=%d counters %s\n",
               status, shared,
               (c.accepted == before.accepted && c.bytes == before.bytes)
                   ? "unchanged" : "CHANGED");
    }
    return 0;
}
