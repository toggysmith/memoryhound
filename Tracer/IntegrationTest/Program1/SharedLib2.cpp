#include <malloc.h>
#include <tuple>

// Make extern "C" to ensure there's no name mangling so it's easier to import for the test
extern "C" void sharedLib2() {
    std::ignore = malloc(821);
}