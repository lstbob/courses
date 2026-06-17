// Compile: gcc -fstack-protector-strong -o vuln_fixed vuln_fixed.c
#include <stdio.h>
#include <string.h>

void win(void)
{
    printf("You Win! Buffer overflow successful.\n");
}

void vulnerable(void)
{
    char buf[64];

    printf("Enter some text: ");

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

int main(void)
{
    setbuf(stdout, NULL);
    setbuf(stdin, NULL);

    vulnerable();
    return 0;
}
