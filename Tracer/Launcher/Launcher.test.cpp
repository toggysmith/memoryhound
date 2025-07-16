#include "doctest/doctest.h"
#include "nlohmann/json.hpp"

#include "Launcher.h"

#include <fstream>
#include <vector>
#include <filesystem>
#include <cstring>

using namespace Launcher;

TEST_CASE("Launcher::getTargetProgramPathFromArguments()") {
    SUBCASE("Too few arguments provided") {
        std::vector<char*> argv = { "launcher" };

        CHECK(getTargetProgramPathFromArguments(1, argv.data()) == std::nullopt);
    }

    SUBCASE("Too many arguments provided") {
        std::vector<char*> argv = { "launcher", "/usr/bin/ls", "random" };

        CHECK(getTargetProgramPathFromArguments(3, argv.data()) == std::nullopt);
    }

    SUBCASE("Bad path provided") {
        std::vector<char*> argv = { "launcher", "invalid-path" };

        CHECK(getTargetProgramPathFromArguments(2, argv.data()) == std::nullopt);
    }

    SUBCASE("Valid path provided") {
        std::filesystem::path temporaryFile{ std::filesystem::temp_directory_path() / "tests/test_program" };
        std::ofstream(temporaryFile).close();
        std::string temporaryFilePath{ temporaryFile.string() };
        char* temporaryFilePathAsCharPtr{ new char[temporaryFilePath.length() + 1] };
        std::strcpy(temporaryFilePathAsCharPtr, temporaryFilePath.c_str());
        std::vector<char*> argv = { "launcher", temporaryFilePathAsCharPtr };

        CHECK(getTargetProgramPathFromArguments(2, argv.data()) == temporaryFile);

        delete[] temporaryFilePathAsCharPtr;
    }
}

TEST_CASE("Launcher::getTracerAttachmentLibraryPath()") {
    SUBCASE("Tracer library exists") {
        std::filesystem::path temporaryDirectory{ std::filesystem::temp_directory_path() / "tests/get-tracer-attachment-library-path-1" };

        std::filesystem::create_directory(temporaryDirectory);
        std::filesystem::path tracerLibrary{ temporaryDirectory / "libtracer.so" };
        std::ofstream(tracerLibrary).close();

        auto result{ getTracerAttachmentLibraryPath(temporaryDirectory) };

        REQUIRE(result.has_value());
        REQUIRE(result.value() == tracerLibrary);
    }

    SUBCASE("Tracer libary doesn't exist") {
        std::filesystem::path temporaryDirectory{ std::filesystem::temp_directory_path() / "tests/get-tracer-attachment-library-path-2" };
        std::filesystem::create_directory(temporaryDirectory);

        auto result{ getTracerAttachmentLibraryPath(temporaryDirectory) };

        REQUIRE(!result.has_value());
    }
}

TEST_CASE("Launcher::createTraceDirectory()") {
    SUBCASE("Confirm the contents of the trace directory") {
        std::filesystem::path temporaryDirectory{ std::filesystem::temp_directory_path() / "tests/create-trace-directory-1" };
        std::filesystem::create_directory(temporaryDirectory);

        std::filesystem::current_path(temporaryDirectory);

        Launcher::createTraceDirectory();

        REQUIRE(std::filesystem::exists(temporaryDirectory / "trace"));
        REQUIRE(std::filesystem::exists(temporaryDirectory / "trace/raw"));
    }

    SUBCASE("Confirm existing trace directory is deleted before new one is created") {
        std::filesystem::path temporaryDirectory{ std::filesystem::temp_directory_path() / "tests/create-trace-directory-1" };
        std::filesystem::create_directory(temporaryDirectory);
        std::filesystem::create_directory(temporaryDirectory / "trace");
        std::filesystem::create_directory(temporaryDirectory / "trace/blah");

        std::filesystem::current_path(temporaryDirectory);

        Launcher::createTraceDirectory();

        REQUIRE(!std::filesystem::exists(temporaryDirectory / "trace/blah"));
    }
}

TEST_CASE("Launcher::runTargetProgram()") {
    SUBCASE("Confirm valid arguments work") {
        const std::filesystem::path executableDirectory{ std::filesystem::canonical("/proc/self/exe").parent_path() };

        CHECK(runTargetProgram("/usr/bin/ls", getTracerAttachmentLibraryPath(executableDirectory).value()));
    }

    SUBCASE("Confirm invalid target program doesn't work") {
        const std::filesystem::path executableDirectory{ std::filesystem::canonical("/proc/self/exe").parent_path() };

        CHECK(false == runTargetProgram("blah", getTracerAttachmentLibraryPath(executableDirectory).value()));
    }
}

TEST_CASE("Launcher::saveTraceJson()") {
    SUBCASE("Confirm JSON can be saved") {
        std::filesystem::path temporaryDirectory{ std::filesystem::temp_directory_path() / "tests/save-trace-json-1" };
        std::filesystem::create_directory(temporaryDirectory);
        std::filesystem::path traceDirectory{ temporaryDirectory / "trace" };
        std::filesystem::create_directory(traceDirectory);

        std::filesystem::current_path(temporaryDirectory);

        nlohmann::json json = nlohmann::json({
            {"field1", "value1"},
            {"field2", "value2"},
        });

        const bool result{ saveTraceJson(json) };

        REQUIRE(result);
        REQUIRE(std::filesystem::exists(traceDirectory / "trace.json"));

        std::ifstream file(traceDirectory / "trace.json");

        REQUIRE(file.is_open());

        nlohmann::json fileJson{ nlohmann::json::parse(file) };
        nlohmann::json innerJson = fileJson[0];
        file.close();

        REQUIRE(json == innerJson);
    }
}