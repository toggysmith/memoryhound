#include "Utilities.h"

#include "State.h"
#include "IO/ConsoleLogging.h"
#include "ELF/Helper.h"
#include "ELF/RelocationTable.h"
#include "ELF/SymbolTable.h"
#include "ELF/StringTable.h"
#include "ELF/SharedObject.h"
#include "FuncTypeDefs.h"
#include "TracerFunctions.h"

#include <unistd.h>
#include <linux/limits.h> // For PATH_MAX
#include <cstring>

namespace Utilities {
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    char* getTargetExecutablePath() {
        char* path{ static_cast<char*>(getState().originalMalloc(PATH_MAX)) };

        if (const ssize_t pathLength{ readlink("/proc/self/exe", path, PATH_MAX - 1) }; -1 == pathLength) {
            IO::ConsoleLogging::error("Could not find the target executable path.\n");
            getState().originalFree(path);
            path = nullptr;
        } else {
            path[pathLength] = '\0';
        }

        return path;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    char* getLdPreloadEnvironmentVariableValue() {
        char** env{ environ };

        while (*env) {
            if (strlen(*env) >= 11 && 0 == strncmp(*env, "LD_PRELOAD=", 11)) {
                const size_t length{ strlen(*env) - 11 };
                char* ldPreloadEnvironmentVariableValue{ static_cast<char*>(getState().originalMalloc(length + 1)) }; // +1 for null terminator
                memcpy(ldPreloadEnvironmentVariableValue, (*env) + 11, length);
                ldPreloadEnvironmentVariableValue[length] = '\0';

                IO::ConsoleLogging::debug("Found value of LD_PRELOAD environment variable to be: \"%s\".\n", ldPreloadEnvironmentVariableValue);

                return ldPreloadEnvironmentVariableValue;
            }

            env++;
        }

        IO::ConsoleLogging::error("Could not find LD_PRELOAD environment variable.\n");

        return nullptr;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    void updateGotForSharedObject(ElfW(Addr) sharedObjectBase, ElfW(Phdr) const* programHeaderTable, uint16_t programHeaderTableSize) {
        // Get the segment in the program header table that holds dynamic linking information.
        const ElfW(Phdr)* dynamicLinkingSegment{ ELF::Helper::getDynamicLinkingSegment(programHeaderTable, programHeaderTableSize) };
        IO::ConsoleLogging::debug("Found dynamic linking segment. The address is %p.\n", dynamicLinkingSegment);

        // Get the relocation table from the dynamic segment.
        const ELF::RelocationTable relocationTable{ ELF::Helper::getRelocationTable(sharedObjectBase, dynamicLinkingSegment) };
        IO::ConsoleLogging::debug("Found relocation table for dynamic section. The base address is %p and the size is %lu bytes.\n", relocationTable.base, relocationTable.size);

        // Get the symbol table from the dynamic segment.
        const ELF::SymbolTable symbolTable{ ELF::Helper::getSymbolTable(sharedObjectBase, dynamicLinkingSegment) };
        IO::ConsoleLogging::debug("Found symbol table for dynamic section. The base address is %p and the size of each entry is %lu bytes.\n", symbolTable.base, symbolTable.entrySize);

        // Get the string table from the dynamic segment.
        const ELF::StringTable stringTable{ ELF::Helper::getStringTable(sharedObjectBase, dynamicLinkingSegment) };
        IO::ConsoleLogging::debug("Found string table for dynamic section. The base address is %p and the size is %lu bytes.\n", stringTable.base, stringTable.size);

        // Create a combined representation of the shared object.
        const ELF::SharedObject sharedObject = { sharedObjectBase, relocationTable, symbolTable, stringTable };

        // Replace each memory management function (or other relevant functions) with a replacement tracer version.
        replaceFunctionInGot<MallocFunc>(sharedObject, getState().originalMalloc, replacementMalloc, "malloc");
        replaceFunctionInGot<CallocFunc>(sharedObject, getState().originalCalloc, replacementCalloc, "calloc");
        replaceFunctionInGot<ReallocFunc>(sharedObject, getState().originalRealloc, replacementRealloc, "realloc");
        replaceFunctionInGot<FreeFunc>(sharedObject, getState().originalFree, replacementFree, "free");
        replaceFunctionInGot<FreeSizedFunc>(sharedObject, getState().originalFreeSized, replacementFreeSized, "free_sized");
        replaceFunctionInGot<FreeAlignedSizedFunc>(sharedObject, getState().originalFreeAlignedSized, replacementFreeAlignedSized, "free_aligned_sized");
        replaceFunctionInGot<AlignedAllocFunc>(sharedObject, getState().originalAlignedAlloc, replacementAlignedAlloc, "aligned_alloc");

        replaceFunctionInGot<MmapFunc>(sharedObject, getState().originalMmap, replacementMmap, "mmap");
        replaceFunctionInGot<MunmapFunc>(sharedObject, getState().originalMunmap, replacementMunmap, "munmap");
        replaceFunctionInGot<BrkFunc>(sharedObject, getState().originalBrk, replacementBrk, "brk");
        replaceFunctionInGot<SbrkFunc>(sharedObject, getState().originalSbrk, replacementSbrk, "sbrk");

        replaceFunctionInGot<DlopenFunc>(sharedObject, getState().originalDlopen, replacementDlopen, "dlopen");
        replaceFunctionInGot<DlmopenFunc>(sharedObject, getState().originalDlmopen, replacementDlmopen, "dlmopen");
        replaceFunctionInGot<ExecveFunc>(sharedObject, getState().originalExecve, replacementExecve, "execve");
        replaceFunctionInGot<ExeclFunc>(sharedObject, getState().originalExecl, replacementExecl, "execl");
        replaceFunctionInGot<ExeclpFunc>(sharedObject, getState().originalExeclp, replacementExeclp, "execlp");
        replaceFunctionInGot<ExecleFunc>(sharedObject, getState().originalExecle, replacementExecle, "execle");
        replaceFunctionInGot<ExecvFunc>(sharedObject, getState().originalExecv, replacementExecv, "execv");
        replaceFunctionInGot<ExecvpFunc>(sharedObject, getState().originalExecvp, replacementExecvp, "execvp");
        replaceFunctionInGot<ExecvpeFunc>(sharedObject, getState().originalExecvpe, replacementExecvpe, "execvpe");
    }
}
