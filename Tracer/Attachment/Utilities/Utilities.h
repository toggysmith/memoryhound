#ifndef UTILITIES__UTILITIES_H
#define UTILITIES__UTILITIES_H

#include "ELF/SharedObject.h"

#include <link.h>
#include <cstdint>
#include <cstring>
#include <unistd.h>
#include <sys/mman.h>
#include <malloc.h>

namespace Utilities {
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Get the path to the target executable that the tracer is attached to.
     *
     * @return The target executable path.
     */
    char* getTargetExecutablePath();

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Get the value of the LD_PRELOAD environment variable.
     *
     * @return The value of the LD_PRELOAD environment variable.
     */
    char* getLdPreloadEnvironmentVariableValue();

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Replace a function in the GOT of a shared object with another (tracer) function.
     *
     * @param sharedObject A representation of the shared object containing data such as the relocation, symbol, and string tables.
     * @param originalFunction A function pointer in which the original function's address can be stored.
     * @param replacementFunction A function pointer to the new function which will replace the existing function.
     * @param symbolToReplace The name of the function to replace.
     */
    template<typename T>
    void replaceFunctionInGot(const ELF::SharedObject sharedObject, T& originalFunction, T replacementFunction, char const* symbolToReplace) {
        ElfW(Rela)* addressOfEndOfRelocationTable{ reinterpret_cast<ElfW(Rela)*>(reinterpret_cast<char*>(sharedObject.relocationTable.base) + sharedObject.relocationTable.size) };

        T* gotEntry{ nullptr };

        for (const ElfW(Rela)* relocationEntry{ sharedObject.relocationTable.base }; relocationEntry < addressOfEndOfRelocationTable; relocationEntry++ ) {
            // For this relocation entry, get the index of its symbol in the symbol table and then use that to get the symbol name
            // that this relocation refers to.
            const uint32_t indexInSymbolTable{ static_cast<uint32_t>(ELF64_R_SYM(relocationEntry->r_info)) };
            const char* currentSymbol{ sharedObject.stringTable.base + sharedObject.symbolTable.base[indexInSymbolTable].st_name };

            if (0 == strcmp(symbolToReplace, currentSymbol)) {
                gotEntry = reinterpret_cast<T*>(sharedObject.base + relocationEntry->r_offset);

                // Get the memory page that contains the GOT entry.
                const long systemPageSize{ sysconf(_SC_PAGESIZE) };
                const uintptr_t pageAddress{ reinterpret_cast<uintptr_t>(gotEntry) & ~(systemPageSize - 1) };
                void* page{ reinterpret_cast<void*>(pageAddress) };

                // Change the memory protection flags for the page to allow reading and writing.
                mprotect(page, 0x1000, PROT_READ | PROT_WRITE);

                // Guard against replacing GOT entries that have already been replaced. (This may happen if replaceFunctionInGot is called twice.)
                if (*gotEntry == replacementFunction) break;

                // Store the address of the original function in the GOT entry.
                originalFunction = *gotEntry;

                // Change the GOT entry to hold the new (tracer) function.
                *gotEntry = replacementFunction;
            }
        }
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Update the GOT for a shared object so that memory management and other relevant functions are replaced with
     * tracer versions that record call information.
     *
     * @param sharedObjectBase The base address of the shared object in memory.
     * @param programHeaderTable The program header table.
     * @param programHeaderTableSize The number of segments in the program header table.
     */
    void updateGotForSharedObject(ElfW(Addr) sharedObjectBase, ElfW(Phdr) const* programHeaderTable, uint16_t programHeaderTableSize);
}

#endif // UTILITIES__UTILITIES_H