#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// TODO: Implement str_reverse that reverses the string in-place
//       Use ONLY pointer arithmetic (no array indexing)
//       Example: "hello" -> "olleh"
void str_reverse(char *s)
{
    // TODO: Find length using pointer traversal
    // TODO: Use two pointers (start, end) to swap characters
}

// TODO: Implement str_split that splits a string by delimiter
//       Returns heap-allocated array of heap-allocated tokens
//       Sets *count to number of tokens found
//       Example: str_split("a,b,c", ',') -> ["a", "b", "c"], count=3
char **str_split(const char *s, char delim, size_t *count)
{
    // TODO: Count number of delimiters to determine token count
    // TODO: Allocate array of char* pointers
    // TODO: Walk through string, extract each token
    // TODO: Return the array of tokens
    return NULL;
}

// TODO: Free all memory allocated by str_split
void str_split_free(char **tokens, size_t count)
{
    // TODO: Free each token string
    // TODO: Free the token array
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
