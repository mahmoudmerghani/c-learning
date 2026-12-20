#include <stdio.h>
#include <string.h>

struct UTF8ReaderState
{
    char last_partial_char_buf[3];
    size_t last_partial_char_len;
};

struct UTF8ReaderState create_utf8_reader(void)
{
    return (struct UTF8ReaderState){.last_partial_char_buf = {0, 0, 0}, .last_partial_char_len = 0};
}

size_t utf8_read(FILE *fp, char *buf, size_t size, struct UTF8ReaderState *utf8_reader)
{
    if (size < 5) {
        return (size_t)-1;
    }
    
    for (int i = 0; i < utf8_reader->last_partial_char_len; i++)
    {
        buf[i] = utf8_reader->last_partial_char_buf[i];
    }

    size_t num_of_bytes_read = fread(buf + utf8_reader->last_partial_char_len, 1, size - utf8_reader->last_partial_char_len - 1, fp);

    if (num_of_bytes_read == 0) {
        return 0;
    }

    int last_char_index = num_of_bytes_read + utf8_reader->last_partial_char_len - 1;
    buf[last_char_index + 1] = '\0';
    int i = last_char_index;

    while (i >= 0 && (unsigned char)buf[i] >> 6 == 0x02)
    {
        i--;
    }

    if (i < 0) {
        return (size_t)-1;
    }

    int diff = last_char_index - i;
    
    if (diff > 3) {
        return (size_t)-1;
    }
    
    int shifts_and_prefixes_per_deff[4][2] = {{7, 0}, {5, 6}, {4, 14}, {3, 30}};
    if ((unsigned char)buf[i] >> shifts_and_prefixes_per_deff[diff][0] == shifts_and_prefixes_per_deff[diff][1])
    {
        utf8_reader->last_partial_char_len = 0;
        return last_char_index + 1;
    }
    else
    {
        memcpy(utf8_reader->last_partial_char_buf, buf + i, diff + 1);
        memset(buf + i, 0, diff + 1);
        utf8_reader->last_partial_char_len = diff + 1;
        return i;
    }
}

int main(void)
{
    FILE *fp = fopen("foo.txt", "rb");
    struct UTF8ReaderState reader = create_utf8_reader();

    if (!fp)
    {
        perror("fopen foo.txt");
        return 1;
    }

    char buf[8];
    int call = 1;

    for (;;)
    {
        memset(buf, 0, sizeof buf); /* so an empty read leaves buf[0] == '\0' */
        utf8_read(fp, buf, sizeof buf, &reader);

        if (buf[0] == '\0') /* nothing written: EOF (or no progress) */
            break;

        printf("call %d: [%s] (%zu bytes)\n", call++, buf, strlen(buf));
    }

    fclose(fp);
    return 0;
}