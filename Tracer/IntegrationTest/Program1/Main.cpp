#include <malloc.h>
#include <tuple>
#include <unistd.h>
#include <dlfcn.h>
#include <pthread.h>
#include <cstring>
#include <limits.h>

// Forward declare to access
void sharedLib1();

void tryExecve() {
    pid_t processId{ fork() };

    if (processId == 0) {
        // This complicated logic is to get the path of the current executable
        // so we can run the other executable from relative to it.
        char executablePath[PATH_MAX];
        char* executableDirectory;
        char fullPath[PATH_MAX];

        ssize_t count = readlink("/proc/self/exe", executablePath, PATH_MAX);
        executablePath[count] = '\0';

        executableDirectory = strrchr(executablePath, '/');
        *(executableDirectory + 1) = '\0';

        snprintf(fullPath, PATH_MAX, "%s%s", executablePath, "./program2");

        char* const argv[] = { fullPath, nullptr };
        char* const envp[] = { nullptr };
        execve(fullPath, argv, envp);
    }
}

void* tryThread(void* arg) {
    std::ignore = malloc(124);
    return nullptr;
}

void tryLateLoadedLibrary() {
    // This complicated logic is to get the path of the current executable
    // so we can load the shared library from relative to it.
    char executablePath[PATH_MAX];
    char* executableDirectory;
    char fullPath[PATH_MAX];

    ssize_t count = readlink("/proc/self/exe", executablePath, PATH_MAX);
    executablePath[count] = '\0';

    executableDirectory = strrchr(executablePath, '/');
    *(executableDirectory + 1) = '\0';

    snprintf(fullPath, PATH_MAX, "%s%s", executablePath, "./libprogram1-sharedlib2.so");

    void* handle = dlopen(fullPath, RTLD_LAZY);

    void (*func)();
    func = (void(*)()) dlsym(handle, "sharedLib2");
    func();
}

int main() {
    // Try some memory functions.
    void* ptr1 = malloc(4);
    void* ptr2 = malloc(8);
    free(ptr1);
    void* ptr3 = malloc(12);
    free(ptr2);
    free(ptr3);
    void* ptr4 = calloc(2, 4);

    // Try using a shared library loaded at link-time.
    sharedLib1();

    // Try using a late-loaded shared library.
    tryLateLoadedLibrary();

    // Try starting a new thread.
    pthread_t thread;
    pthread_create(&thread, nullptr, tryThread, nullptr);
    pthread_join(thread, nullptr);

    // Try starting a new process.
    tryExecve();
}