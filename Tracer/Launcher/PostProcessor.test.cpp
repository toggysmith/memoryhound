#include "doctest/doctest.h"
#include "nlohmann/json.hpp"

#include "PostProcessor.h"

#include <fstream>

using namespace PostProcessor;

TEST_CASE("PostProcessor::getTraceDataAsJson()") {
    SUBCASE("Confirm it works when there's no trace data") {
        std::filesystem::path temporaryDirectory{ std::filesystem::temp_directory_path() / "tests/get-trace-data-as-json-1" };
        std::filesystem::create_directory(temporaryDirectory);
        std::filesystem::create_directory(temporaryDirectory / "trace");
        std::filesystem::create_directory(temporaryDirectory / "trace/raw");
        std::filesystem::current_path(temporaryDirectory);

        CHECK(getTraceDataAsJson() == std::nullopt);
    }

    SUBCASE("Confirm it works when there is a raw trace file") {
        std::filesystem::path temporaryDirectory{ std::filesystem::temp_directory_path() / "tests/get-trace-data-as-json-2" };
        std::filesystem::create_directory(temporaryDirectory);
        std::filesystem::create_directory(temporaryDirectory / "trace");
        std::filesystem::create_directory(temporaryDirectory / "trace/raw");
        std::filesystem::current_path(temporaryDirectory);

        std::ofstream file(temporaryDirectory / "trace/raw/1.mtrace");

        file << "/app1\n";
        file << "1743438912165821500,6827,6826,6,0x7ffc525eaf0a,0x7ffc52646220,0x7ffc52649b20,0x7ffc5263d350,0x7ffc523a9d90,0x7ffc523a9e40,14213534770755346916,realloc,(nil),240,0x7ffff211e160\n";
        file << "1743438912166491600,6827,6826,7,0x7ffc525eaf4d,0x7ffc525b6fd7,0x7ffc525f624e,0x7ffc523c5495,0x7ffc523c5610,0x7ffc523a9d97,0x7ffc523a9e40,14213534770755346916,free,(nil)\n";
        file.close();

        auto result = PostProcessor::getTraceDataAsJson();

        CHECK(result != std::nullopt);

        nlohmann::json processedJson = result.value();

        nlohmann::json desiredJson = nlohmann::json::object({
            {"operations", nlohmann::json::array({
                {
                    {"backtrace", nlohmann::json::array({"0x7ffc525eaf0a","0x7ffc52646220","0x7ffc52649b20","0x7ffc5263d350","0x7ffc523a9d90","0x7ffc523a9e40"})},
                    {"executable", "/app1"},
                    {"parametersAndReturnValue", nlohmann::json::array({"(nil)","240","0x7ffff211e160"})},
                    {"parentProcess", "6826"},
                    {"process", "6827"},
                    {"thread", "14213534770755346916"},
                    {"timestamp", 1743438912165821500},
                    {"type", "realloc"},
                },
                {
                    {"backtrace", nlohmann::json::array({"0x7ffc525eaf4d","0x7ffc525b6fd7","0x7ffc525f624e","0x7ffc523c5495","0x7ffc523c5610","0x7ffc523a9d97","0x7ffc523a9e40"})},
                    {"executable", "/app1"},
                    {"parametersAndReturnValue", nlohmann::json::array({"(nil)"})},
                    {"parentProcess", "6826"},
                    {"process", "6827"},
                    {"thread", "14213534770755346916"},
                    {"timestamp", 1743438912166491600},
                    {"type", "free"},
                }
            })}
        });

        CHECK(processedJson == desiredJson);
    }

    SUBCASE("Confirm it works when there is more than one raw trace file") {
        std::filesystem::path temporaryDirectory{ std::filesystem::temp_directory_path() / "tests/get-trace-data-as-json-3" };
        std::filesystem::create_directory(temporaryDirectory);
        std::filesystem::create_directory(temporaryDirectory / "trace");
        std::filesystem::create_directory(temporaryDirectory / "trace/raw");
        std::filesystem::current_path(temporaryDirectory);

        std::ofstream file1(temporaryDirectory / "trace/raw/1.mtrace");
        std::ofstream file2(temporaryDirectory / "trace/raw/2.mtrace");

        file1 << "/app1\n";
        file1 << "1743438912166491500,6827,6826,6,0x7ffc525eaf0a,0x7ffc52646220,0x7ffc52649b20,0x7ffc5263d350,0x7ffc523a9d90,0x7ffc523a9e40,14213534770755346916,realloc,(nil),240,0x7ffff211e160\n";
        file1 << "1743438912166491600,6827,6826,7,0x7ffc525eaf4d,0x7ffc525b6fd7,0x7ffc525f624e,0x7ffc523c5495,0x7ffc523c5610,0x7ffc523a9d97,0x7ffc523a9e40,14213534770755346916,free,(nil)\n";
        file1.close();

        file2 << "/app2\n";
        file2 << "1743438912166491700,6824,6827,6,0x7ffc525eaf0a,0x7ffc52646220,0x7ffc52649b20,0x7ffc5263d350,0x7ffc523a9d90,0x7ffc523a9e40,14213534770755346916,malloc,200,0x7ff5f789e160\n";
        file2.close();

        auto result = PostProcessor::getTraceDataAsJson();

        CHECK(result != std::nullopt);

        nlohmann::json processedJson = result.value();

        // Files could be opened in any order, so just need to check all operations are in there.
        nlohmann::json desiredFirstOperation = nlohmann::json::object({
          {"backtrace", nlohmann::json::array({"0x7ffc525eaf0a","0x7ffc52646220","0x7ffc52649b20","0x7ffc5263d350","0x7ffc523a9d90","0x7ffc523a9e40"})},
            {"executable", "/app1"},
            {"parametersAndReturnValue", nlohmann::json::array({"(nil)","240","0x7ffff211e160"})},
            {"parentProcess", "6826"},
            {"process", "6827"},
            {"thread", "14213534770755346916"},
            {"timestamp", 1743438912166491500},
            {"type", "realloc"},
        });

        nlohmann::json desiredSecondOperation = nlohmann::json::object({
            {"backtrace", nlohmann::json::array({"0x7ffc525eaf4d","0x7ffc525b6fd7","0x7ffc525f624e","0x7ffc523c5495","0x7ffc523c5610","0x7ffc523a9d97","0x7ffc523a9e40"})},
            {"executable", "/app1"},
            {"parametersAndReturnValue", nlohmann::json::array({"(nil)"})},
            {"parentProcess", "6826"},
            {"process", "6827"},
            {"thread", "14213534770755346916"},
            {"timestamp", 1743438912166491600},
            {"type", "free"},
        });

        nlohmann::json desiredThirdOperation = nlohmann::json::object({
            {"backtrace", nlohmann::json::array({"0x7ffc525eaf0a","0x7ffc52646220","0x7ffc52649b20","0x7ffc5263d350","0x7ffc523a9d90","0x7ffc523a9e40"})},
            {"executable", "/app2"},
            {"parametersAndReturnValue", nlohmann::json::array({"200", "0x7ff5f789e160"})},
            {"parentProcess", "6827"},
            {"process", "6824"},
            {"thread", "14213534770755346916"},
            {"timestamp", 1743438912166491700},
            {"type", "malloc"},
        });

        bool firstOperationFound = false;
        bool secondOperationFound = false;
        bool thirdOperationFound = false;

        for (const auto& operation : processedJson["operations"]) {
            if (operation == desiredFirstOperation) {
                firstOperationFound = true;
            } else if (operation == desiredSecondOperation) {
                secondOperationFound = true;
            } else if (operation == desiredThirdOperation) {
                thirdOperationFound = true;
            }
        }

        CHECK(firstOperationFound);
        CHECK(secondOperationFound);
        CHECK(thirdOperationFound);
    }
}