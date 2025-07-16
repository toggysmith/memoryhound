#ifndef STATE_H
#define STATE_H

#include "FuncTypeDefs.h"

#include <unistd.h>

/**
 * A structure representing the internal state of the tracer incl. its settings and the path to the tracer attachment
 * library.
 */
struct State {
    const int logLevel{ 4 }; // 0 = nothing; 1 = info; 2 = info, error; 3 = info, error, warning; 4 = info, error, warning, debug
    char* tracerAttachmentLibraryPath{ nullptr };
    pid_t processId{ getpid() };
    pid_t parentProcessId{ getppid() };

    // Copies of the original functions.
    MallocFunc originalMalloc{ malloc }; // The tracer needs to know this in advance and we know malloc() always exists.
    FreeFunc originalFree{ free }; // The tracer needs to know this in advance and we know malloc() always exists.
    CallocFunc originalCalloc{ nullptr };
    ReallocFunc originalRealloc{ nullptr };
    FreeSizedFunc originalFreeSized{ nullptr };
    FreeAlignedSizedFunc originalFreeAlignedSized{ nullptr };
    AlignedAllocFunc originalAlignedAlloc{ nullptr };
    MmapFunc originalMmap{ nullptr };
    MunmapFunc originalMunmap{ nullptr };
    BrkFunc originalBrk{ nullptr };
    SbrkFunc originalSbrk{ nullptr };
    DlopenFunc originalDlopen{ nullptr };
    DlmopenFunc originalDlmopen{ nullptr };
    ExeclFunc originalExecl{ nullptr };
    ExeclpFunc originalExeclp{ nullptr };
    ExecleFunc originalExecle{ nullptr };
    ExecvFunc originalExecv{ nullptr };
    ExecvpFunc originalExecvp{ nullptr };
    ExecvpeFunc originalExecvpe{ nullptr };
    ExecveFunc originalExecve{ nullptr };
};

/**
 * Get access to the state.
 *
 * This is needed due to the wonderful peculiarities of C++. The `__attribute__ void constructor()` is called during
 * dynamic initialisation and a global variable of a type such as `std::string` is dynamically initialised. The C++
 * standard guarantees that static initialisation occurs before dynamic initialisation, but the order of dynamic
 * initialisation is not guaranteed, so `__attribute__ static void init()` may be called before a global variable of
 * type `std::string` that it uses is. This is why we put everything into a single struct and "wrap" it in a function
 * (the actual function is statically initialised).
 *
 * @return A reference to the state.
 */
inline State& getState() {
    static State state;

    return state;
}

#endif // STATE_H