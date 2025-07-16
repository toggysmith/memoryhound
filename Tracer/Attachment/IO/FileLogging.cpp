#include "FileLogging.h"

#include "State.h"
#include "Utilities/Utilities.h"

#include <mutex>
#include <cstdarg>
#include <execinfo.h>
#include <thread>
#include <cstdio>

namespace IO::FileLogging {
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    void record(char const* format, ...) {
        static std::mutex fileMutex;
        std::lock_guard guard(fileMutex);

        // Record timestamp.
        timespec ts{};
        clock_gettime(CLOCK_REALTIME, &ts);
        uint64_t unixTimestamp = (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;

        // Initialise the file to write to if it hasn't been already.
        static FILE* file{ nullptr };

        if (nullptr == file) {
            // Calculate the required buffer size.
            int bufferSize{ snprintf(nullptr, 0, "./trace/raw/%lu.mtrace", unixTimestamp) + 1 }; // WHY: +1 is for null-terminator

            if (bufferSize > 0) {
                char* fileName{ static_cast<char*>(getState().originalMalloc(bufferSize)) };

                snprintf(fileName, bufferSize, "./trace/raw/%lu.mtrace", unixTimestamp);
                file = fopen(fileName, "a");

                if (nullptr == file) {
                    getState().originalFree(fileName);
                } else {
                    fprintf(file, "%s\n", Utilities::getTargetExecutablePath());
                }
            }
        }

        fprintf(file, "%lu,", unixTimestamp);

        // Record process IDs.
        fprintf(file, "%d,", getState().processId);
        fprintf(file, "%d,", getState().parentProcessId);

        // Get a full backtrace.
        const int backtrace_limit = 1024;
        void* bt[backtrace_limit];
        int bt_size = backtrace(bt, backtrace_limit) - 1;

        fprintf(file, "%d,", bt_size - 1); // WHY: Subtract 1 to exclude this function.

        // WHY: Start at 1 to exclude this function.
        for (int i = 1; i < bt_size; i++) {
            fprintf(file, "%p,", bt[i]);
        }
        ////////////////////////

        va_list args;

        va_start(args, format);
        fprintf(file, "%lu,", std::hash<std::thread::id>{}(std::this_thread::get_id()));
        vfprintf(file, format, args);
        fflush(file);
        va_end(args);
    }
}
