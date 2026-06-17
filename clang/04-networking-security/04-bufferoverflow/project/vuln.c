// Compile: gcc -fno-stack-protector -no-pie -z execstack -o vuln vuln.c
#include <stdio.h>
#include <string.h>
#include <unistd.h>

// TODO: Find the address of this function with objdump -d vuln
void win(void)
{
    printf("You Win! Buffer overflow successful.\n");
    // In a real exploit, this would execve("/bin/sh", ...)
}

// TODO: This function has a buffer overflow vulnerability
void vulnerable(void)
{
    char buf[64];

    printf("Enter some text: ");

    // BUG: gets() has no bounds checking
    // Type more than 64 characters to overflow the buffer
    gets(buf);

    printf("You entered: %s\n", buf);
}

int main(void)
{
    // Disable buffering
    setbuf(stdout, NULL);
    setbuf(stdin, NULL);

    vulnerable();
    return 0;
}
