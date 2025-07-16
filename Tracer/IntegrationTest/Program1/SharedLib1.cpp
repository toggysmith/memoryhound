#include <malloc.h>
#include <tuple>

void sharedLib1() {
    std::ignore = malloc(274);
}