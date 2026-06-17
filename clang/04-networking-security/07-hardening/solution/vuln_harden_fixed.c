#include <stdio.h>
#include <string.h>

static void vulnerable_gets(void)
{
    char buf[64];
    printf("Enter text: ");
    if (fgets(buf, sizeof(buf), stdin) == NULL) {
        printf("Error reading input\n");
        return;
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    }
    printf("You entered: %s\n", buf);
}

static void vulnerable_sprintf(const char *input)
{
    char buf[64];
    int n = snprintf(buf, sizeof(buf), "Input: %s", input);
    if (n < 0 || (size_t)n >= sizeof(buf)) {
        printf("Input too long, truncated\n");
    }
    printf("%s\n", buf);
}

int main(int argc, char *argv[])
{
    setbuf(stdout, NULL);

    vulnerable_gets();

    if (argc > 1) {
        vulnerable_sprintf(argv[1]);
    }

    return 0;
}
