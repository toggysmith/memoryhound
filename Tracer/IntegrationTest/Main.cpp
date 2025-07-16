#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"
#include "nlohmann/json.hpp"

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <optional>
#include <string>

void changeWorkingDirectoryToExecutableDirectory() {
    const std::filesystem::path executableDirectory{ std::filesystem::canonical("/proc/self/exe").parent_path() };
    std::filesystem::current_path(executableDirectory);
}

std::optional<nlohmann::json> getTraceJson() {
    if (std::filesystem::exists("./trace/trace.json")) {
        std::ifstream file("./trace/trace.json");

        return nlohmann::json::parse(file);
    } else {
        return std::nullopt;
    }
}

TEST_CASE("Integration Test") {
    changeWorkingDirectoryToExecutableDirectory();

    system("./mhound ./IntegrationTestPrograms/program1");

    auto result = getTraceJson();

    REQUIRE(result != std::nullopt);

    nlohmann::json traceJson = getTraceJson().value();

    REQUIRE(traceJson["operations"].size() == 13);

    // Check 1st operation.
    const std::string ptrFromFirstMalloc = traceJson["operations"][0]["parametersAndReturnValue"][1];
    REQUIRE(traceJson["operations"][0]["type"] == "malloc");
    REQUIRE(traceJson["operations"][0]["parametersAndReturnValue"][0] == "4");
    REQUIRE(traceJson["operations"][0]["parentProcess"] == "Memory Hound");

    // Check 2nd operation.
    const std::string ptrFromSecondMalloc = traceJson["operations"][1]["parametersAndReturnValue"][1];
    REQUIRE(traceJson["operations"][1]["type"] == "malloc");
    REQUIRE(traceJson["operations"][1]["parametersAndReturnValue"][0] == "8");

    // Check 3rd operation.
    REQUIRE(traceJson["operations"][2]["type"] == "free");
    REQUIRE(traceJson["operations"][2]["parametersAndReturnValue"][0] == ptrFromFirstMalloc);

    // Check 4th operation.
    const std::string ptrFromThirdMalloc = traceJson["operations"][3]["parametersAndReturnValue"][1];
    REQUIRE(traceJson["operations"][3]["type"] == "malloc");
    REQUIRE(traceJson["operations"][3]["parametersAndReturnValue"][0] == "12");

    // Check 5th operation.
    REQUIRE(traceJson["operations"][4]["type"] == "free");
    REQUIRE(traceJson["operations"][4]["parametersAndReturnValue"][0] == ptrFromSecondMalloc);

    // Check 6th operation.
    REQUIRE(traceJson["operations"][5]["type"] == "free");
    REQUIRE(traceJson["operations"][5]["parametersAndReturnValue"][0] == ptrFromThirdMalloc);

    // Check 7th operation.
    const std::string ptrFromCalloc = traceJson["operations"][6]["parametersAndReturnValue"][2];
    REQUIRE(traceJson["operations"][6]["type"] == "calloc");
    REQUIRE(traceJson["operations"][6]["parametersAndReturnValue"][0] == "2");
    REQUIRE(traceJson["operations"][6]["parametersAndReturnValue"][1] == "4");

    // Check 8th operation
    REQUIRE(traceJson["operations"][7]["type"] == "malloc");
    REQUIRE(traceJson["operations"][7]["parametersAndReturnValue"][0] == "274");

    // Check 9th operation.
    REQUIRE(traceJson["operations"][8]["type"] == "dlopen");
    const std::string dlOpenPath = traceJson["operations"][8]["parametersAndReturnValue"][0];
    REQUIRE(dlOpenPath.substr(dlOpenPath.length() - 26) == "libprogram1-sharedlib2.so\"");

    // Check 10th operation.
    REQUIRE(traceJson["operations"][9]["type"] == "malloc");
    REQUIRE(traceJson["operations"][9]["parametersAndReturnValue"][0] == "821");

    // Check 11th operation.
    REQUIRE(traceJson["operations"][10]["type"] == "malloc");
    REQUIRE(traceJson["operations"][10]["parametersAndReturnValue"][0] == "124");

    // Check 12th operation.
    REQUIRE(traceJson["operations"][11]["type"] == "execve");
    const std::string execvePath = traceJson["operations"][11]["parametersAndReturnValue"][0];
    REQUIRE(execvePath.substr(execvePath.length() - 9) == "program2\"");

    // Check 13th operation.
    REQUIRE(traceJson["operations"][12]["type"] == "malloc");
    REQUIRE(traceJson["operations"][12]["parametersAndReturnValue"][0] == "499");
}