#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#include <cstdio>
#include <cstdarg>
#include <cstring>
#include <pthread.h>
#include <link.h>
#include <sys/auxv.h>
#include <sys/mman.h>
#include <malloc.h>
#include <cstdlib>
#include <ctime>
#include <string>

#include "State.h"
#include "FuncTypeDefs.h"
#include "IO/ConsoleLogging.h"
#include "Utilities/Utilities.h"

////////////////////////////////////////////////////////////////////////////////////////////////////
// Entry point

void initialise() {
    // Get the value of the LD_PRELOAD environment variable.
    getState().tracerAttachmentLibraryPath = Utilities::getLdPreloadEnvironmentVariableValue();

    // Iterate over all loaded shared objects and change their GOT tables.
    dl_iterate_phdr([](dl_phdr_info* info, size_t size, void* data) -> int {
        IO::ConsoleLogging::debug(IO::ConsoleLogging::separator);
        IO::ConsoleLogging::debug("Updating GOT table for shared object: \"%s\".\n", info->dlpi_name);

        // Insert the custom tracer functions into the shared object.
        Utilities::updateGotForSharedObject(info->dlpi_addr, /* The base address where the shared object is loaded into memory. */
                                            info->dlpi_phdr, /* The program header table. */
                                            info->dlpi_phnum /* The number of segments in the program header table. */);

        return 0;
    }, nullptr);

    IO::ConsoleLogging::debug(IO::ConsoleLogging::separator);
    IO::ConsoleLogging::debug("Finished updating GOT tables for shared objects.\n");
    IO::ConsoleLogging::debug(IO::ConsoleLogging::separator);
    IO::ConsoleLogging::debug("Beginning of target program output:\n");
}

__attribute__((constructor))
static void init() {
    initialise();
}

////////////////////////////////////////////////////////////////////////////////////////////////////