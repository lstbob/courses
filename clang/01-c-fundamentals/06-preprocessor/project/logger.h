#ifndef LOGGER_H
#define LOGGER_H

#include <stdio.h>

// TODO: Define log levels
// LOG_LEVEL_ERROR = 0
// LOG_LEVEL_WARN  = 1
// LOG_LEVEL_INFO  = 2
// LOG_LEVEL_DEBUG = 3

// TODO: Define LOG_ERROR, LOG_WARN, LOG_INFO, LOG_DEBUG macros
//       Each should use __FILE__, __LINE__, and __func__
//       Format: [LEVEL] file:line (function): message
//       Only compile if current LOG_LEVEL >= required level
//       Example: LOG_INFO("x = %d\n", x) ->
//         fprintf(stderr, "[INFO] %s:%d (%s): x = 42\n", __FILE__, __LINE__, __func__)

#endif
