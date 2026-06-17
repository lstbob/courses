#include <stdio.h>
#include <string.h>

void log_message(const char *user_input)
{
    char buf[256];
    snprintf(buf, sizeof(buf), "%s", user_input);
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
