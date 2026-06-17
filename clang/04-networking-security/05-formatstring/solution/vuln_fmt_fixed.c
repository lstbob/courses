// Compile: gcc -o vuln_fmt_fixed vuln_fmt_fixed.c
#include <stdio.h>
#include <string.h>

void win(void)
{
    printf("You Win! Format string exploit successful.\n");
}

int can_win = 0;

int main(int argc, char *argv[])
{
    char buf[256];

    setbuf(stdout, NULL);

    printf("Enter your input: ");
    if (fgets(buf, sizeof(buf), stdin) == NULL) {
        return 1;
    }

    printf("%s", buf);

    if (can_win) {
        win();
    } else {
        printf("can_win is still 0\n");
    }

    return 0;
}
