#include "logger.h"

int main(void)
{
    LOG_ERROR("This is an error message");
    LOG_WARN("This is a warning message");
    LOG_INFO("This is an info message");
    LOG_DEBUG("This is a debug message");

    // Test: only ERROR and WARN should appear with LOG_LEVEL=1
    return 0;
}
