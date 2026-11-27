/* Q4: line format is  COMMAND TAG free-text message
   Only the second field is compared with the tag, and tokens must match
   completely. A line may hold at most 31 characters (newline excluded). */
#include <stdio.h>
#include <string.h>

#define SIZE 32
#define COMMAND "SEND"
#define TAG "CH1"

enum { LINE_END, LINE_OK, LINE_TOO_LONG };

int readLine(char buf[], int size, FILE *fp)
{
    size_t len;
    int ch;

    if (fgets(buf, size, fp) == NULL)
        return LINE_END;
    len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {  /* remove only if read */
        buf[len - 1] = '\0';
        return LINE_OK;
    }
    /* No newline: exact fit, last line, or overlong */
    ch = fgetc(fp);
    if (ch == '\n' || ch == EOF)
        return LINE_OK;
    while ((ch = fgetc(fp)) != '\n' && ch != EOF)
        ;                                   /* discard the remainder */
    return LINE_TOO_LONG;
}

/* True if the next space-separated token equals word; advances *p */
int nextTokenIs(const char **p, const char *word)
{
    const char *start;
    size_t len;

    while (**p == ' ')
        (*p)++;
    start = *p;
    while (**p != ' ' && **p != '\0')
        (*p)++;
    len = (size_t)(*p - start);
    return len == strlen(word) && strncmp(start, word, len) == 0;
}

int main(void)
{
    char line[SIZE], out[SIZE];
    const char *p, *label;
    int status, number = 0;

    while ((status = readLine(line, SIZE, stdin)) != LINE_END) {
        number++;
        if (status == LINE_TOO_LONG) {
            printf("%d: REJECTED (line too long)\n", number);
            continue;
        }
        p = line;
        if (!nextTokenIs(&p, COMMAND))
            label = " [BADCMD]";
        else if (!nextTokenIs(&p, TAG))
            label = " [OTHER]";
        else
            label = " [MATCH]";

        /* Never write a partial classification */
        if (strlen(line) + strlen(label) >= SIZE) {
            printf("%d: NO ROOM for%s\n", number, label);
            continue;
        }
        strcpy(out, line);
        strcat(out, label);
        printf("%d: %s\n", number, out);
    }
    return 0;
}
