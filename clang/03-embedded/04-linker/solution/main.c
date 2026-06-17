int g_init = 42;
int g_zero;
const int g_const = 100;

void main(void)
{
    if (g_init != 42) {
        while (1) { }
    }

    if (g_zero != 0) {
        while (1) { }
    }

    if (g_const != 100) {
        while (1) { }
    }

    while (1) { }
}
