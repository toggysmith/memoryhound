#include "doctest/doctest.h"
#include "nlohmann/json.hpp"

#include "CumulativeMemoryAllocatedFilter.h"
#include "../Pipeline.h"

TEST_CASE("CumulativeMemoryAllocatedFilter") {
    SUBCASE("Confirm that the filter computes a running total of memory correctly") {
        nlohmann::json traceJson = {
            {"operations", nlohmann::json::array({
                {{"timestamp", 1}, {"process", "A"}, {"memoryAllocated", 4}},
                {{"timestamp", 2}, {"process", "A"}, {"memoryAllocated", -2}},
                {{"timestamp", 3}, {"process", "A"}, {"memoryAllocated", 3}},
            })}
        };

        nlohmann::json desiredJson = {
            {"operations", nlohmann::json::array({
                {{"timestamp", 1}, {"process", "A"}, {"memoryAllocated", 4}, {"cumulativeMemoryAllocated", 4}},
                {{"timestamp", 2}, {"process", "A"}, {"memoryAllocated", -2}, {"cumulativeMemoryAllocated", 2}},
                {{"timestamp", 3}, {"process", "A"}, {"memoryAllocated", 3}, {"cumulativeMemoryAllocated", 5}},
            })}
        };

        const Pipeline pipeline = Pipeline(traceJson).pipe(CumulativeMemoryAllocatedFilter());

        CHECK(pipeline.getData() == desiredJson);
    }

    SUBCASE("Confirm that the filter computes a running total of memory correctly even with multiple processes") {
        nlohmann::json traceJson = {
            {"operations", nlohmann::json::array({
                {{"timestamp", 1}, {"process", "A"}, {"memoryAllocated", 4}},
                {{"timestamp", 2}, {"process", "A"}, {"memoryAllocated", -2}},
                {{"timestamp", 2}, {"process", "B"}, {"memoryAllocated", 7}},
                {{"timestamp", 3}, {"process", "A"}, {"memoryAllocated", 3}},
                {{"timestamp", 3}, {"process", "B"}, {"memoryAllocated", 7}},
                {{"timestamp", 4}, {"process", "B"}, {"memoryAllocated", -1}},
                {{"timestamp", 5}, {"process", "A"}, {"memoryAllocated", 1}},
            })}
        };

        nlohmann::json desiredJson = {
            {"operations", nlohmann::json::array({
                {{"timestamp", 1}, {"process", "A"}, {"memoryAllocated", 4}, {"cumulativeMemoryAllocated", 4}},
                {{"timestamp", 2}, {"process", "A"}, {"memoryAllocated", -2}, {"cumulativeMemoryAllocated", 2}},
                {{"timestamp", 2}, {"process", "B"}, {"memoryAllocated", 7}, {"cumulativeMemoryAllocated", 7}},
                {{"timestamp", 3}, {"process", "A"}, {"memoryAllocated", 3}, {"cumulativeMemoryAllocated", 5}},
                {{"timestamp", 3}, {"process", "B"}, {"memoryAllocated", 7}, {"cumulativeMemoryAllocated", 14}},
                {{"timestamp", 4}, {"process", "B"}, {"memoryAllocated", -1}, {"cumulativeMemoryAllocated", 13}},
                {{"timestamp", 5}, {"process", "A"}, {"memoryAllocated", 1}, {"cumulativeMemoryAllocated", 6}},
            })}
        };

        const Pipeline pipeline = Pipeline(traceJson).pipe(CumulativeMemoryAllocatedFilter());

        CHECK(pipeline.getData() == desiredJson);
    }

    SUBCASE("Confirm that the filter works when there are no operations") { 
        nlohmann::json traceJson = {
            {"operations", nlohmann::json::array()}
        };

        const Pipeline pipeline = Pipeline(traceJson).pipe(CumulativeMemoryAllocatedFilter());

        CHECK(pipeline.getData() == traceJson);
    }
}