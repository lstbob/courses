#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void str_reverse(char *s)
{
    if (s == NULL) return;

    char *start = s;
    char *end = s;

    while (*end != '\0') {
        end++;
    }
    if (end != start) {
        end--;
    }

    while (start < end) {
        char tmp = *start;
        *start = *end;
        *end = tmp;
        start++;
        end--;
    }
}

char **str_split(const char *s, char delim, size_t *count)
{
    if (s == NULL || count == NULL) return NULL;

    *count = 1;
    const char *p = s;
    while (*p) {
        if (*p == delim) (*count)++;
        p++;
    }

    char **tokens = malloc(*count * sizeof(char *));
    if (tokens == NULL) return NULL;

    size_t idx = 0;
    const char *start = s;
    const char *end;

    while (*start) {
        end = start;
        while (*end && *end != delim) {
            end++;
        }

        size_t len = (size_t)(end - start);
        tokens[idx] = malloc(len + 1);
        if (tokens[idx] == NULL) {
            for (size_t j = 0; j < idx; j++) free(tokens[j]);
            free(tokens);
            return NULL;
        }

        char *dst = tokens[idx];
        const char *src = start;
        while (src < end) {
            *dst++ = *src++;
        }
        *dst = '\0';
        idx++;

        if (*end == '\0') break;
        start = end + 1;
    }

    *count = idx;
    return tokens;
}

void str_split_free(char **tokens, size_t count)
{
    if (tokens == NULL) return;
    for (size_t i = 0; i < count; i++) {
        free(tokens[i]);
    }
    free(tokens);
}

int main(void)
{
    char test[] = "hello";
    str_reverse(test);
    printf("Reversed: %s\n", test);

    size_t count;
    char **tokens = str_split("apple,banana,cherry", ',', &count);
    for (size_t i = 0; i < count; i++) {
        printf("Token %zu: %s\n", i, tokens[i]);
    }
    str_split_free(tokens, count);

    return 0;
}
