#include "TracerFunctions.h"

#include "State.h"
#include "IO/FileLogging.h"

#include <cstdarg>
#include <cstring>
#include <cstdio>

// Cannot namespace these functions.


// Forward declare static void init() from constructor so it can be called on exec() family calls.
void initialise();

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/**
 * Updates the LD_PRELOAD environment variable in a list of environment variables to include the specified value.
 * 
 * @param value The desired value of the LD_PRELOAD environment variable.
 * @param envp The list of environment variables to be updated.
 * @return A new list of environment variables with the updated LD_PRELOAD variable, or nullptr on failure.
 */
char** updateLdPreload(const char* value, const char* envp[]) {
    int envCount{ 0 };
    bool ldPreloadFound{ false};
    char** newEnvp;
    char* newLdPreload;

    // WHAT: Get the number of environment variables.
    while (envp && envp[envCount]) envCount++;

    // WHAT: Allocate memory for new environment variables.
    newEnvp = (char**) getState().originalMalloc(sizeof(char*) * (envCount + 2));

    if (!newEnvp) return nullptr;

    int newEnvIndex{ 0 };

    for (int i{ 0 }; i < envCount; ++i) {
        // WHAT: Check if the environment variable is LD_PRELOAD.
        if (strncmp(envp[i], "LD_PRELOAD=", 11) == 0) {
            ldPreloadFound = true;

            const size_t len = strlen(envp[i] + 11) + strlen(value) + 2;

            newLdPreload = (char*) getState().originalMalloc(len);

            if (!newLdPreload) goto cleanup;

            snprintf(newLdPreload, len, "%s:%s", envp[i] + 11, value);
        } else {
            newEnvp[newEnvIndex] = strdup(envp[i]);

            if (!newEnvp[newEnvIndex]) goto cleanup;
        }

        newEnvIndex++;
    }

    // WHAT: If LD_PRELOAD was not found, create a new variable.
    if (!ldPreloadFound) {
        const size_t len = strlen("LD_PRELOAD=") + strlen(value) + 1;

        newLdPreload = (char*)getState().originalMalloc(len);

        if (!newLdPreload) goto cleanup;

        snprintf(newLdPreload, len, "LD_PRELOAD=%s", value);
    }

    newEnvp[newEnvIndex++] = newLdPreload;
    newEnvp[newEnvIndex] = nullptr;

    return newEnvp;

    // NOTE: Not the nicest to use a GOTO but this simplifies the code a lot.
cleanup:
    for (int i{ 0 }; i < newEnvIndex; i++) { getState().originalFree(newEnvp[i]); }

    getState().originalFree(newEnvp);

    return nullptr;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// SEE: https://en.cppreference.com/w/c/memory/malloc
void* replacementMalloc(const size_t size) {
    void* ptr = getState().originalMalloc(size);

    IO::FileLogging::record("malloc,%lu,%p\n", size, ptr);

    return ptr;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// SEE: https://en.cppreference.com/w/c/memory/calloc
void* replacementCalloc(const size_t num, const size_t size) {
    void* ptr = getState().originalCalloc(num, size);

    IO::FileLogging::record("calloc,%lu,%lu,%p\n", num, size);

    return ptr;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// SEE: https://en.cppreference.com/w/c/memory/realloc
void* replacementRealloc(void* ptr, const size_t new_size) {
    void* new_ptr = getState().originalRealloc(ptr, new_size);

    IO::FileLogging::record("realloc,%p,%lu,%p\n", ptr, new_size, new_ptr);

    return new_ptr;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// SEE: https://en.cppreference.com/w/c/memory/free
void replacementFree(void* ptr) {
    getState().originalFree(ptr);

    IO::FileLogging::record("free,%p\n", ptr);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// SEE: https://en.cppreference.com/w/c/memory/free_sized
void replacementFreeSized(void* ptr, const size_t size) {
    getState().originalFreeSized(ptr, size);

    IO::FileLogging::record("free_sized,%p,%lu\n", ptr, size);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// SEE: https://en.cppreference.com/w/c/memory/free_aligned_sized
void replacementFreeAlignedSized(void* ptr, const size_t alignment, const size_t size) {
    getState().originalFreeAlignedSized(ptr, alignment, size);

    IO::FileLogging::record("free_aligned_sized,%p,%lu,%lu\n");
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// SEE: https://en.cppreference.com/w/c/memory/aligned_alloc
void replacementAlignedAlloc(const size_t alignment, const size_t size) {
    getState().originalAlignedAlloc(alignment, size);

    IO::FileLogging::record("aligned_alloc,%lu,%lu\n", alignment, size);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// SEE: https://man7.org/linux/man-pages/man2/mmap.2.html
void* replacementMmap(void* addr, const size_t length, const int prot, const int flags, const int fd, const off_t offset) {
    void* ptr = getState().originalMmap(addr, length, prot, flags, fd, offset);

    IO::FileLogging::record("mmap,%p,%lu,%d,%d,%d,%ld,%p\n", addr, length, prot, flags, fd, offset, ptr);

    return ptr;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// SEE: https://man7.org/linux/man-pages/man2/munmap.2.html
int replacementMunmap(void* addr, const size_t length) {
    int code = getState().originalMunmap(addr, length);

    IO::FileLogging::record("munmap,%p,%lu,%ld\n", addr, length, code);

    return code;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// SEE: https://man7.org/linux/man-pages/man2/brk.2.html
int replacementBrk(void* addr) {
    int code = getState().originalBrk(addr);

    IO::FileLogging::record("brk,%p,%ld\n", addr, code);

    return code;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// SEE: https://man7.org/linux/man-pages/man2/sbrk.2.html
void* replacementSbrk(const intptr_t increment) {
    void* program_break = getState().originalSbrk(increment);

    IO::FileLogging::record("sbrk,%ld,%p\n", increment, program_break);

    return program_break;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// SEE: https://man7.org/linux/man-pages/man3/dlopen.3.html
void* replacementDlopen(char const* filename, const int flags) {
    void* handle = getState().originalDlopen(filename, flags);

    initialise();

    IO::FileLogging::record("dlopen,\"%s\",%ld,%p\n", filename, flags, handle);

    return handle;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// SEE: https://man7.org/linux/man-pages/man3/dlmopen.3.html
void* replacementDlmopen(const Lmid_t lmid, char const* filename, const int flags) {
    void* handle = getState().originalDlmopen(lmid, filename, flags);

    initialise();

    IO::FileLogging::record("dlmopen,%ld,\"%s\",%ld,%p\n", lmid, filename, flags, handle);

    return handle;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// SEE: https://man7.org/linux/man-pages/man3/execl.3.html
int replacementExecl(char const* pathname, char const* arg, ...) {
    va_list args;

    va_start(args, arg);
    IO::FileLogging::record("execl,\"%s\"\n", pathname);
    int code = getState().originalExecl(pathname, arg, args);
    va_end(args);

    return code;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// SEE: https://man7.org/linux/man-pages/man3/execlp.3.html
int replacementExeclp(char const* file, char const* arg, ...) {
    va_list args;

    va_start(args, arg);
    IO::FileLogging::record("execlp,\"%s\"\n", file);
    int code = getState().originalExeclp(file, arg, args);
    va_end(args);

    return code;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// SEE: https://man7.org/linux/man-pages/man3/execle.3.html
// TODO: Try to make this work, but I don't think it's possible with the limitations of C++.
int replacementExecle(char const* pathname, char const* arg, ...) {
    return -1;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// SEE: https://man7.org/linux/man-pages/man3/execv.3.html
int replacementExecv(char const* pathname, char const* argv[]) {
    IO::FileLogging::record("execv,\"%s\"\n", pathname);

    return getState().originalExecv(pathname, argv);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// SEE: https://man7.org/linux/man-pages/man3/execvp.3.html
int replacementExecvp(char const* file, char const* argv[]) {
    IO::FileLogging::record("execvp,\"%s\"\n", file);

    return getState().originalExecvp(file, argv);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// SEE: https://man7.org/linux/man-pages/man3/execvpe.3.html
int replacementExecvpe(char const* file, char const* argv[], char const* envp[]) {
    char const** updated_envp = (const char**) updateLdPreload(getState().tracerAttachmentLibraryPath, envp);

    IO::FileLogging::record("execvpe,\"%s\"\n", file);

    return getState().originalExecvpe(file, argv, updated_envp);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// SEE: https://man7.org/linux/man-pages/man2/execve.2.html
int replacementExecve(char const* pathname, char const* argv[], char const* envp[]) {
    char const** updated_envp = (const char**) updateLdPreload(getState().tracerAttachmentLibraryPath, envp);

    // WHY: Have to record this before the execve() call.
    IO::FileLogging::record("execve,\"%s\"\n", pathname);

    int code = getState().originalExecve(pathname, argv, updated_envp);

    return code;
}