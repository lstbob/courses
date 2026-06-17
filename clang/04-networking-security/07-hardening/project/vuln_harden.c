// Compile: gcc -o vuln_harden vuln_harden.c
#include <stdio.h>
#include <string.h>

// BUG: gets() with no bounds check
void vulnerable_gets(void)
{
    char buf[64];
    printf("Enter text: ");
    gets(buf);
    printf("You entered: %s\n", buf);
}

// BUG: sprintf with no bounds check
void vulnerable_sprintf(const char *input)
{
    char buf[64];
    sprintf(buf, "Input: %s", input);
    printf("%s\n", buf);
}

int main(int argc, char *argv[])
{
    setbuf(stdout, NULL);

    // TODO: This code has multiple vulnerabilities
    // After hardening with -fstack-protector and -D_FORTIFY_SOURCE,
    // these should be caught at compile time or runtime

    vulnerable_gets();

    if (argc > 1) {
        vulnerable_sprintf(argv[1]);
    }

    return 0;
}
