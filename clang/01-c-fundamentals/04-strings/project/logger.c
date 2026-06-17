#include <stdio.h>
#include <string.h>

// TODO: This logger is VULNERABLE. Can you see why?
void log_message(const char *user_input)
{
    char buf[256];
    // TODO: This is unsafe! Fix it to use snprintf
    sprintf(buf, user_input);
    printf("[LOG] %s\n", buf);
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <message>\n", argv[0]);
        return 1;
    }

    log_message(argv[1]);
    return 0;
}
