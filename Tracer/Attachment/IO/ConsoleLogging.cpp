#include "ConsoleLogging.h"

#include "State.h"

#include <pthread.h>
#include <cstdio>

namespace IO::ConsoleLogging {
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    void log(char const* prefix, const char* colour, char const* format, va_list args) {
        static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

        pthread_mutex_lock(&mutex);

        printf("%s%s", colour, prefix);
        vprintf(format, args);
        printf("\033[0m");

        pthread_mutex_unlock(&mutex);
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    void info(char const* format, ...) {
        if (getState().logLevel < 1) return;

        va_list args;

        va_start(args, format);
        log(" [INFO] ", "\033[37m", format, args);
        va_end(args);
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    void error(char const* format, ...) {
        if (getState().logLevel < 2) return;

        va_list args;

        va_start(args, format);
        log("[ERROR] ", "\033[31m", format, args);
        va_end(args);
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    void warn(char const* format, ...) {
        if (getState().logLevel < 3) return;

        va_list args;

        va_start(args, format);
        log(" [WARN] ", "\033[33m", format, args);
        va_end(args);
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    void debug(char const* format, ...) {
        if (getState().logLevel < 4) return;

        va_list args;

        va_start(args, format);
        log("[DEBUG] ", "\033[34m", format, args);
        va_end(args);
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    const char* separator{ "-------------------------------------------------------------------------------------------------------\n" };
}