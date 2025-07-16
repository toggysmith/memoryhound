#include "PostProcessor.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>

namespace PostProcessor {
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    std::optional<nlohmann::json> getTraceDataAsJson() {
        // WHAT: Guard against a non-existent raw trace directory.
        const std::filesystem::path rawTraceDirectory{ "./trace/raw" };

        if (!std::filesystem::exists(rawTraceDirectory)) {
            std::cerr << "Raw trace directory does not exist.\n";
            return std::nullopt;
        }

        // WHAT: Get a list of all raw trace files.
        std::vector<std::filesystem::path> rawTraceFiles;

        try {
            for (const auto& entry : std::filesystem::directory_iterator(rawTraceDirectory)) {
                if (entry.is_regular_file()) {
                    rawTraceFiles.push_back(entry.path());
                }
            }

            if (rawTraceFiles.empty()) {
                return std::nullopt;
            }
        } catch (std::exception& e) {
            std::cerr << e.what() << "\n";
            return std::nullopt;
        }

        // WHAT: Get the contents of each raw trace file.
        std::vector<std::string> contentsOfRawTraceFiles;

        contentsOfRawTraceFiles.reserve(rawTraceFiles.size()); // WHY: std::vector stores its data contiguously in
                                                               //      memory, so if it is resized and there is not
                                                               //      enough space in its current position to grow, it
                                                               //      will be copied elsewhere. Setting the capacity
                                                               //      in advance here prevents that from happening, so
                                                               //      this is a nice optimisation.

        try {
            for (const auto& filePath : rawTraceFiles) {
                if (std::ifstream fileStream(filePath); fileStream.is_open()) {
                    std::string fileContent((std::istreambuf_iterator<char>(fileStream)),
                                            (std::istreambuf_iterator<char>()));

                    contentsOfRawTraceFiles.push_back(fileContent);

                    fileStream.close();
                } else {
                    std::cerr << "File " << filePath << " could not be opened.\n";
                    return std::nullopt; // WHY: Fail and exit early rather than looking at the other files.
                }
            }
        } catch (std::exception& e) {
            std::cerr << e.what() << "\n";
            return std::nullopt;
        }

        // WHAT: Convert each raw trace file to a JSON object.
        nlohmann::json traceJson = {
            {"operations", nlohmann::json::array()}
        };

        try {
            for (const std::string& rawTraceFileContents : contentsOfRawTraceFiles) {
                // WHAT: Split the contents of the raw trace file into separate lines for easier processing.
                std::vector<std::string> linesInRawTraceFile{ splitStringOnDelimiter(rawTraceFileContents, '\n') };

                // WHAT: This trace file is for a specific process, so get the executable that process was spawned from
                //       which is stored on the first line.
                const std::string executable{ linesInRawTraceFile[0] };

                linesInRawTraceFile.erase(linesInRawTraceFile.begin()); // WHY: Remove the first line with the
                                                                           //      executable so we can just iterate
                                                                           //      later on what remains.

                // WHAT: Convert each line containing an operation into JSON and add them all to the trace JSON.
                for (const std::string& line : linesInRawTraceFile) {
                    // WHAT: Convert the operation on the current line into a JSON object.
                    if (const std::optional operationJsonOptional{ getOperationLineAsJson(line) }; !operationJsonOptional.has_value()) {
                        return std::nullopt; // WHY: We want to finish and exit early before wasting time on the other
                                                //      lines.
                    } else {
                        // WHAT: Add the executable to each operation JSON and add it to the operations list.
                        nlohmann::json operationJson{ operationJsonOptional.value() };

                        if (operationJson.is_array()) {
                            operationJson = operationJson[0];
                        }

                        operationJson["executable"] = executable;

                        traceJson["operations"].push_back(operationJson);
                    }
                }
            }
        } catch (std::exception& e) {
            std::cerr << e.what() << "\n";
            return std::nullopt;
        }

        return { traceJson };
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    std::vector<std::string> splitStringOnDelimiter(const std::string& str, const char delimiter) {
        std::vector<std::string> elements;
        std::stringstream ss(str);
        std::string element;

        while (std::getline(ss, element, delimiter)) {
            elements.push_back(element);
        }

        return elements;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    std::optional<nlohmann::json> getOperationLineAsJson(const std::string& operationString) {
        try {
            // WHAT: Each operation line is a comma-separated list of values, so split the line into its elements.
            std::vector<std::string> elements{ splitStringOnDelimiter(operationString, ',') };

            // WHAT: Get the "single-part" elements.
            const long long timestamp{ std::stoll(elements[0]) };
            const std::string& process { elements[1] };
            const std::string& parentProcess{ elements[2] };
            const long long numberOfFunctionsInBacktrace{ std::stoll(elements[3]) };
            const std::string& thread{ elements[numberOfFunctionsInBacktrace + 4] };
            const std::string& type{ elements[numberOfFunctionsInBacktrace + 5] };

            // WHAT: Get the "multipart" elements.
            std::vector<std::string> backtrace;

            for (size_t i{ 4 }; i < numberOfFunctionsInBacktrace + 4; i++) {
                backtrace.push_back(elements[i]);
            }

            std::vector<std::string> parametersAndReturnValue;

            for (size_t i{ static_cast<size_t>(numberOfFunctionsInBacktrace) + 6 }; i < elements.size(); i++) {
                parametersAndReturnValue.push_back(elements[i]);
            }

            // WHAT: Create and return the operation as a JSON.
            nlohmann::json operationJson{
                {"process", process},
                {"parentProcess", parentProcess},
                {"timestamp", timestamp},
                {"thread", thread},
                {"type", type},
                {"backtrace", backtrace},
                {"parametersAndReturnValue", parametersAndReturnValue}
            };

            return operationJson;
        } catch (std::exception& e) {
            std::cerr << e.what() << "\n";
            return std::nullopt;
        }
    }
}