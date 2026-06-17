// Compile: gcc -fno-stack-protector -no-pie -o vuln_fmt vuln_fmt.c
#include <stdio.h>
#include <string.h>

// TODO: Find the address of this function
void win(void)
{
    printf("You Win! Format string exploit successful.\n");
}

// TODO: Overwrite this variable using %n
// Find its address with: objdump -t vuln_fmt | grep can_win
int can_win = 0;

// TODO: Find GOT entries for target functions
// objdump -R vuln_fmt | grep printf

int main(int argc, char *argv[])
{
    char buf[256];

    setbuf(stdout, NULL);

    printf("Enter your input: ");
    if (fgets(buf, sizeof(buf), stdin) == NULL) {
        return 1;
    }

    // BUG: user input is used directly as the format string
    // Try: %x.%x.%x.%x.%x.%x to leak stack values
    // Try: %n to crash (it dereferences whatever is on the stack)
    printf(buf);

    printf("\n");

    if (can_win) {
        win();
    } else {
        printf("can_win is still 0\n");
    }

    return 0;
}
