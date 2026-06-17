#include "logger.h"

int main(void)
{
    LOG_ERROR("This is an error message\n");
    LOG_WARN("This is a warning message\n");
    LOG_INFO("This is an info message\n");
    LOG_DEBUG("This is a debug message\n");

    return 0;
}
