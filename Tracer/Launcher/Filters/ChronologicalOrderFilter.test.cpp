#include "doctest/doctest.h"
#include "nlohmann/json.hpp"

#include "ChronologicalOrderFilter.h"
#include "../Pipeline.h"

TEST_CASE("ChronologicalOrderFilter") {
    SUBCASE("Confirm that operations are sorted by timestamp order, oldest to newest") {
        nlohmann::json traceJson = {
            {"operations", nlohmann::json::array({
                {{"timestamp", 2}},
                {{"timestamp", 1}}
            })}
        };

        const Pipeline pipeline = Pipeline(traceJson).pipe(ChronologicalOrderFilter());

        nlohmann::json desiredJson = {
            {"operations", nlohmann::json::array({
                {{"timestamp", 1}},
                {{"timestamp", 2}}
            })}
        };

        CHECK(pipeline.getData() == desiredJson);
    }

    SUBCASE("Confirm that the filter works with an empty list of operations") {
        nlohmann::json traceJson = {
            {"operations", nlohmann::json::array()}
        };

        const Pipeline pipeline = Pipeline(traceJson).pipe(ChronologicalOrderFilter());

        CHECK(pipeline.getData() == traceJson);
    }
}