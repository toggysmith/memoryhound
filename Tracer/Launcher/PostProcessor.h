#ifndef POSTPROCESSOR_H
#define POSTPROCESSOR_H

#include "nlohmann/json.hpp"

#include <optional>
#include <vector>

namespace PostProcessor {
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Get the data from a trace in a JSON format.
     *
     * This converts the tracer attachment library's format (which is easy to write) to JSON (which is easy to read and
     * work with).
     *
     * @return The trace data in JSON format if no errors were encountered.
     */
    std::optional<nlohmann::json> getTraceDataAsJson();

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Split a string into a list of elements based on some dividing delimiter.
     *
     * @param str The string to split.
     * @param delimiter The delimiter to split on.
     * @return A list of elements in the string split by the delimiter.
     */
    std::vector<std::string> splitStringOnDelimiter(const std::string& str, char delimiter);

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /**
     * Get a line in a raw trace file (representing an operation) in JSON format.
     *
     * @param operationString The line with the operation.
     * @return The operation as a JSON object.
     */
    std::optional<nlohmann::json> getOperationLineAsJson(const std::string& operationString);
}

#endif // POSTPROCESSOR_H