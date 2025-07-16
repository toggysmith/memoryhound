#define DOCTEST_CONFIG_IMPLEMENT
#include "doctest/doctest.h"
#include <filesystem>

int main(int argc, char** argv) {
    // clear /tmp directory used by tests
    if (std::filesystem::exists("/tmp/tests")) {
        std::filesystem::remove_all("/tmp/tests");
    }
    std::filesystem::create_directory("/tmp/tests");

    // doctest setup code
    doctest::Context context;

    context.applyCommandLine(argc, argv);

    int res = context.run();

    if (context.shouldExit()) { return res; }

    return res;
}